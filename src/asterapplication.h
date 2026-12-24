#pragma once

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <type_traits>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

#include "astererror.h"

/**
 * @brief 进程唯一的应用入口。请在主线程构造，停止各工作线程后再析构。
 */
class AsterApplication final
{
public:
    /**
     * @brief 初始化主循环并登记全局实例。同一时刻只能存在一个实例。
     *
     * @param argc main 收到的参数个数，不修改原值。
     * @param argv 包含程序名的参数数组，构造时按原始字节复制。
     */
    AsterApplication(int& argc, char* argv[]);

    /**
     * @brief 注销全局实例，析构后不能再通过 asterApp 访问。
     */
    ~AsterApplication();

public:
    /**
     * @brief 获取启动参数，保留空参数及原始顺序。
     *
     * @return 包含程序名的只读列表，引用有效期至应用析构。
     */
    const std::vector<std::string>& arguments() const noexcept;

    /**
     * @brief 阻塞运行主循环，进程内只允许调用一次。
     *
     * @return 退出码，重复运行或启动异常时返回 EXIT_FAILURE。
     */
    int exec();

    /**
     * @brief 跨线程请求正常退出。
     */
    void quit();

    /**
     * @brief 跨线程请求退出，主循环处理第一个请求，运行前调用无效。
     *
     * @param code 传给 exec 的返回码。
     */
    void exit(int code);

    /**
     * @brief 查询主循环运行状态。
     *
     * @return 已经进入 exec 且尚未开始退出时为真。
     */
    bool isRunning() const noexcept;

    /**
     * @brief 判断是否在应用主线程。
     *
     * @return 当前线程属于主循环时为真。
     */
    bool isCurrentThread() const noexcept;

    /**
     * @brief 启动前加载 Drogon 配置。
     *
     * @param path 配置文件路径。
     *
     * @return 路径为空、应用已启动或解析失败时返回错误。
     */
    AsterError loadConfig(const std::string& path);

    /**
     * @brief 启动前设置网络工作线程数，启动后调用抛出逻辑错误。
     *
     * @param count 传给 Drogon 的线程数。
     *
     * @return 当前应用。
     */
    AsterApplication& setThreadCount(std::size_t count);

    /**
     * @brief 读取网络工作线程数。
     *
     * @return Drogon 配置的线程数。
     */
    std::size_t threadCount() const;

    /**
     * @brief 启动前添加监听端点，启动后调用抛出逻辑错误。
     *
     * @param address 监听地址。
     * @param port 监听端口。
     *
     * @return 当前应用。
     */
    AsterApplication& listen(const std::string& address, std::uint16_t port);

    /**
     * @brief 在主线程订阅事件。同一对象每种事件只允许登记一个方法。
     *
     * @param object 借用的接收对象，须在销毁前于主线程退订。
     * @param method 接收只读事件的成员函数。
     *
     * @return 新增成功返回真，重复登记、参数为空或正在退出时返回假。
     */
    template<typename T, typename Event>
    requires (!std::is_pointer_v<Event> && !std::is_member_pointer_v<Event> && !std::is_array_v<Event>)
    bool subscribe(T* object, void (T::*method)(const Event&))
    {
        checkSubscriptionThread();
        if (!object || !method || m_stopping->load())
        {
            return false;
        }

        std::lock_guard<std::mutex> lock(m_subscriptionMutex);
        std::unordered_map<const void*, std::shared_ptr<std::function<void(const void*)>>>& subscriptions =
            m_subscriptions[typeid(Event)];
        if (subscriptions.contains(object))
        {
            return false;
        }

        subscriptions.emplace(object,
            std::make_shared<std::function<void(const void*)>>(std::bind_front(&deliver<T, Event>, object, method)));
        return true;
    }

    /**
     * @brief 在主线程取消指定事件，已进入的回调可以执行完毕。
     *
     * @param object 订阅时的接收对象。
     *
     * @return 存在并取消时返回真。
     */
    template<typename Event, typename T>
    bool unsubscribe(T* object)
    {
        checkSubscriptionThread();
        std::lock_guard<std::mutex> lock(m_subscriptionMutex);
        if (!m_subscriptions.contains(typeid(Event)))
        {
            return false;
        }
        return m_subscriptions.at(typeid(Event)).erase(object) != 0;
    }

    /**
     * @brief 在主线程取消指定对象的所有事件订阅，不影响定时器。
     *
     * @param object 与登记时相同的接收地址。
     *
     * @return 实际取消的订阅数。
     */
    std::size_t unsubscribe(const void* object);

    /**
     * @brief 跨线程异步广播给投递时已登记且轮到时仍有效的接收者，接收顺序未指定。
     *
     * @param event 左值复制、右值移动。事件内借用的数据须保持有效，回调返回后不能保留事件引用。
     */
    template<typename Event>
    requires (!std::is_pointer_v<std::remove_cvref_t<Event>> &&
              !std::is_member_pointer_v<std::remove_cvref_t<Event>> &&
              !std::is_array_v<std::remove_cvref_t<Event>>)
    void post(Event&& event)
    {
        std::vector<std::weak_ptr<std::function<void(const void*)>>> receivers =
            subscribers(typeid(std::remove_cvref_t<Event>));
        if (receivers.empty())
        {
            return;
        }

        enqueue(std::bind_front(&AsterApplication::dispatch, std::move(receivers),
            std::make_shared<const std::remove_cvref_t<Event>>(std::forward<Event>(event))));
    }

