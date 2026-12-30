#include "astersettlementquery.h"

AsterSettlementQuery::AsterSettlementQuery(std::int64_t accountId, const std::string& currency)
    : m_accountId(accountId),
      m_currency(currency),
      m_firstDay(),
      m_lastDay(),
      m_offset(0),
      m_limit(0)
{
}

std::int64_t AsterSettlementQuery::accountId() const noexcept
{
    return m_accountId;
}

const std::string& AsterSettlementQuery::currency() const noexcept
{
    return m_currency;
}

const AsterDate& AsterSettlementQuery::firstDay() const noexcept
{
    return m_firstDay;
}

const AsterDate& AsterSettlementQuery::lastDay() const noexcept
{
    return m_lastDay;
}

std::size_t AsterSettlementQuery::offset() const noexcept
{
    return m_offset;
}

std::size_t AsterSettlementQuery::limit() const noexcept
{
    return m_limit;
}

void AsterSettlementQuery::setFirstDay(const AsterDate& firstDay)
{
    m_firstDay = firstDay;
}

void AsterSettlementQuery::setLastDay(const AsterDate& lastDay)
{
    m_lastDay = lastDay;
}

void AsterSettlementQuery::setOffset(std::size_t offset) noexcept
{
    m_offset = offset;
}

void AsterSettlementQuery::setLimit(std::size_t limit) noexcept
{
    m_limit = limit;
}
