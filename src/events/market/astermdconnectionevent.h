#pragma once

#include "asterevent.h"

/**
 * @brief 行情 API 的前置连接状态广播通知，按值或共享只读快照持有载荷。
 */
class AsterMdConnectionEvent final : public AsterEvent
{
public:
    enum class State
    {
        Connected, ///< 前置已连接。
        Disconnected ///< 前置已断开。
    };

public:
    /**
     * @brief 复制输入，调用结束后不借用原始数据。
     *
     * @param state 连接状态。
     * @param reason 断开原因，连接成功时为零。
     */
    AsterMdConnectionEvent(State state, int reason);

public:
    /**
     * @brief 读取连接状态。
     *
     * @return 保存的参数值。
     */
    State state() const noexcept;

    /**
     * @brief 读取断开原因，连接成功时为零。
     *
     * @return 保存的参数值。
     */
    int reason() const noexcept;

public:
    /**
     * @brief 复制载荷、创建时间和接受状态。
     *
     * @return 独立事件副本，由调用方释放。
     */
    AsterMdConnectionEvent* clone() const override;

private:
    State m_state; ///< 连接状态。
    int m_reason; ///< 断开原因，连接成功时为零。
};
