#include "astertradingdayevent.h"

AsterTradingDayEvent::AsterTradingDayEvent(const AsterDate& previousTradingDay,
                                           const AsterDate& currentTradingDay)
    : m_previousTradingDay(previousTradingDay)
    , m_currentTradingDay(currentTradingDay)
{
}

const AsterDate& AsterTradingDayEvent::previousTradingDay() const noexcept
{
    return m_previousTradingDay;
}

const AsterDate& AsterTradingDayEvent::currentTradingDay() const noexcept
{
    return m_currentTradingDay;
}

std::string_view AsterTradingDayEvent::name() const noexcept
{
    return "AsterTradingDayEvent";
}

std::string_view AsterTradingDayEvent::source() const noexcept
{
    return "AsterMarketEngine";
}

std::string_view AsterTradingDayEvent::description() const noexcept
{
    return "交易日已切换";
}

AsterEvent::Category AsterTradingDayEvent::category() const noexcept
{
    return AsterEvent::Category::Market;
}
