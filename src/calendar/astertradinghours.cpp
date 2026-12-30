#include <algorithm>
#include <functional>
#include <stdexcept>

#include "astertradinghours.h"

AsterTradingHours::AsterTradingHours(const AsterTradingDay& day)
    : m_exchangeCode(day.exchangeCode()),
      m_productCode(day.productCode()),
      m_calendarDate(day.calendarDate()),
      m_tradingDay(day.isTradingDay()),
      m_sessions()
{
    if (!m_tradingDay)
    {
        if (day.nightAuctionStart().isValid() || day.nightAuctionMatch().isValid() ||
            day.nightOpen().isValid() || day.nightClose().isValid() ||
            day.dayAuctionStart().isValid() || day.dayAuctionMatch().isValid() ||
            day.morningOpen().isValid() || day.morningBreakStart().isValid() ||
            day.morningBreakEnd().isValid() || day.lunchStart().isValid() ||
            day.afternoonOpen().isValid() || day.dayClose().isValid())
        {
            throw std::invalid_argument("休市日不能包含交易时间节点");
        }
        return;
    }

    if (day.nightOpen().isValid() != day.nightClose().isValid())
    {
        throw std::invalid_argument("夜盘开闭时间必须成对设置");
    }
    if (day.nightOpen().isValid())
    {
        m_sessions.emplace_back(AsterTradingSession::Type::Night, day.nightOpen(), day.nightClose());
    }

    if (day.morningOpen().isValid() != day.dayClose().isValid())
    {
        throw std::invalid_argument("日盘开闭时间必须成对设置");
    }
    if (day.morningBreakStart().isValid() != day.morningBreakEnd().isValid())
    {
        throw std::invalid_argument("上午小节休息时间必须成对设置");
    }
    if (day.lunchStart().isValid() != day.afternoonOpen().isValid())
    {
        throw std::invalid_argument("午间休市时间必须成对设置");
    }
    if (!day.morningOpen().isValid() &&
        (day.morningBreakStart().isValid() || day.lunchStart().isValid()))
    {
        throw std::invalid_argument("缺少日盘开闭时间，不能设置日盘休息节点");
    }
    if (day.morningOpen().isValid())
    {
        AsterDateTime start = day.morningOpen();
        if (day.morningBreakStart().isValid())
        {
            if (day.morningBreakStart() >= day.morningBreakEnd())
            {
                throw std::invalid_argument("上午小节休息开始必须早于结束");
            }
            m_sessions.emplace_back(AsterTradingSession::Type::Day, start, day.morningBreakStart());
            start = day.morningBreakEnd();
        }
        if (day.lunchStart().isValid())
        {
            if (day.lunchStart() >= day.afternoonOpen())
            {
                throw std::invalid_argument("午间休市开始必须早于下午开盘");
            }
            m_sessions.emplace_back(AsterTradingSession::Type::Day, start, day.lunchStart());
            start = day.afternoonOpen();
        }
        m_sessions.emplace_back(AsterTradingSession::Type::Day, start, day.dayClose());
    }

    if (m_sessions.empty())
    {
        throw std::invalid_argument("交易日必须包含连续交易区间");
    }
    for (const AsterTradingSession& session : m_sessions)
    {
        if (!session.isValid())
        {
            throw std::invalid_argument("连续交易区间边界缺失或顺序无效");
        }
    }
    std::ranges::sort(m_sessions, std::ranges::less(), &AsterTradingSession::startTime);
    for (std::size_t i = 1; i < m_sessions.size(); ++i)
    {
        if (m_sessions[i - 1].overlaps(m_sessions[i]))
        {
            throw std::invalid_argument("连续交易区间重叠");
        }
    }
}

const std::string& AsterTradingHours::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterTradingHours::productCode() const noexcept
{
    return m_productCode;
}

const AsterDate& AsterTradingHours::calendarDate() const noexcept
{
    return m_calendarDate;
}

bool AsterTradingHours::isTradingDay() const noexcept
{
    return m_tradingDay;
}

const std::vector<AsterTradingSession>& AsterTradingHours::sessions() const noexcept
{
    return m_sessions;
}

std::size_t AsterTradingHours::sessionCount() const noexcept
{
    return m_sessions.size();
}

bool AsterTradingHours::hasNightSession() const noexcept
{
    for (const AsterTradingSession& session : m_sessions)
    {
        if (session.type() == AsterTradingSession::Type::Night)
        {
            return true;
        }
    }
    return false;
}

const AsterTradingSession* AsterTradingHours::sessionAt(const AsterDateTime& point) const
{
    if (!point.isValid())
    {
        throw std::invalid_argument("查询交易区间需要有效时间");
    }
    for (const AsterTradingSession& session : m_sessions)
    {
        if (session.contains(point))
        {
            return &session;
        }
    }
    return nullptr;
}

bool AsterTradingHours::contains(const AsterDateTime& point) const
{
    return sessionAt(point) != nullptr;
}

AsterDateTime AsterTradingHours::firstOpenTime() const
{
    return m_sessions.empty() ? AsterDateTime() : m_sessions.front().startTime();
}

AsterDateTime AsterTradingHours::lastCloseTime() const
{
    return m_sessions.empty() ? AsterDateTime() : m_sessions.back().endTime();
}

bool AsterTradingHours::nextBoundary(const AsterDateTime& point, AsterDateTime& boundary) const
{
    if (!point.isValid())
    {
        throw std::invalid_argument("查询下一交易边界需要有效时间");
    }
    for (const AsterTradingSession& session : m_sessions)
    {
        if (session.startTime() > point)
        {
            boundary = session.startTime();
            return true;
        }
        if (session.endTime() > point)
        {
            boundary = session.endTime();
            return true;
        }
    }
    return false;
}

std::chrono::microseconds AsterTradingHours::tradingDuration() const
{
    std::chrono::microseconds total(0);
    for (const AsterTradingSession& session : m_sessions)
    {
        total += session.duration();
    }
    return total;
}

std::chrono::microseconds AsterTradingHours::elapsedTradingDuration(const AsterDateTime& point) const
{
    if (!point.isValid())
    {
        throw std::invalid_argument("累计交易时长需要有效时间");
    }
    std::chrono::microseconds elapsed(0);
    for (const AsterTradingSession& session : m_sessions)
    {
        if (point <= session.startTime())
        {
            break;
        }
        elapsed += session.startTime().durationTo(std::min(point, session.endTime()));
    }
    return elapsed;
}
