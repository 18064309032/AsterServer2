#pragma once

#include "asterevent.h"

/**
 * @brief 系统进入停止阶段时发出的通知。
 */
class AsterSystemStopEvent final : public AsterEvent
{
public:
    enum class Reason
    {
        Requested, ///< 主动请求停止。
        Signal, ///< 收到停止信号。
        Failure ///< 发生故障。
    };

public:
    /**
     * @brief 记录触发系统停止的原因。
     *
     * @param reason 停止原因。
     */
    explicit AsterSystemStopEvent(AsterSystemStopEvent::Reason reason);

public:
    /**
     * @brief 读取停止原因。
     *
     * @return 触发停机的原因。
     */
    AsterSystemStopEvent::Reason reason() const noexcept;

public:
    /**
     * @brief 复制系统停止事件及其停止原因。
     *
     * @return 保留创建时间和接受状态的事件副本，由调用方负责释放。
     */
    AsterSystemStopEvent* clone() const override;

private:
    AsterSystemStopEvent::Reason m_reason; ///< 退出原因。
};
