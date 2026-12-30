#include "astertickquery.h"

AsterTickQuery::AsterTickQuery(const std::string& exchangeCode, const std::string& instrumentCode)
    : m_exchangeCode(exchangeCode),
      m_instrumentCode(instrumentCode),
      m_beginTime(),
      m_endTime(),
      m_offset(0),
      m_limit(0)
{
}

const std::string& AsterTickQuery::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterTickQuery::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterDateTime& AsterTickQuery::beginTime() const noexcept
{
    return m_beginTime;
}

const AsterDateTime& AsterTickQuery::endTime() const noexcept
{
    return m_endTime;
}

std::size_t AsterTickQuery::offset() const noexcept
{
    return m_offset;
}

std::size_t AsterTickQuery::limit() const noexcept
{
    return m_limit;
}

void AsterTickQuery::setBeginTime(const AsterDateTime& beginTime)
{
    m_beginTime = beginTime;
}

void AsterTickQuery::setEndTime(const AsterDateTime& endTime)
{
    m_endTime = endTime;
}

void AsterTickQuery::setOffset(std::size_t offset) noexcept
{
    m_offset = offset;
}

void AsterTickQuery::setLimit(std::size_t limit) noexcept
{
    m_limit = limit;
}
