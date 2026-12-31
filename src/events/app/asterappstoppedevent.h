#pragma once

#include "asterevent.h"

/**
 * @brief 所有业务引擎停止完成后的应用通知，不表示主循环或进程已经退出。
 */
class AsterAppStoppedEvent final : public AsterEvent
{
public:
    /**
     * @brief 创建应用业务停止完成通知，在退出主循环前同步分发。
     */
    AsterAppStoppedEvent();

public:
    /**
     * @brief 复制完整通知，保留创建时间和接受状态。
     *
     * @return 独立的事件副本，由调用方负责释放。
     */
    AsterAppStoppedEvent* clone() const override;
};
