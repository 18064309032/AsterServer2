#include <algorithm>
#include <cstdint>
#include <functional>
#include <set>

#include "astertradingcalendar.h"

AsterTradingCalendar::AsterTradingCalendar() noexcept
    : m_startDate()
    , m_endDate()
    , m_tradingDays()
{
}

AsterTradingCalendar::AsterTradingCalendar(const AsterDate& startDate, const AsterDate& endDate, const std::vector<AsterTradingDay>& tradingDays)
    : AsterTradingCalendar()
{
    if (!startDate.isValid() || !endDate.isValid() || startDate > endDate)
    {
        return;
    }
    std::set<AsterDate> nights;
    for (const AsterTradingDay& day : tradingDays)
    {
        if (!day.isValid() || day.date() < startDate || day.date() > endDate)
        {
            return;
        }
        if (day.hasNightSession() && !nights.insert(day.nightDate()).second)
        {
            return;
        }
    }

    std::vector<AsterTradingDay> sorted(tradingDays);
    std::ranges::sort(sorted, std::ranges::less(), &AsterTradingDay::date);
    if (std::ranges::adjacent_find(sorted, std::ranges::equal_to(), &AsterTradingDay::date) != sorted.end())
    {
        return;
    }
    m_startDate = startDate;
    m_endDate = endDate;
    m_tradingDays.swap(sorted);
}

bool AsterTradingCalendar::isValid() const noexcept
{
    return m_startDate.isValid() && m_endDate.isValid() && m_startDate <= m_endDate;
}

bool AsterTradingCalendar::isEmpty() const noexcept
{
    return m_tradingDays.empty();
}

AsterDate AsterTradingCalendar::startDate() const noexcept
{
    return m_startDate;
}

AsterDate AsterTradingCalendar::endDate() const noexcept
{
    return m_endDate;
}

bool AsterTradingCalendar::contains(const AsterDate& date) const noexcept
{
    return date.isValid() && date >= m_startDate && date <= m_endDate;
}

bool AsterTradingCalendar::isTradingDay(const AsterDate& date) const noexcept
{
    return tradingDay(date).isValid();
}

bool AsterTradingCalendar::isClosedDay(const AsterDate& date) const noexcept
{
    return contains(date) && !isTradingDay(date);
}

bool AsterTradingCalendar::hasNightSession(const AsterDate& tradingDay) const noexcept
{
    return this->tradingDay(tradingDay).hasNightSession();
}

AsterTradingDay AsterTradingCalendar::tradingDay(const AsterDate& date) const noexcept
{
    const std::vector<AsterTradingDay>::const_iterator it =
        std::ranges::lower_bound(m_tradingDays, date, std::ranges::less(), &AsterTradingDay::date);
    return it != m_tradingDays.end() && it->date() == date ? *it : AsterTradingDay{};
}

AsterDate AsterTradingCalendar::nightDate(const AsterDate& tradingDay) const noexcept
{
    return this->tradingDay(tradingDay).nightDate();
}

AsterDate AsterTradingCalendar::tradingDayForNight(const AsterDate& nightDate) const noexcept
{
    if (!nightDate.isValid())
    {
        return AsterDate();
    }
    const std::vector<AsterTradingDay>::const_iterator it = std::ranges::find(m_tradingDays, nightDate, &AsterTradingDay::nightDate);
    return it == m_tradingDays.end() ? AsterDate{} : it->date();
}

AsterDate AsterTradingCalendar::previousTradingDay(const AsterDate& date) const noexcept
{
    return addTradingDays(date, -1);
}

AsterDate AsterTradingCalendar::nextTradingDay(const AsterDate& date) const noexcept
{
    return addTradingDays(date, 1);
}

AsterDate AsterTradingCalendar::addTradingDays(const AsterDate& date, int days) const noexcept
{
    if (!contains(date))
    {
        return AsterDate();
    }
    if (days == 0)
    {
        return date;
    }
    const std::vector<AsterTradingDay>::const_iterator boundary = days > 0
        ? std::ranges::upper_bound(m_tradingDays, date, std::ranges::less(), &AsterTradingDay::date)
        : std::ranges::lower_bound(m_tradingDays, date, std::ranges::less(), &AsterTradingDay::date);
    const std::int64_t index = (boundary - m_tradingDays.begin()) + static_cast<std::int64_t>(days) - (days > 0 ? 1 : 0);
    if (index < 0 || index >= static_cast<std::int64_t>(m_tradingDays.size()))
    {
        return AsterDate();
    }
    return m_tradingDays[static_cast<std::size_t>(index)].date();
}

int AsterTradingCalendar::tradingDaysTo(const AsterDate& from, const AsterDate& to) const noexcept
{
    if (!contains(from) || !contains(to))
    {
        return 0;
    }
    const std::vector<AsterTradingDay>::const_iterator first =
        std::ranges::upper_bound(m_tradingDays, from, std::ranges::less(), &AsterTradingDay::date);
    const std::vector<AsterTradingDay>::const_iterator last =
        std::ranges::upper_bound(m_tradingDays, to, std::ranges::less(), &AsterTradingDay::date);
    return static_cast<int>(last - first);
}

const std::vector<AsterTradingDay>& AsterTradingCalendar::tradingDays() const noexcept
{
    return m_tradingDays;
}

std::vector<AsterTradingDay> AsterTradingCalendar::tradingDays(const AsterDate& from, const AsterDate& to) const
{
    if (!contains(from) || !contains(to) || from > to)
    {
        return std::vector<AsterTradingDay>();
    }
    const std::vector<AsterTradingDay>::const_iterator first =
        std::ranges::lower_bound(m_tradingDays, from, std::ranges::less(), &AsterTradingDay::date);
    const std::vector<AsterTradingDay>::const_iterator last =
        std::ranges::upper_bound(m_tradingDays, to, std::ranges::less(), &AsterTradingDay::date);
    return std::vector<AsterTradingDay>(first, last);
}

bool AsterTradingCalendar::operator==(const AsterTradingCalendar& other) const noexcept
{
    return m_startDate == other.m_startDate && m_endDate == other.m_endDate && m_tradingDays == other.m_tradingDays;
}
