#pragma once

#include "asterevent.h"

/**
 * @brief 应用业务满足启动完成条件后的通知，不表示底层主循环刚开始运行。
 */
class AsterAppStartedEvent final : public AsterEvent
{
public:
    /**
     * @brief 创建应用业务启动完成通知，不携带额外载荷。
     */
    AsterAppStartedEvent();

public:
    /**
     * @brief 复制完整通知，保留创建时间和接受状态。
     *
     * @return 独立的事件副本，由调用方负责释放。
     */
    AsterAppStartedEvent* clone() const override;
};
