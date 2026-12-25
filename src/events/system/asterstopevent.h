#pragma once

#include <string_view>

#include "asterevent.h"

/**
 * @brief 事件引擎正在停止，业务引擎应停止事件源并完成收尾。
 */
class AsterStopEvent : public AsterEvent
{
public:
    AsterStopEvent() = default;
    ~AsterStopEvent() override = default;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterStopEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterEventEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取生命周期事件说明。
     *
     * @return "事件引擎正在停止"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return 系统事件类别。
     */
    AsterEvent::Category category() const noexcept override;
};
