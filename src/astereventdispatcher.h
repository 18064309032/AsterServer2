#pragma once

#include <list>
#include <memory>
#include <mutex>
#include <utility>

class AsterEvent;
class AsterObject;
class AsterThreadData;

namespace trantor
{
class EventLoop;
}

/**
 * @brief 持有内部事件队列并负责派发，底层任务由 Drogon 主循环驱动。
 */
class AsterEventDispatcher
{
public:
    /**
     * @brief 借用当前线程上下文和 Drogon 主循环，不启动底层框架。
     */
    AsterEventDispatcher();

    /**
     * @brief 底层循环结束且外部投递停止后销毁，释放派发器持有的队列。
     */
    ~AsterEventDispatcher();

public:
    /**
     * @brief 将事件移入派发器队列，Started 时安排批量派发，Created 和 Starting 时只入队。
     * 事件引擎须先完成接收对象归属、事件有效性和广播类型校验。
     *
     * @param receiver 借用的接收对象，空指针表示广播，销毁前须停止外部投递。
     * @param event 非空事件，转移所有权，入队失败时也会释放。
     *
     * @return 成功入队返回真，循环处于 Stopping 或 Stopped 时返回假。
     */
    bool postEvent(AsterObject* receiver, std::unique_ptr<AsterEvent> event);

    /**
     * @brief 在所属线程且循环处于 Started 时取出一批事件，交给事件引擎发送或广播。
     * 由所属底层循环调度，分发期间不持有队列锁，新投递的事件留给下一批。
     */
    void sendPostedEvents();

    /**
     * @brief 移除指定对象在待投递队列及当前批次中的事件，不中断正在处理的事件。
     *
     * @param receiver 非空的接收对象。
     *
     * @throws std::logic_error 调用方不在所属线程。
     */
    void removePostedEvents(AsterObject* receiver);

    /**
     * @brief 清空派发器队列并复位派发标记，事件在释放队列锁后销毁。
     * 仅在所属线程、底层循环已结束且外部投递停止后调用。
     */
    void clearPostedEvents();

private:
    AsterEventDispatcher(const AsterEventDispatcher&) = delete;
    AsterEventDispatcher& operator=(const AsterEventDispatcher&) = delete;
    AsterEventDispatcher(AsterEventDispatcher&&) = delete;
    AsterEventDispatcher& operator=(AsterEventDispatcher&&) = delete;

private:
    AsterThreadData* m_threadData; ///< 借用的所属线程上下文。
    trantor::EventLoop* m_loop; ///< 借用的 Drogon 主循环，仅用于安排派发任务。
    std::mutex m_eventMutex; ///< 保护事件队列和调度标记。

    std::list<std::pair<AsterObject*, std::unique_ptr<AsterEvent>>> m_pendingEvents; ///< 等待派发的事件，借用接收对象并拥有事件。
    std::list<std::pair<AsterObject*, std::unique_ptr<AsterEvent>>> m_dispatchingEvents; ///< 所属线程当前批次中尚未派发的事件。

    bool m_dispatchScheduled; ///< 是否已安排底层派发任务，在队列锁保护下访问。
};
