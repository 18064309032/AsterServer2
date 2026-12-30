#include "asterpositionsnapshotquery.h"

AsterPositionSnapshotQuery::AsterPositionSnapshotQuery(std::int64_t accountId)
    : m_accountId(accountId),
      m_beginTime(),
      m_endTime(),
      m_offset(0),
      m_limit(0)
{
}

std::int64_t AsterPositionSnapshotQuery::accountId() const noexcept
{
    return m_accountId;
}

const AsterDateTime& AsterPositionSnapshotQuery::beginTime() const noexcept
{
    return m_beginTime;
}

const AsterDateTime& AsterPositionSnapshotQuery::endTime() const noexcept
{
    return m_endTime;
}

std::size_t AsterPositionSnapshotQuery::offset() const noexcept
{
    return m_offset;
}

std::size_t AsterPositionSnapshotQuery::limit() const noexcept
{
    return m_limit;
}

void AsterPositionSnapshotQuery::setBeginTime(const AsterDateTime& beginTime)
{
    m_beginTime = beginTime;
}

void AsterPositionSnapshotQuery::setEndTime(const AsterDateTime& endTime)
{
    m_endTime = endTime;
}

void AsterPositionSnapshotQuery::setOffset(std::size_t offset) noexcept
{
    m_offset = offset;
}

void AsterPositionSnapshotQuery::setLimit(std::size_t limit) noexcept
{
    m_limit = limit;
}
