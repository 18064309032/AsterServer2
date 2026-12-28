#include <stdexcept>

#include "astertradingsession.h"

AsterTradingSession::AsterTradingSession(AsterSessionType type, AsterTime start, AsterTime end, int startDayOffset, int endDayOffset)
    : m_type(type),
      m_startTime(start),
      m_endTime(end),
      m_startDayOffset(startDayOffset),
      m_endDayOffset(endDayOffset)
{
    if ((type != AsterSessionType::Day && type != AsterSessionType::Night) ||
        startDayOffset < 0 || endDayOffset < startDayOffset || endDayOffset > 1 ||
        (type == AsterSessionType::Day && endDayOffset != 0))
    {
        throw std::invalid_argument("交易时段类型或日期偏移无效");
    }
    if (duration() <= std::chrono::microseconds::zero() || duration() > std::chrono::days(1))
    {
        throw std::invalid_argument("交易时段长度必须大于零且不超过一天");
    }
}

AsterSessionType AsterTradingSession::type() const
{
    return m_type;
}

AsterTime AsterTradingSession::startTime() const
{
    return m_startTime;
}

AsterTime AsterTradingSession::endTime() const
{
    return m_endTime;
}

int AsterTradingSession::startDayOffset() const
{
    return m_startDayOffset;
}

int AsterTradingSession::endDayOffset() const
{
    return m_endDayOffset;
}

bool AsterTradingSession::isOvernight() const
{
    return m_endDayOffset != m_startDayOffset;
}

std::chrono::microseconds AsterTradingSession::duration() const
{
    return std::chrono::days(m_endDayOffset - m_startDayOffset) + m_startTime.durationTo(m_endTime);
}

AsterDateTime AsterTradingSession::startDateTime(const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    const AsterDate base = m_type == AsterSessionType::Night ? day.nightDate() : day.date();
    return AsterDateTime::fromDateTime(base.addDays(m_startDayOffset), m_startTime, zone);
}

AsterDateTime AsterTradingSession::endDateTime(const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    const AsterDate base = m_type == AsterSessionType::Night ? day.nightDate() : day.date();
    return AsterDateTime::fromDateTime(base.addDays(m_endDayOffset), m_endTime, zone);
}

bool AsterTradingSession::isScheduled(const AsterTradingDay& day) const
{
    return m_type == AsterSessionType::Day || day.hasNightSession();
}

bool AsterTradingSession::contains(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    return isScheduled(day) && point >= startDateTime(day, zone) && point < endDateTime(day, zone);
}

bool AsterTradingSession::overlaps(const AsterTradingSession& other, const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    return isScheduled(day) && other.isScheduled(day) &&
           startDateTime(day, zone) < other.endDateTime(day, zone) &&
           other.startDateTime(day, zone) < endDateTime(day, zone);
}
