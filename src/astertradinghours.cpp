#include <cstddef>

#include "astertradinghours.h"

AsterTradingHours::AsterTradingHours() noexcept
    : m_day()
    , m_night()
{
}

AsterTradingHours::AsterTradingHours(const std::vector<AsterTimeRange>& day, const std::vector<AsterTimeRange>& night)
    : AsterTradingHours()
{
    if (day.empty() || !validRanges(day) || !validRanges(night))
    {
        return;
    }
    for (const AsterTimeRange& dayRange : day)
    {
        for (const AsterTimeRange& nightRange : night)
        {
            if (dayRange.intersects(nightRange))
            {
                return;
            }
        }
    }
    m_day = day;
    m_night = night;
}

bool AsterTradingHours::isValid() const noexcept
{
    return !m_day.empty();
}

bool AsterTradingHours::isEmpty() const noexcept
{
    return m_day.empty() && m_night.empty();
}

const std::vector<AsterTimeRange>& AsterTradingHours::day() const noexcept
{
    return m_day;
}

const std::vector<AsterTimeRange>& AsterTradingHours::night() const noexcept
{
    return m_night;
}

bool AsterTradingHours::hasNightSession() const noexcept
{
    return !m_night.empty();
}

bool AsterTradingHours::contains(const AsterTime& time) const noexcept
{
    return isDaySession(time) || isNightSession(time);
}

bool AsterTradingHours::isDaySession(const AsterTime& time) const noexcept
{
    return containsTime(m_day, time);
}

bool AsterTradingHours::isNightSession(const AsterTime& time) const noexcept
{
    return containsTime(m_night, time);
}

std::chrono::milliseconds AsterTradingHours::duration() const noexcept
{
    return dayDuration() + nightDuration();
}

std::chrono::milliseconds AsterTradingHours::dayDuration() const noexcept
{
    return totalDuration(m_day);
}

std::chrono::milliseconds AsterTradingHours::nightDuration() const noexcept
{
    return totalDuration(m_night);
}

bool AsterTradingHours::operator==(const AsterTradingHours& other) const noexcept
{
    return m_day == other.m_day && m_night == other.m_night;
}

bool AsterTradingHours::validRanges(const std::vector<AsterTimeRange>& ranges) noexcept
{
    for (std::size_t i = 0; i < ranges.size(); ++i)
    {
        if (!ranges[i].isValid() || ranges[i].isEmpty())
        {
            return false;
        }
        for (std::size_t j = 0; j < i; ++j)
        {
            if (ranges[i].intersects(ranges[j]))
            {
                return false;
            }
        }
    }
    return true;
}

bool AsterTradingHours::containsTime(const std::vector<AsterTimeRange>& ranges, const AsterTime& time) noexcept
{
    for (const AsterTimeRange& range : ranges)
    {
        if (range.contains(time))
        {
            return true;
        }
    }
    return false;
}

std::chrono::milliseconds AsterTradingHours::totalDuration(const std::vector<AsterTimeRange>& ranges) noexcept
{
    std::chrono::milliseconds total{0};
    for (const AsterTimeRange& range : ranges)
    {
        total += range.duration();
    }
    return total;
}
