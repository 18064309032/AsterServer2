#pragma once

#include <string_view>

#include "asterdate.h"
#include "asterevent.h"

/**
 * @brief 交易日已切换。
 */
class AsterTradingDayEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param previousTradingDay 上一交易日。
     * @param currentTradingDay 当前交易日。
     */
    AsterTradingDayEvent(const AsterDate& previousTradingDay, const AsterDate& currentTradingDay);
    ~AsterTradingDayEvent() override = default;

public:
    /**
     * @brief 获取上一交易日。
     *
     * @return 上一交易日。
     */
    const AsterDate& previousTradingDay() const noexcept;

    /**
     * @brief 获取当前交易日。
     *
     * @return 当前交易日。
     */
    const AsterDate& currentTradingDay() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterTradingDayEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterMarketEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "交易日已切换"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Market。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterDate m_previousTradingDay; ///< 上一交易日。
    AsterDate m_currentTradingDay; ///< 当前交易日。
};
