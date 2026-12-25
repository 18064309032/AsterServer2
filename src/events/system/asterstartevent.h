#pragma once

#include <string_view>

#include "asterevent.h"

/**
 * @brief 事件引擎已启动，业务引擎可以开始初始化。
 */
class AsterStartEvent : public AsterEvent
{
public:
    AsterStartEvent() = default;
    ~AsterStartEvent() override = default;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterStartEvent"。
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
     * @return "事件引擎已启动"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return 系统事件类别。
     */
    AsterEvent::Category category() const noexcept override;
};
