#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>
#include <list>
#include <memory>
#include <mutex>
#include <utility>
#include <vector>

#include <trantor/net/EventLoop.h>

#include "asterevent.h"

class AsterObject;
class AsterThreadData;

/**
 * @brief 借用 Drogon 主循环。先于业务对象构造，最后销毁。
 * 同步发送借用事件，异步投递接管事件所有权。
 */
class AsterEventEngine
{
public:
    /// 主循环生命周期，允许其他线程请求进入停止阶段。
    enum class State
    {
        Created,
        Starting,
        Running,
        Stopping,
        Stopped
    };

    /**
     * @brief 借用 Drogon 主循环并关联当前线程上下文。
     *
     * @throws std::logic_error 当前线程已关联其他事件引擎。
     */
    AsterEventEngine();

    /**
     * @brief 主循环返回且所有投递源停止后，在创建线程解除关联并销毁引擎。
     */
    virtual ~AsterEventEngine();

public:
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
     * @brief 启动或运行期间可跨线程请求退出，仅第一次有效请求决定退出码。
     *
     * @param code 返回给 exec() 调用者的退出码。
     */
    void exit(int code = 0);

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
     * @brief 在接收对象所属线程同步发送事件，返回前完成过滤和处理。
     *
     * @param receiver 关联当前引擎的接收对象。
     * @param event 调用方持有的事件，发送期间必须有效。
     *
     * @return 事件被拦截或接收对象已处理时返回真。
     * @throws std::invalid_argument 接收对象或事件为空。
     * @throws std::logic_error 跨线程发送或接收对象不属于当前引擎。
     */
    bool sendEvent(AsterObject* receiver, AsterEvent* event);

    /**
     * @brief 在所属线程登记全局广播接收对象，重复登记无效。
     *
     * @param receiver 借用的同线程对象，销毁前必须移出广播名单。
     * @throws std::invalid_argument 接收对象为空。
     * @throws std::logic_error 调用线程不符或接收对象不属于当前引擎。
     */
    void addBroadcastReceiver(AsterObject* receiver);

    /**
     * @brief 在所属线程移除广播接收对象，立即影响尚未发送的广播。
     *
     * @param receiver 要移除的对象，未登记时无需处理。
     * @throws std::logic_error 调用方不在引擎所属线程。
     */
    void removeBroadcastReceiver(AsterObject* receiver);

    /**
     * @brief 在所属线程按登记顺序同步广播，每个接收对象独立过滤和处理事件副本。
     *
     * @param event 调用期间借用的原始事件，广播期间新增的对象从下次广播开始接收。
     * @throws std::invalid_argument 事件为空、类型为 None 或仅适用于指定对象。
     * @throws std::logic_error 调用方不在引擎所属线程。
     */
    void broadcastEvent(AsterEvent* event);

    /**
     * @brief 从任意线程异步投递事件，由主循环按入队顺序派发。
     *
     * @param receiver 借用的接收对象，开始析构前须停止向它投递。
     * @param event 转移所有权的事件，投递失败时也会释放。
     *
     * @return 成功入队返回真，引擎未处于运行状态时返回假。
     * @throws std::invalid_argument 接收对象或事件为空。
     * @throws std::logic_error 接收对象不属于当前引擎。
     */
    bool postEvent(AsterObject* receiver, std::unique_ptr<AsterEvent> event);

    /**
     * @brief 在主线程同步派发本批已入队事件，派发期间新增的事件留给下一批。
     *
     * @throws std::logic_error 调用方不在主线程。
     */
    void sendPostedEvents();

    /**
     * @brief 在所属线程移除发给指定对象的所有待派发事件，不中断正在处理的事件。
     *
     * @param receiver 要清理的接收对象。
     * @throws std::invalid_argument 接收对象为空。
     * @throws std::logic_error 调用方不在引擎所属线程。
     */
    void removePostedEvents(AsterObject* receiver);

    /**
     * @brief 在所属线程登记周期定时器，到期时向接收对象同步发送定时器事件。
     *
     * @param interval 大于零的触发间隔。
     * @param receiver 借用的同线程接收对象。
     *
     * @return 定时器编号，间隔无效或调度失败时返回 trantor::InvalidTimerId。
     * @throws std::invalid_argument 接收对象为空。
     * @throws std::logic_error 调用线程不符或接收对象不属于当前引擎。
     */
    std::uint64_t registerTimer(std::chrono::milliseconds interval, AsterObject* receiver);

    /**
     * @brief 在所属线程注销定时器，忽略未登记或接收对象不匹配的编号。
     *
     * @param timerId 登记时返回的编号。
     * @param receiver 指定时仅注销该对象的定时器，省略时仅按编号注销。
     * @throws std::logic_error 调用方不在引擎所属线程。
     */
    void unregisterTimer(std::uint64_t timerId, AsterObject* receiver = nullptr);

    /**
     * @brief 在所属线程注销指定对象的全部定时器。
     *
     * @param receiver 要清理的接收对象。
     * @throws std::logic_error 调用方不在引擎所属线程。
     */
    void unregisterTimers(AsterObject* receiver);

private:
    /**
     * @brief 定时器仍有效时发送到期事件。
     *
     * @param receiver 登记时借用的接收对象。
     * @param timerId 注销后失效的编号弱引用。
     */
    static void dispatchTimerEvent(AsterObject* receiver, std::weak_ptr<std::uint64_t> timerId);

protected:
    /**
     * @brief 在发送条件检查通过后执行过滤，未被拦截的事件交给接收对象。
     *
     * @param receiver 当前线程内的接收对象。
     * @param event 发送期间借用的事件。
     *
     * @return 被过滤器拦截时返回真，否则返回接收对象的处理结果。
     */
    virtual bool notify(AsterObject* receiver, AsterEvent* event);

private:
    AsterEventEngine(const AsterEventEngine&) = delete;
    AsterEventEngine& operator=(const AsterEventEngine&) = delete;
    AsterEventEngine(AsterEventEngine&&) = delete;
    AsterEventEngine& operator=(AsterEventEngine&&) = delete;

private:
    std::mutex m_exitMutex; ///< 同步退出请求与主循环返回时的收尾操作。
    int m_exitCode; ///< 首次有效退出请求指定的退出码。
    AsterThreadData* m_threadData; ///< 借用的创建线程上下文，析构时解除关联。
    trantor::EventLoop* m_loop; ///< 由 Drogon 持有。
    std::atomic<AsterEventEngine::State> m_state; ///< 供其他线程读取主循环状态。
    std::vector<AsterObject*> m_broadcastReceivers; ///< 按登记顺序借用的广播接收对象，仅所属线程访问。
    std::mutex m_postedEventsMutex; ///< 保护异步事件入队和批量取出。
    std::list<std::pair<AsterObject*, std::unique_ptr<AsterEvent>>> m_postedEvents; ///< 借用接收对象，独占待派发事件。
    decltype(m_postedEvents) m_dispatchingEvents; ///< 主线程已取出但尚未发送的事件。
    std::vector<std::pair<AsterObject*, std::shared_ptr<std::uint64_t>>> m_timers; ///< 借用接收对象，持有活动定时器编号。
};
