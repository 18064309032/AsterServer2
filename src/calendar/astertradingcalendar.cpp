#include <algorithm>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <utility>

#include "astertradingcalendar.h"

AsterTradingCalendar::AsterTradingCalendar(std::string exchangeId, AsterDate start, AsterDate end, std::vector<AsterTradingDay> days)
    : m_exchangeId(std::move(exchangeId)),
      m_startDate(start),
      m_endDate(end),
      m_tradingDays(std::move(days))
{
    if (m_exchangeId.empty() || start > end)
    {
        throw std::invalid_argument("交易所或日历范围无效");
    }
    std::ranges::sort(m_tradingDays, std::ranges::less(), &AsterTradingDay::date);
    const AsterTradingDay* previous = nullptr;
    for (const AsterTradingDay& day : m_tradingDays)
    {
        if (!covers(day.date()) || (previous && previous->date() == day.date()))
        {
            throw std::invalid_argument("交易日重复或超出日历范围");
        }
        if (previous && day.hasNightSession() && day.nightDate() < previous->date())
        {
            throw std::invalid_argument("夜盘起点跨越已登记的交易日");
        }
        previous = &day;
    }
}

const std::string& AsterTradingCalendar::exchangeId() const
{
    return m_exchangeId;
}

AsterDate AsterTradingCalendar::startDate() const
{
    return m_startDate;
}

AsterDate AsterTradingCalendar::endDate() const
{
    return m_endDate;
}

bool AsterTradingCalendar::covers(const AsterDate& date) const
{
    return date >= m_startDate && date <= m_endDate;
}

bool AsterTradingCalendar::isTradingDay(const AsterDate& date) const
{
    return tradingDay(date) != nullptr;
}

const AsterTradingDay* AsterTradingCalendar::tradingDay(const AsterDate& date) const
{
    const std::size_t index = lowerIndex(date);
    if (index == m_tradingDays.size() || m_tradingDays[index].date() != date)
    {
        return nullptr;
    }
    return &m_tradingDays[index];
}

std::vector<AsterTradingDay> AsterTradingCalendar::tradingDays(const AsterDate& first, const AsterDate& last) const
{
    if (first > last)
    {
        throw std::invalid_argument("交易日查询范围倒置");
    }
    const std::size_t begin = lowerIndex(first);
    const std::size_t end = lowerIndex(last) + (isTradingDay(last) ? 1 : 0);
    return std::vector<AsterTradingDay>(m_tradingDays.begin() + begin, m_tradingDays.begin() + end);
}

const AsterTradingDay* AsterTradingCalendar::previousTradingDay(const AsterDate& date) const
{
    const std::size_t index = lowerIndex(date);
    return index == 0 ? nullptr : &m_tradingDays[index - 1];
}

const AsterTradingDay* AsterTradingCalendar::nextTradingDay(const AsterDate& date) const
{
    const std::size_t index = lowerIndex(date) + (isTradingDay(date) ? 1 : 0);
    return index < m_tradingDays.size() ? &m_tradingDays[index] : nullptr;
}

const AsterTradingDay* AsterTradingCalendar::addTradingDays(const AsterDate& date, int count) const
{
    if (!isTradingDay(date))
    {
        throw std::invalid_argument("偏移起点必须是交易日");
    }
    const std::int64_t index = static_cast<std::int64_t>(lowerIndex(date)) + count;
    if (index < 0 || index >= static_cast<std::int64_t>(m_tradingDays.size()))
    {
        return nullptr;
    }
    return &m_tradingDays[static_cast<std::size_t>(index)];
}

int AsterTradingCalendar::tradingDaysTo(const AsterDate& first, const AsterDate& last) const
{
    if (!isTradingDay(first) || !isTradingDay(last))
    {
        throw std::invalid_argument("两个日期均须为交易日");
    }
    return static_cast<int>(lowerIndex(last)) - static_cast<int>(lowerIndex(first));
}

const AsterTradingDay* AsterTradingCalendar::tradingDayForNight(const AsterDate& date) const
{
    const AsterTradingDay* next = nextTradingDay(date);
    if (!next)
    {
        throw std::out_of_range("缺少后续交易日，无法确定夜盘归属");
    }
    return next->hasNightSession() && next->nightDate() == date ? next : nullptr;
}

const AsterTradingDay* AsterTradingCalendar::resolveTradingDay(const AsterDateTime& point, const AsterTradingHours& hours, const std::chrono::time_zone& zone) const
{
    const AsterDate local = point.date(zone);
    const std::size_t first = lowerIndex(local);
    const AsterTradingDay* match = nullptr;
    // 当日日盘和下一交易日的夜盘可能落在同一个自然日。
    for (std::size_t i = first; i < m_tradingDays.size(); ++i)
    {
        const AsterTradingDay& candidate = m_tradingDays[i];
        if (hours.contains(point, candidate, zone))
        {
            if (match)
            {
                throw std::invalid_argument("时间点同时属于两个交易日");
            }
            match = &candidate;
        }
        if (candidate.date() > local)
        {
            break;
        }
    }
    if (!match && hours.hasNightSession() && !nextTradingDay(local))
    {
        throw std::out_of_range("日历末端缺少夜盘归属依据");
    }
    return match;
}

std::size_t AsterTradingCalendar::lowerIndex(const AsterDate& date) const
{
    if (!covers(date))
    {
        throw std::out_of_range("查询日期超出交易日历覆盖范围");
    }
    return static_cast<std::size_t>(std::ranges::lower_bound(m_tradingDays, date, std::ranges::less(),
                                                            &AsterTradingDay::date) - m_tradingDays.begin());
}
