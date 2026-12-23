#include <charconv>
#include <system_error>

#include "asterinterval.h"

AsterInterval::AsterInterval() noexcept
    : m_value(0)
    , m_unit(Aster::IntervalUnit::Unknown)
{
}

AsterInterval::AsterInterval(int value, Aster::IntervalUnit unit) noexcept
    : AsterInterval()
{
    if (value > 0 && unit >= Aster::IntervalUnit::Second && unit <= Aster::IntervalUnit::Year)
    {
        m_value = value;
        m_unit = unit;
    }
}

bool AsterInterval::isValid() const noexcept
{
    return m_value > 0;
}

int AsterInterval::value() const noexcept
{
    return m_value;
}

Aster::IntervalUnit AsterInterval::unit() const noexcept
{
    return m_unit;
}

bool AsterInterval::isIntraday() const noexcept
{
    return isValid() && m_unit <= Aster::IntervalUnit::Hour;
}

bool AsterInterval::isCalendar() const noexcept
{
    return m_unit >= Aster::IntervalUnit::Day;
}

std::int64_t AsterInterval::toSeconds() const noexcept
{
    const std::int64_t count = m_value;
    switch (m_unit)
    {
    case Aster::IntervalUnit::Second:
        return count;
    case Aster::IntervalUnit::Minute:
        return count * 60;
    case Aster::IntervalUnit::Hour:
        return count * 3600;
    default:
        return 0;
    }
}

std::int64_t AsterInterval::toMilliseconds() const noexcept
{
    return toSeconds() * 1000;
}

std::int64_t AsterInterval::toMinutes() const noexcept
{
    const std::int64_t seconds = toSeconds();
    return seconds % 60 == 0 ? seconds / 60 : 0;
}

std::int64_t AsterInterval::toHours() const noexcept
{
    const std::int64_t seconds = toSeconds();
    return seconds % 3600 == 0 ? seconds / 3600 : 0;
}

bool AsterInterval::isMultipleOf(const AsterInterval& other) const noexcept
{
    return multipleOf(other) > 0;
}

std::int64_t AsterInterval::multipleOf(const AsterInterval& other) const noexcept
{
    if (!isValid() || !other.isValid())
    {
        return 0;
    }
    if (m_unit == other.m_unit)
    {
        return m_value % other.m_value == 0 ? m_value / other.m_value : 0;
    }
    const std::int64_t count = isIntraday() ? toSeconds() : monthCount();
    const std::int64_t base = isIntraday() ? other.toSeconds() : other.monthCount();
    return base > 0 && count % base == 0 ? count / base : 0;
}

std::string AsterInterval::toString() const
{
    switch (m_unit)
    {
    case Aster::IntervalUnit::Second:
        return std::to_string(m_value) + 's';
    case Aster::IntervalUnit::Minute:
        return std::to_string(m_value) + 'm';
    case Aster::IntervalUnit::Hour:
        return std::to_string(m_value) + 'h';
    case Aster::IntervalUnit::Day:
        return std::to_string(m_value) + 'd';
    case Aster::IntervalUnit::Week:
        return std::to_string(m_value) + 'w';
    case Aster::IntervalUnit::Month:
        return std::to_string(m_value) + 'M';
    case Aster::IntervalUnit::Quarter:
        return std::to_string(m_value) + 'Q';
    case Aster::IntervalUnit::Year:
        return std::to_string(m_value) + 'Y';
    default:
        return std::string();
    }
}

bool AsterInterval::operator==(const AsterInterval& other) const noexcept
{
    return m_value == other.m_value && m_unit == other.m_unit;
}

AsterInterval AsterInterval::seconds(int value) noexcept
{
    return AsterInterval(value, Aster::IntervalUnit::Second);
}

AsterInterval AsterInterval::minutes(int value) noexcept
{
    return AsterInterval(value, Aster::IntervalUnit::Minute);
}

AsterInterval AsterInterval::hours(int value) noexcept
{
    return AsterInterval(value, Aster::IntervalUnit::Hour);
}

AsterInterval AsterInterval::days(int value) noexcept
{
    return AsterInterval(value, Aster::IntervalUnit::Day);
}

AsterInterval AsterInterval::weeks(int value) noexcept
{
    return AsterInterval(value, Aster::IntervalUnit::Week);
}

AsterInterval AsterInterval::months(int value) noexcept
{
    return AsterInterval(value, Aster::IntervalUnit::Month);
}

AsterInterval AsterInterval::quarters(int value) noexcept
{
    return AsterInterval(value, Aster::IntervalUnit::Quarter);
}

AsterInterval AsterInterval::years(int value) noexcept
{
    return AsterInterval(value, Aster::IntervalUnit::Year);
}

AsterInterval AsterInterval::fromString(std::string_view text) noexcept
{
    if (text.size() < 2)
    {
        return AsterInterval();
    }
    const char* end = text.data() + text.size() - 1;
    int value = 0;
    const std::from_chars_result result = std::from_chars(text.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end)
    {
        return AsterInterval();
    }
    switch (text.back())
    {
    case 's':
        return seconds(value);
    case 'm':
        return minutes(value);
    case 'h':
        return hours(value);
    case 'd':
        return days(value);
    case 'w':
        return weeks(value);
    case 'M':
        return months(value);
    case 'Q':
        return quarters(value);
    case 'Y':
        return years(value);
    default:
        return AsterInterval();
    }
}

std::int64_t AsterInterval::monthCount() const noexcept
{
    const std::int64_t count = m_value;
    switch (m_unit)
    {
    case Aster::IntervalUnit::Month:
        return count;
    case Aster::IntervalUnit::Quarter:
        return count * 3;
    case Aster::IntervalUnit::Year:
        return count * 12;
    default:
        return 0;
    }
}

std::size_t std::hash<AsterInterval>::operator()(const AsterInterval& interval) const noexcept
{
    const std::uint64_t key = (static_cast<std::uint64_t>(interval.value()) << 8) |
                              static_cast<std::uint8_t>(interval.unit());
    return std::hash<std::uint64_t>{}(key);
}