    /**
     * @brief 在主循环延迟执行一次。
     *
     * @param interval 非负延迟，零表示尽快执行。
     * @param object 借用至回调完成的接收者。
     * @param method 接收者的成员函数。
     * @param args 按值保存的参数。
     *
     * @return 定时器编号，间隔无效或应用已退出时返回零。
     */
    template<typename T, typename Method, typename... Args>
    requires std::is_member_function_pointer_v<Method>
    std::uint64_t runAfter(std::chrono::milliseconds interval, T* object, Method method, Args&&... args)
    {
        return schedule(interval, false, std::bind_front(method, object, std::forward<Args>(args)...));
    }

    /**
     * @brief 在主循环按固定间隔重复执行。
     *
     * @param interval 正数间隔。
     * @param object 借用至取消生效且在途回调完成的接收者。
     * @param method 接收者的成员函数。
     * @param args 每次执行复用的参数副本。
     *
     * @return 定时器编号，间隔无效或应用已退出时返回零。
     */
    template<typename T, typename Method, typename... Args>
    requires std::is_member_function_pointer_v<Method>
    std::uint64_t runEvery(std::chrono::milliseconds interval, T* object, Method method, Args&&... args)
    {
        return schedule(interval, true, std::bind_front(method, object, std::forward<Args>(args)...));
    }

    /**
     * @brief 取消后续调度，不等待正在执行的回调完成。
     *
     * @param id 定时器编号，零表示无操作。
     */
    void cancelTimer(std::uint64_t id);

private:
    /**
     * @brief 检查当前线程及配置阶段，违反约定时抛出逻辑错误。
     */
    void checkConfiguration() const;

    /**
     * @brief 从其他线程修改订阅时抛出逻辑错误。
     */
    void checkSubscriptionThread() const;

    /**
     * @brief 取得当前订阅的弱引用，在调用接收者前释放锁。
     *
     * @param type 事件的静态类型。
     *
     * @return 退订后自动失效的回调快照。
     */
    std::vector<std::weak_ptr<std::function<void(const void*)>>> subscribers(std::type_index type) const;

    /**
     * @brief 提交到主循环，退出后丢弃任务。
     *
     * @param task 按值持有的操作。
     */
    void enqueue(std::function<void()> task);

    /**
     * @brief 校验时间并交由主循环调度。
     *
     * @param interval 延迟或间隔。
     * @param repeating 是否周期执行。
     * @param task 调度的任务。
     *
     * @return 底层调度编号，失败为零。
     */
    std::uint64_t schedule(std::chrono::milliseconds interval, bool repeating, std::function<void()> task);

    /**
     * @brief 主线程记录退出码并关闭 Drogon。
     *
     * @param code 应用退出码。
     */
    void shutdown(int code);

public:
    /**
     * @brief 访问 main 中构造的应用，未构造或已经析构时抛出逻辑错误。
     *
     * @return 进程唯一实例。
     */
    static AsterApplication& instance();

private:
    /**
     * @brief 恢复订阅时的事件类型并调用成员函数。
     *
     * @param object 接收者。
     * @param method 订阅方法。
     * @param event 本次通知期间有效的事件。
     */
    template<typename T, typename Event>
    static void deliver(T* object, void (T::*method)(const Event&), const void* event)
    {
        (object->*method)(*static_cast<const Event*>(event));
    }

    /**
     * @brief 在主循环中逐个通知仍有效的订阅者，单个异常不影响后续回调。
     *
     * @param receivers 投递时的订阅快照。
     * @param event 本次广播共享的只读事件。
     */
    static void dispatch(const std::vector<std::weak_ptr<std::function<void(const void*)>>>& receivers,
                         const std::shared_ptr<const void>& event);

    /**
     * @brief 丢弃原实例退出后残留的任务，隔离业务回调异常。
     *
     * @param stopping 原应用与排队任务共享的退出标志。
     * @param task 本次执行的操作。
     */
    static void execute(const std::shared_ptr<std::atomic<bool>>& stopping, const std::function<void()>& task);

private:
    AsterApplication(const AsterApplication&) = delete;
    AsterApplication& operator=(const AsterApplication&) = delete;
    AsterApplication(AsterApplication&&) = delete;
    AsterApplication& operator=(AsterApplication&&) = delete;

private:
    static AsterApplication* s_instance; ///< 仅在主线程构造及析构时修改，不拥有对象。
    static std::atomic<bool> s_started; ///< Drogon 主循环每个进程只能启动一次。

    std::vector<std::string> m_arguments; ///< 启动参数快照。
    std::shared_ptr<std::atomic<bool>> m_stopping; ///< 排队任务可在应用析构后检查此标志。
    int m_exitCode; ///< 仅主线程读写的退出码。

    mutable std::mutex m_subscriptionMutex; ///< 保护投递线程读取订阅表。
    std::unordered_map<std::type_index,
        std::unordered_map<const void*, std::shared_ptr<std::function<void(const void*)>>>> m_subscriptions; ///< 按事件类型和接收地址登记。
};

#define asterApp AsterApplication::instance()
