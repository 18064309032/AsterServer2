#pragma once

#include <string_view>

#include "asterevent.h"
#include "astertradingcalendar.h"

/**
 * @brief 交易日历已更新。
 */
class AsterCalendarEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param calendar 交易日历。
     */
    explicit AsterCalendarEvent(const AsterTradingCalendar& calendar);
    ~AsterCalendarEvent() override = default;

public:
    /**
     * @brief 获取交易日历。
     *
     * @return 交易日历。
     */
    const AsterTradingCalendar& calendar() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterCalendarEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterDataEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "交易日历已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Data。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterTradingCalendar m_calendar; ///< 交易日历。
};
