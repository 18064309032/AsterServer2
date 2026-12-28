#include <algorithm>
#include <ranges>
#include <stdexcept>
#include <tuple>
#include <utility>

#include "astertradinghours.h"

AsterTradingHours::AsterTradingHours(std::vector<AsterTradingSession> sessions)
    : m_sessions(std::move(sessions))
{
    if (m_sessions.empty())
    {
        throw std::invalid_argument("交易时段不能为空");
    }
    std::sort(m_sessions.begin(), m_sessions.end(), startsBefore);
    const AsterTradingSession& first = m_sessions.front();
    const AsterTradingSession& last = m_sessions.back();
    if (first.type() == AsterSessionType::Night && last.type() == AsterSessionType::Day &&
        first.startDayOffset() == 0 && first.startTime() < last.endTime())
    {
        throw std::invalid_argument("夜盘起点早于当日日盘结束时间");
    }
    for (std::size_t i = 1; i < m_sessions.size(); ++i)
    {
        const AsterTradingSession& previous = m_sessions[i - 1];
        const AsterTradingSession& current = m_sessions[i];
        if (previous.type() != current.type() && previous.endDayOffset() == 1 &&
            previous.endTime() > current.startTime())
        {
            throw std::invalid_argument("跨日夜盘与次日日盘重叠");
        }
        if (previous.type() == current.type() &&
            (previous.endDayOffset() > current.startDayOffset() ||
             (previous.endDayOffset() == current.startDayOffset() && previous.endTime() > current.startTime())))
        {
            throw std::invalid_argument("交易时段重叠");
        }
    }
}

const std::vector<AsterTradingSession>& AsterTradingHours::sessions() const
{
    return m_sessions;
}

std::size_t AsterTradingHours::sessionCount() const
{
    return m_sessions.size();
}

bool AsterTradingHours::hasNightSession() const
{
    return !m_sessions.empty() && m_sessions.front().type() == AsterSessionType::Night;
}

const AsterTradingSession* AsterTradingHours::sessionAt(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    for (const AsterTradingSession& session : m_sessions)
    {
        if (session.contains(point, day, zone))
        {
            return &session;
        }
    }
    return nullptr;
}

bool AsterTradingHours::contains(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    return sessionAt(point, day, zone) != nullptr;
}

AsterDateTime AsterTradingHours::firstOpenTime(const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    for (const AsterTradingSession& session : m_sessions)
    {
        if (session.isScheduled(day))
        {
            return session.startDateTime(day, zone);
        }
    }
    throw std::logic_error("当日没有有效交易时段");
}

AsterDateTime AsterTradingHours::lastCloseTime(const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    for (const AsterTradingSession& session : std::views::reverse(m_sessions))
    {
        if (session.isScheduled(day))
        {
            return session.endDateTime(day, zone);
        }
    }
    throw std::logic_error("当日没有有效交易时段");
}

bool AsterTradingHours::nextBoundary(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone, AsterDateTime& boundary) const
{
    for (const AsterTradingSession& session : m_sessions)
    {
        if (!session.isScheduled(day))
        {
            continue;
        }
        const AsterDateTime start = session.startDateTime(day, zone);
        if (start > point)
        {
            boundary = start;
            return true;
        }
        const AsterDateTime end = session.endDateTime(day, zone);
        if (end > point)
        {
            boundary = end;
            return true;
        }
    }
    return false;
}

std::chrono::microseconds AsterTradingHours::tradingDuration(const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    if (m_sessions.empty() || (!day.hasNightSession() && m_sessions.back().type() == AsterSessionType::Night))
    {
        return std::chrono::microseconds::zero();
    }
    return elapsedTradingDuration(lastCloseTime(day, zone), day, zone);
}

std::chrono::microseconds AsterTradingHours::elapsedTradingDuration(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone) const
{
    std::chrono::microseconds elapsed(0);
    std::chrono::sys_time<std::chrono::microseconds> previousEnd = std::chrono::sys_time<std::chrono::microseconds>::min();
    for (const AsterTradingSession& session : m_sessions)
    {
        if (!session.isScheduled(day))
        {
            continue;
        }
        const AsterDateTime start = session.startDateTime(day, zone);
        const AsterDateTime end = session.endDateTime(day, zone);
        if (end <= start || start.toChrono() < previousEnd)
        {
            throw std::invalid_argument("实际交易时段倒置或重叠");
        }
        if (point > start)
        {
            elapsed += start.durationTo(std::min(point, end));
        }
        previousEnd = end.toChrono();
    }
    return elapsed;
}

bool AsterTradingHours::startsBefore(const AsterTradingSession& left, const AsterTradingSession& right)
{
    return std::make_tuple(left.type(), left.startDayOffset(), left.startTime()) <
           std::make_tuple(right.type(), right.startDayOffset(), right.startTime());
}
