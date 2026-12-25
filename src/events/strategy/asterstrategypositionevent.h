#pragma once

#include <string>
#include <string_view>

#include "asterevent.h"
#include "asterposition.h"

/**
 * @brief 策略持仓已更新。
 */
class AsterStrategyPositionEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param strategyId 策略实例标识。
     * @param productCode 品种编码。
     * @param position 持仓快照。
     * @param managed 是否由该策略管理。
     */
    AsterStrategyPositionEvent(const std::string& strategyId,
                               const std::string& productCode,
                               const AsterPosition& position,
                               bool managed);
    ~AsterStrategyPositionEvent() override = default;

public:
    /**
     * @brief 获取策略实例标识。
     *
     * @return 策略实例标识。
     */
    const std::string& strategyId() const noexcept;

    /**
     * @brief 获取品种编码。
     *
     * @return 品种编码。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 获取持仓快照。
     *
     * @return 持仓快照。
     */
    const AsterPosition& position() const noexcept;

    /**
     * @brief 获取是否由该策略管理。
     *
     * @return 是否由该策略管理。
     */
    bool managed() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterStrategyPositionEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterStrategyEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "策略持仓已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Strategy。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_strategyId; ///< 策略实例标识。
    std::string m_productCode; ///< 品种编码。
    AsterPosition m_position; ///< 持仓快照。
    bool m_managed; ///< 是否由该策略管理。
};
