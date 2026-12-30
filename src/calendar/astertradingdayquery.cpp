#include "astertradingdayquery.h"

AsterTradingDayQuery::AsterTradingDayQuery(const std::string& exchangeCode, const std::string& productCode)
    : m_exchangeCode(exchangeCode),
      m_productCode(productCode),
      m_firstDay(),
      m_lastDay()
{
}

const std::string& AsterTradingDayQuery::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterTradingDayQuery::productCode() const noexcept
{
    return m_productCode;
}

const AsterDate& AsterTradingDayQuery::firstDay() const noexcept
{
    return m_firstDay;
}

const AsterDate& AsterTradingDayQuery::lastDay() const noexcept
{
    return m_lastDay;
}

void AsterTradingDayQuery::setFirstDay(const AsterDate& firstDay)
{
    m_firstDay = firstDay;
}

void AsterTradingDayQuery::setLastDay(const AsterDate& lastDay)
{
    m_lastDay = lastDay;
}
