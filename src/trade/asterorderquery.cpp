#include "asterorderquery.h"

AsterOrderQuery::AsterOrderQuery(std::int64_t accountId)
    : m_accountId(accountId),
      m_firstDay(),
      m_lastDay(),
      m_offset(0),
      m_limit(0)
{
}

std::int64_t AsterOrderQuery::accountId() const noexcept
{
    return m_accountId;
}

const AsterDate& AsterOrderQuery::firstDay() const noexcept
{
    return m_firstDay;
}

const AsterDate& AsterOrderQuery::lastDay() const noexcept
{
    return m_lastDay;
}

std::size_t AsterOrderQuery::offset() const noexcept
{
    return m_offset;
}

std::size_t AsterOrderQuery::limit() const noexcept
{
    return m_limit;
}

void AsterOrderQuery::setFirstDay(const AsterDate& firstDay)
{
    m_firstDay = firstDay;
}

void AsterOrderQuery::setLastDay(const AsterDate& lastDay)
{
    m_lastDay = lastDay;
}

void AsterOrderQuery::setOffset(std::size_t offset) noexcept
{
    m_offset = offset;
}

void AsterOrderQuery::setLimit(std::size_t limit) noexcept
{
    m_limit = limit;
}
