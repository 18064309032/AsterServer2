#pragma once

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <type_traits>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

#include <json/value.h>
#include <trantor/net/EventLoop.h>

#include "asterdatetime.h"
#include "astereventsubscription.h"
#include "events/asterstartevent.h"
#include "events/asterstopevent.h"

/**
 * @brief 借用 Drogon 主循环。先于业务对象构造，最后销毁。
 * 订阅变更在主线程完成。投递均异步执行，调用方负责借用对象的有效期。
 */
class AsterEventEngine
{
public:
    /// 主循环生命周期，仅由主线程修改。
    enum class State
    {
        Created,
        Starting,
        Running,
        Stopping,
        Stopped
    };

    /**
     * @brief 在主线程加载可执行文件目录下的 config/asterserver.json，加载失败时传递异常。
     *
     * @param argc 主程序的启动参数数量。
     * @param argv 借用主程序的参数数组及字符串，须在引擎存活期间保持有效。
     */
    AsterEventEngine(int argc, char** argv);

    /**
     * @brief 主循环返回且所有投递源停止后销毁。
     */
    ~AsterEventEngine();

public:
    /**
     * @brief 读取配置文件的 custom_config 节点，构造完成后即可访问。
     *
     * @return Drogon 持有的只读配置引用。
     */
    const Json::Value& config() const;

    /**
     * @brief 主线程进入 Drogon 主循环，每个进程只运行一次。
     *
     * @return 退出码，重复运行返回 EXIT_FAILURE。
     */
    int exec();

    /**
     * @brief 请求正常退出，等价于 exit(EXIT_SUCCESS)。
     */
    void quit();

    /**
     * @brief 可从其他线程请求退出，主循环处理第一次请求时派发停止通知。
     *
     * @param code 返回给 exec() 调用者的退出码。
     */
    void exit(int code);

    /**
     * @brief 查询主循环是否已启动且尚未返回。
     *
     * @return 收尾阶段仍返回 true。
     */
    bool isRunning() const noexcept;

    /**
     * @brief 获取主循环当前的生命周期状态。
     * @return 调用时的状态快照。
     */
    AsterEventEngine::State state() const noexcept;

    /**
     * @brief 在主线程按静态类型注册唯一的指定调用对象。
     *
     * @param object 借用至注销且所有已投递调用完成。
     * @return 注册成功返回 true，空指针或类型已注册返回 false。
     */
    template<typename T>
    [[nodiscard]] bool registerObject(T* object)
    {
        checkThread();
        std::lock_guard<std::mutex> lock(m_registryMutex);
        return object != nullptr && m_objects.emplace(typeid(T), object).second;
    }

    /**
     * @brief 在主线程注销对象，不影响事件订阅和已投递的调用。
     *
     * @param object 注册时使用的同类型对象指针。
     * @return 类型和地址均匹配并成功注销时返回 true。
     */
    template<typename T>
    bool unregisterObject(T* object)
    {
        checkThread();
        std::lock_guard<std::mutex> lock(m_registryMutex);
        const decltype(m_objects)::iterator it = m_objects.find(typeid(T));
        if (it == m_objects.end() || it->second != object)
        {
            return false;
        }
        m_objects.erase(it);
        return true;
    }

    /**
     * @brief 根据成员函数参数订阅事件，同一对象每种类型只能登记一次。
     *
     * @param object 退订前有效的接收对象。
     * @param method 接收事件常量引用的成员函数。
     *
     * @return 新增成功返回 true，空指针或重复登记返回 false。
     */
    template<typename T, typename Event>
    bool subscribe(T* object, void (T::*method)(const Event&))
    {
        checkThread();
        std::lock_guard<std::mutex> lock(m_registryMutex);
        if (object == nullptr || method == nullptr)
        {
            return false;
        }
        decltype(m_subscriptions)::mapped_type& subscriptions = m_subscriptions[typeid(Event)];
        if (std::ranges::find(subscriptions, object, &AsterEventSubscription::object) != subscriptions.end())
        {
            return false;
        }
        subscriptions.push_back(std::make_shared<AsterEventSubscription>(object, method));
        return true;
    }

