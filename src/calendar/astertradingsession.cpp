#include <stdexcept>

#include "astertradingsession.h"

AsterTradingSession::AsterTradingSession(AsterTradingSession::Type type, const AsterDateTime& start, const AsterDateTime& end)
    : m_type(type),
      m_startTime(start),
      m_endTime(end)
{
}

AsterTradingSession::Type AsterTradingSession::type() const noexcept
{
    return m_type;
}

const AsterDateTime& AsterTradingSession::startTime() const noexcept
{
    return m_startTime;
}

const AsterDateTime& AsterTradingSession::endTime() const noexcept
{
    return m_endTime;
}

bool AsterTradingSession::isValid() const noexcept
{
    return (m_type == AsterTradingSession::Type::Night || m_type == AsterTradingSession::Type::Day) &&
           m_startTime.isValid() && m_endTime.isValid() && m_startTime < m_endTime;
}

bool AsterTradingSession::contains(const AsterDateTime& point) const noexcept
{
    return isValid() && point.isValid() && point >= m_startTime && point < m_endTime;
}

bool AsterTradingSession::overlaps(const AsterTradingSession& other) const noexcept
{
    return isValid() && other.isValid() &&
           m_startTime < other.m_endTime && other.m_startTime < m_endTime;
}

std::chrono::microseconds AsterTradingSession::duration() const
{
    if (!isValid())
    {
        throw std::invalid_argument("交易时段无效，无法计算时长");
    }
    return m_startTime.durationTo(m_endTime);
}
