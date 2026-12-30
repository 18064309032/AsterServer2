#include "asterbarquery.h"

AsterBarQuery::AsterBarQuery(const std::string& exchangeCode, const std::string& instrumentCode, const AsterInterval& interval)
    : m_exchangeCode(exchangeCode),
      m_instrumentCode(instrumentCode),
      m_interval(interval),
      m_beginTime(),
      m_endTime(),
      m_offset(0),
      m_limit(0)
{
}

const std::string& AsterBarQuery::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterBarQuery::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterInterval& AsterBarQuery::interval() const noexcept
{
    return m_interval;
}

const AsterDateTime& AsterBarQuery::beginTime() const noexcept
{
    return m_beginTime;
}

const AsterDateTime& AsterBarQuery::endTime() const noexcept
{
    return m_endTime;
}

std::size_t AsterBarQuery::offset() const noexcept
{
    return m_offset;
}

std::size_t AsterBarQuery::limit() const noexcept
{
    return m_limit;
}

void AsterBarQuery::setBeginTime(const AsterDateTime& beginTime)
{
    m_beginTime = beginTime;
}

void AsterBarQuery::setEndTime(const AsterDateTime& endTime)
{
    m_endTime = endTime;
}

void AsterBarQuery::setOffset(std::size_t offset) noexcept
{
    m_offset = offset;
}

void AsterBarQuery::setLimit(std::size_t limit) noexcept
{
    m_limit = limit;
}
