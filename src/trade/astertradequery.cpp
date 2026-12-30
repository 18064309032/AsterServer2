#include "astertradequery.h"

AsterTradeQuery::AsterTradeQuery(std::int64_t accountId)
    : m_accountId(accountId),
      m_firstDay(),
      m_lastDay(),
      m_offset(0),
      m_limit(0)
{
}

std::int64_t AsterTradeQuery::accountId() const noexcept
{
    return m_accountId;
}

const AsterDate& AsterTradeQuery::firstDay() const noexcept
{
    return m_firstDay;
}

const AsterDate& AsterTradeQuery::lastDay() const noexcept
{
    return m_lastDay;
}

std::size_t AsterTradeQuery::offset() const noexcept
{
    return m_offset;
}

std::size_t AsterTradeQuery::limit() const noexcept
{
    return m_limit;
}

void AsterTradeQuery::setFirstDay(const AsterDate& firstDay)
{
    m_firstDay = firstDay;
}

void AsterTradeQuery::setLastDay(const AsterDate& lastDay)
{
    m_lastDay = lastDay;
}

void AsterTradeQuery::setOffset(std::size_t offset) noexcept
{
    m_offset = offset;
}

void AsterTradeQuery::setLimit(std::size_t limit) noexcept
{
    m_limit = limit;
}
