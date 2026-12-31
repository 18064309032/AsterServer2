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
        SystemMessage, ///< 系统消息。

        // 引擎事件
        EngineStateChange, ///< 引擎状态变化。

        // 对象事件
        Timer, ///< 定时器触发。
        ChildAdded, ///< 添加子对象。
        ChildRemoved, ///< 移除子对象。
        DeferredDelete, ///< 延迟销毁对象。

        // 账户事件
        AccountChanged, ///< 当前选用账户变化。

        // 行情 API 广播通知。
        MdConnection, ///< 行情 API 前置连接状态输入。
        MdHeartbeat, ///< 行情 API 心跳告警输入。
        MdLogin, ///< 行情 API 登录回报输入。
        MdLogout, ///< 行情 API 登出回报输入。
        MdMulticast, ///< 行情 API 组播查询回报输入。
        MdError, ///< 行情 API 错误通知输入。
        MdSubscription, ///< 行情 API 订阅回报输入。
        MdTick, ///< 行情 API 未校时行情输入。
        MdForQuote, ///< 行情 API 询价通知输入。

        // 应用事件
        AppStart, ///< 应用启动指令。
        AppStop, ///< 应用停止指令。
        AppStarted, ///< 应用业务启动完成。
        AppStopped ///< 应用业务停止完成。
    };

    /**
     * @brief 标识发生状态变化的引擎。
     */
    enum class EngineType
    {
        Data, ///< 数据引擎。
        Market, ///< 行情引擎。
        Trade, ///< 交易引擎。
        Event ///< 事件引擎。
    };

    /**
     * @brief 引擎的生命周期状态，业务引擎使用 Available 和 Unavailable 表示可用性。
     */
    enum class EngineState
    {
        Created, ///< 已创建，尚未启动。
        Starting, ///< 正在初始化业务资源。
        Available, ///< 业务可用，可以接收新任务。
        Unavailable, ///< 引擎仍在运行，业务暂不可用。
        Stopping, ///< 正在停止，拒绝新任务并等待在途任务完成。
        Stopped, ///< 已完成停止，可以安全销毁。
        Running ///< 事件引擎的事件循环已运行。
    };
}
