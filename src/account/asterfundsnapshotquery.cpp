#include "asterfundsnapshotquery.h"

AsterFundSnapshotQuery::AsterFundSnapshotQuery(std::int64_t accountId, const std::string& currency)
    : m_accountId(accountId),
      m_currency(currency),
      m_beginTime(),
      m_endTime(),
      m_offset(0),
      m_limit(0)
{
}

std::int64_t AsterFundSnapshotQuery::accountId() const noexcept
{
    return m_accountId;
}

const std::string& AsterFundSnapshotQuery::currency() const noexcept
{
    return m_currency;
}

const AsterDateTime& AsterFundSnapshotQuery::beginTime() const noexcept
{
    return m_beginTime;
}

const AsterDateTime& AsterFundSnapshotQuery::endTime() const noexcept
{
    return m_endTime;
}

std::size_t AsterFundSnapshotQuery::offset() const noexcept
{
    return m_offset;
}

std::size_t AsterFundSnapshotQuery::limit() const noexcept
{
    return m_limit;
}

void AsterFundSnapshotQuery::setBeginTime(const AsterDateTime& beginTime)
{
    m_beginTime = beginTime;
}

void AsterFundSnapshotQuery::setEndTime(const AsterDateTime& endTime)
{
    m_endTime = endTime;
}

void AsterFundSnapshotQuery::setOffset(std::size_t offset) noexcept
{
    m_offset = offset;
}

void AsterFundSnapshotQuery::setLimit(std::size_t limit) noexcept
{
    m_limit = limit;
}
