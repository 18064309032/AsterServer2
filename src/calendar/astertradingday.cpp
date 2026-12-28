#include <stdexcept>

#include "astertradingday.h"

AsterTradingDay::AsterTradingDay(AsterDate date)
    : m_date(date),
      m_nightLeadDays(0)
{
}

AsterTradingDay::AsterTradingDay(AsterDate date, AsterDate nightDate)
    : m_date(date),
      m_nightLeadDays(nightDate.daysTo(date))
{
    if (m_nightLeadDays <= 0)
    {
        throw std::invalid_argument("夜盘起始日必须早于交易日");
    }
}

AsterDate AsterTradingDay::date() const
{
    return m_date;
}

AsterDate AsterTradingDay::nightDate() const
{
    if (!hasNightSession())
    {
        throw std::logic_error("该交易日未安排夜盘");
    }
    return m_date.addDays(-m_nightLeadDays);
}

bool AsterTradingDay::hasNightSession() const
{
    return m_nightLeadDays > 0;
}
