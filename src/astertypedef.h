#pragma once

namespace Aster
{
    /**
     * @brief 标识发生的事件，同一事件类可承载多种事件类型。
     */
    enum class EventType
    {
        None = 0, ///< 无事件。

        // 系统事件
        SystemStart, ///< 系统启动。
        SystemStop, ///< 系统停止。
        SystemMessage, ///< 系统消息。

        // 引擎事件
        EngineStateChange, ///< 引擎状态变化。

        // 对象事件
        Timer, ///< 定时器触发。
        ChildAdded, ///< 添加子对象。
        ChildRemoved, ///< 移除子对象。
        DeferredDelete ///< 延迟销毁对象。
    };

    /**
     * @brief 标识发生状态变化的业务引擎。
     */
    enum class EngineType
    {
        Data, ///< 数据引擎。
        Market, ///< 行情引擎。
        Trade ///< 交易引擎。
    };

    /**
     * @brief 业务引擎的生命周期状态。
     */
    enum class EngineState
    {
        Created, ///< 已创建，尚未启动。
        Starting, ///< 正在初始化业务资源。
        Available, ///< 业务可用，可以接收新任务。
        Unavailable, ///< 引擎仍在运行，业务暂不可用。
        Stopping, ///< 正在停止，拒绝新任务并等待在途任务完成。
        Stopped ///< 已完成停止，可以安全销毁。
    };
}
