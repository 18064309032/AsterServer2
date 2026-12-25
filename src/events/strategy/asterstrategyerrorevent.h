#pragma once

#include <string>
#include <string_view>

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 策略发生错误。
 */
class AsterStrategyErrorEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param strategyId 策略实例标识。
     * @param productCode 品种编码。
     * @param error 错误信息。
     */
    AsterStrategyErrorEvent(const std::string& strategyId,
                            const std::string& productCode,
                            const AsterError& error);
    ~AsterStrategyErrorEvent() override = default;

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
     * @brief 获取错误信息。
     *
     * @return 错误信息。
     */
    const AsterError& error() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterStrategyErrorEvent"。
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
     * @return "策略发生错误"。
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
    AsterError m_error; ///< 错误信息。
};