    /**
     * @brief 在主线程取消指定事件，排队中的旧订阅随之失效。
     *
     * @param object 原订阅对象。
     *
     * @return 实际移除订阅时返回 true。
     */
    template<typename Event, typename T>
    bool unsubscribe(T* object)
    {
        checkThread();
        std::lock_guard<std::mutex> lock(m_registryMutex);
        const decltype(m_subscriptions)::iterator it = m_subscriptions.find(typeid(Event));
        if (it == m_subscriptions.end())
        {
            return false;
        }
        std::vector<std::shared_ptr<AsterEventSubscription>>& subscriptions = it->second;
        const std::vector<std::shared_ptr<AsterEventSubscription>>::iterator position =
            std::ranges::find(subscriptions, object, &AsterEventSubscription::object);
        if (position == subscriptions.end())
        {
            return false;
        }
        subscriptions.erase(position);
        return true;
    }

    /**
     * @brief 在主线程退订全部事件，不取消指定调用或定时器。
     *
     * @param object 原订阅对象。
     *
     * @return 移除的订阅数量。
     */
    std::size_t unsubscribe(const void* object);

    /**
     * @brief 向投递时已订阅的对象异步派发同一份只读快照。
     *
     * @param event 按值保存，支持移动。无订阅者时不入队。
     * @return 运行中且有订阅者时，提交调度后返回 true。
     */
    template<typename Event>
    requires (!std::is_member_function_pointer_v<std::remove_cvref_t<Event>>)
    bool post(Event&& event)
    {
        if (m_state.load() != AsterEventEngine::State::Running)
        {
            return false;
        }
        std::vector<std::weak_ptr<AsterEventSubscription>> receivers = subscribers(typeid(std::remove_cvref_t<Event>));
        if (receivers.empty())
        {
            return false;
        }
        m_loop->queueInLoop(std::bind_front(&dispatch, std::move(receivers),
                                             std::make_shared<const std::remove_cvref_t<Event>>(std::forward<Event>(event))));
        return true;
    }

    /**
     * @brief 在主循环异步执行一次指定调用，不查询订阅表。
     *
     * @param object 必须存活到调用结束，通常是由 main 持有的业务引擎。
     * @param method 接收对象的成员函数。
     * @param args 按值保存的参数，裸指针和视图不延长所指数据的生命周期。
     * @return 运行中且对象和方法有效时，提交调度后返回 true。
     */
    template<typename T, typename Method, typename... Args>
    requires std::is_member_function_pointer_v<Method>
    bool post(T* object, Method method, Args&&... args)
    {
        if (object == nullptr || method == nullptr || m_state.load() != AsterEventEngine::State::Running)
        {
            return false;
        }
        m_loop->queueInLoop(std::bind_front(method, object, std::forward<Args>(args)...));
        return true;
    }

    /**
     * @brief 按成员函数所属类型查找投递时注册的对象，异步调用一次。
     *
     * @param method 注册类型的成员函数。
     * @param args 按值保存的参数，裸指针和视图不延长所指数据的生命周期。
     * @return 已入队返回 true，未注册或投递失败返回 false。
     */
    template<typename T, typename Method, typename... Args>
    requires std::is_function_v<Method>
    [[nodiscard]] bool post(Method T::*method, Args&&... args)
    {
        T* object;
        {
            std::lock_guard<std::mutex> lock(m_registryMutex);
            const decltype(m_objects)::const_iterator it = m_objects.find(typeid(T));
            if (it == m_objects.end())
            {
                return false;
            }
            object = static_cast<T*>(it->second);
        }
        return post(object, method, std::forward<Args>(args)...);
    }

    /**
     * @brief 在主循环指定时间执行一次。
     *
     * @param time 触发时间。
     * @param object 借用至回调完成或取消生效。
     * @param method 接收对象的成员函数。
     * @param args 按值保存的参数。
     *
     * @return 定时器编号，空指针返回无效编号。
     */
    template<typename T, typename Method, typename... Args>
    requires std::is_member_function_pointer_v<Method>
    std::uint64_t runAt(const AsterDateTime& time, T* object, Method method, Args&&... args)
    {
        if (object == nullptr || method == nullptr)
        {
            return trantor::InvalidTimerId;
        }
        return m_loop->runAt(trantor::Date(time.microsecondsSinceEpoch()),
                             std::bind_front(method, object, std::forward<Args>(args)...));
    }

