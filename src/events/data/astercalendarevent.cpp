#include "astercalendarevent.h"

AsterCalendarEvent::AsterCalendarEvent(const AsterTradingCalendar& calendar)
    : m_calendar(calendar)
{
}

const AsterTradingCalendar& AsterCalendarEvent::calendar() const noexcept
{
    return m_calendar;
}

std::string_view AsterCalendarEvent::name() const noexcept
{
    return "AsterCalendarEvent";
}

std::string_view AsterCalendarEvent::source() const noexcept
{
    return "AsterDataEngine";
}

std::string_view AsterCalendarEvent::description() const noexcept
{
    return "交易日历已更新";
}

AsterEvent::Category AsterCalendarEvent::category() const noexcept
{
    return AsterEvent::Category::Data;
}
