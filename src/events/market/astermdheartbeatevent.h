#pragma once

#include "asterevent.h"

/**
 * @brief 行情 API 的心跳告警广播通知，按值或共享只读快照持有载荷。
 */
class AsterMdHeartbeatEvent final : public AsterEvent
{
public:
    /**
     * @brief 复制输入，调用结束后不借用原始数据。
     *
     * @param seconds 心跳超时秒数。
     */
    AsterMdHeartbeatEvent(int seconds);

public:
    /**
     * @brief 读取心跳超时秒数。
     *
     * @return 保存的参数值。
     */
    int seconds() const noexcept;

public:
    /**
     * @brief 复制载荷、创建时间和接受状态。
     *
     * @return 独立事件副本，由调用方释放。
     */
    AsterMdHeartbeatEvent* clone() const override;

private:
    int m_seconds; ///< 心跳超时秒数。
};