    /**
     * @brief 在主循环延迟执行一次。
     *
     * @param interval 非负延迟。
     * @param object 借用至回调完成或取消生效。
     * @param method 接收对象的成员函数。
     * @param args 按值保存的参数。
     *
     * @return 定时器编号，空指针或负延迟返回无效编号。
     */
    template<typename T, typename Method, typename... Args>
    requires std::is_member_function_pointer_v<Method>
    std::uint64_t runAfter(std::chrono::milliseconds interval, T* object, Method method, Args&&... args)
    {
        if (object == nullptr || method == nullptr || interval.count() < 0)
        {
            return trantor::InvalidTimerId;
        }
        return m_loop->runAfter(interval, std::bind_front(method, object, std::forward<Args>(args)...));
    }

    /**
     * @brief 在主循环周期执行。
     *
     * @param interval 正数间隔。
     * @param object 借用至定时器取消生效且在途回调完成。
     * @param method 接收对象的成员函数。
     * @param args 每次调用复用的参数副本。
     *
     * @return 定时器编号，空指针或非正间隔返回无效编号。
     */
    template<typename T, typename Method, typename... Args>
    requires std::is_member_function_pointer_v<Method>
    std::uint64_t runEvery(std::chrono::milliseconds interval, T* object, Method method, Args&&... args)
    {
        if (object == nullptr || method == nullptr || interval.count() <= 0)
        {
            return trantor::InvalidTimerId;
        }
        return m_loop->runEvery(interval, std::bind_front(method, object, std::forward<Args>(args)...));
    }

    /**
     * @brief 取消后续调度，不等待已经执行的回调。
     *
     * @param id 创建定时器时返回的编号。
     */
    void cancelTimer(std::uint64_t id);

private:
    /**
     * @brief 由 Drogon 在主循环启动时通知。
     */
    void onStarted();

    /**
     * @brief 验证修改订阅及启动操作位于主线程。
     */
    void checkThread() const;

    /**
     * @brief 持锁复制弱引用，派发回调时不持锁。
     *
     * @param type 事件类型。
     *
     * @return 当前订阅回调的弱引用。
     */
    std::vector<std::weak_ptr<AsterEventSubscription>> subscribers(std::type_index type) const;

    /**
     * @brief 在主线程发出一次停止通知。
     *
     * @param code 首次退出请求指定的退出码。
     */
    void shutdown(int code);

private:
    /**
     * @brief 调用仍然有效的接收者。
     *
     * @param receivers 投递时记录的订阅。
     * @param event 由当前任务持有的事件。
     */
    static void dispatch(const std::vector<std::weak_ptr<AsterEventSubscription>>& receivers,
                         const std::shared_ptr<const void>& event);

private:
    AsterEventEngine(const AsterEventEngine&) = delete;
    AsterEventEngine& operator=(const AsterEventEngine&) = delete;
    AsterEventEngine(AsterEventEngine&&) = delete;
    AsterEventEngine& operator=(AsterEventEngine&&) = delete;

private:
    const int m_argc; ///< 主程序的启动参数数量。
    char** const m_argv; ///< 借用 main 的启动参数数组。
    trantor::EventLoop* const m_loop; ///< 由 Drogon 持有。
    std::atomic<AsterEventEngine::State> m_state; ///< 供其他线程读取主循环状态。
    int m_exitCode; ///< 主线程写入的退出码。

    mutable std::mutex m_registryMutex; ///< 保护跨线程读取的对象注册表和订阅表。
    std::unordered_map<std::type_index, void*> m_objects; ///< 每种类型借用一个指定调用对象。
    std::unordered_map<std::type_index,
                       std::vector<std::shared_ptr<AsterEventSubscription>>> m_subscriptions; ///< 每种事件按接收对象登记。
};
