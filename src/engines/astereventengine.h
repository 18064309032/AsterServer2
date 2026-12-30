#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <vector>

#include <json/value.h>
#include <trantor/net/EventLoop.h>

#include "asterdatetime.h"
#include "asterstartevent.h"
#include "asterstopevent.h"

/**
 * @brief 借用 Drogon 主循环。先于业务对象构造，最后销毁。
 * 回调表仅在主线程访问。公开投递均异步执行，调用方负责借用对象的有效期。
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
     * @param argv 主程序的参数数组，按 argc 个元素复制保存字符串。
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
     * @brief 在主线程追加请求或事实的回调，不检查回调是否重复；请求派发时要求唯一处理者。
     *
     * @param type 具体事件类型，须与回调内的类型转换一致。
     * @param callback 处理函数，借用对象须存活至当前派发结束。
     *
     * @return 新增成功返回 true，空回调返回 false。
     */
    bool subscribe(std::type_index type, std::function<void(const AsterEvent&)> callback);

    /**
     * @brief 在主线程清除该类型的全部回调，供请求注销和事实退订共用，不影响当前派发快照。
     *
     * @param type 要清除的具体事件类型。
     *
     * @return 实际移除时返回 true。
     */
    bool unsubscribe(std::type_index type);

    /**
     * @brief 异步投递请求，主循环执行时必须恰好有一个处理者。
     *
     * @param event 队列任务共享持有的只读事件，投递后不得通过其他引用修改。
     *
     * @return 已提交调度返回 true，空事件或非运行状态返回 false，不代表业务完成。
     */
    bool request(std::shared_ptr<const AsterEvent> event);

    /**
     * @brief 异步发布事实，主循环复制回调列表后派发，无订阅者时正常结束。
     *
     * @param event 队列任务共享持有的只读事件，投递后不得通过其他引用修改。
     *
     * @return 已提交调度返回 true，空事件或非 Running/Stopping 状态返回 false；停止通知可发布最终不可用消息。
     */
    bool publish(std::shared_ptr<const AsterEvent> event);

    /**
     * @brief 在主循环异步执行内部回调，不查询事件表。
     *
     * @param callback 已绑定参数的回调，借用对象须存活至执行结束。
     *
     * @return 已提交调度返回 true，空回调或非运行状态返回 false。
     */
    bool post(std::function<void()> callback);

    /**
     * @brief 在主循环指定时间执行一次。
     *
     * @param time 触发时间。
     * @param callback 已绑定参数的回调，借用对象须存活至回调结束或取消生效。
     *
     * @return 定时器编号，空回调返回无效编号。
     */
    std::uint64_t runAt(const AsterDateTime& time, std::function<void()> callback);

    /**
     * @brief 在主循环延迟执行一次。
     *
     * @param interval 非负延迟。
     * @param callback 已绑定参数的回调，借用对象须存活至回调结束或取消生效。
     *
     * @return 定时器编号，空回调或负延迟返回无效编号。
     */
    std::uint64_t runAfter(std::chrono::milliseconds interval, std::function<void()> callback);

    /**
     * @brief 在主循环周期执行。
     *
     * @param interval 正数间隔。
     * @param callback 已绑定参数的回调，借用对象须存活至取消生效且在途回调结束。
     *
     * @return 定时器编号，空回调或非正间隔返回无效编号。
     */
    std::uint64_t runEvery(std::chrono::milliseconds interval, std::function<void()> callback);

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
    void start();

    /**
     * @brief 验证修改订阅及启动操作位于主线程。
     */
    void checkThread() const;

    /**
     * @brief 在主线程发出一次停止通知。
     *
     * @param code 首次退出请求指定的退出码。
     */
    void shutdown(int code);

    /**
     * @brief 在主循环调用唯一请求处理者，缺失或多于一个时记录错误。
     *
     * @param event 队列任务共享持有的只读事件。
     */
    void deliverRequest(const std::shared_ptr<const AsterEvent>& event);

    /**
     * @brief 在主循环复制并遍历事实回调，派发期间退订只影响后续事件。
     *
     * @param event 队列任务或当前停止流程共享持有的只读事件。
     */
    void deliverFact(const std::shared_ptr<const AsterEvent>& event);

private:
    AsterEventEngine(const AsterEventEngine&) = delete;
    AsterEventEngine& operator=(const AsterEventEngine&) = delete;
    AsterEventEngine(AsterEventEngine&&) = delete;
    AsterEventEngine& operator=(AsterEventEngine&&) = delete;

private:
    int m_argc; ///< 主程序的启动参数数量。
    int m_exitCode; ///< 主线程写入的退出码。
    std::vector<std::string> m_argv; ///< 按启动顺序持有的参数字符串副本。
    trantor::EventLoop* m_loop; ///< 由 Drogon 持有。
    std::atomic<AsterEventEngine::State> m_state; ///< 供其他线程读取主循环状态。
    std::unordered_map<std::type_index, std::vector<std::function<void(const AsterEvent&)>>> m_callbacks; ///< 主循环独占；请求唯一，事实多订阅。
};
