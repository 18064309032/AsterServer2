#include "astertradingday.h"

AsterTradingDay::AsterTradingDay() noexcept
    : m_date()
    , m_nightDate()
{
}

AsterTradingDay::AsterTradingDay(const AsterDate& date) noexcept
    : m_date(date)
    , m_nightDate()
{
}

AsterTradingDay::AsterTradingDay(const AsterDate& date, const AsterDate& nightDate) noexcept
    : m_date(date)
    , m_nightDate(nightDate)
{
    if (!date.isValid() || (nightDate.isValid() && nightDate >= date))
    {
        m_date = AsterDate();
        m_nightDate = AsterDate();
    }
}

bool AsterTradingDay::isValid() const noexcept
{
    return m_date.isValid();
}

AsterDate AsterTradingDay::date() const noexcept
{
    return m_date;
}

AsterDate AsterTradingDay::nightDate() const noexcept
{
    return m_nightDate;
}

bool AsterTradingDay::hasNightSession() const noexcept
{
    return m_nightDate.isValid();
}

bool AsterTradingDay::operator==(const AsterTradingDay& other) const noexcept
{
    return m_date == other.m_date && m_nightDate == other.m_nightDate;
}
