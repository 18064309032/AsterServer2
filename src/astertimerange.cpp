#include "astertimerange.h"

AsterTimeRange::AsterTimeRange() noexcept
    : m_start()
    , m_end()
{
}

AsterTimeRange::AsterTimeRange(const AsterTime& start, const AsterTime& end) noexcept
    : m_start(start)
    , m_end(end)
{
}

bool AsterTimeRange::isNull() const noexcept
{
    return m_start.isNull() && m_end.isNull();
}

bool AsterTimeRange::isValid() const noexcept
{
    return m_start.isValid() && m_end.isValid();
}

bool AsterTimeRange::isEmpty() const noexcept
{
    return isValid() && m_start == m_end;
}

AsterTime AsterTimeRange::start() const noexcept
{
    return m_start;
}

AsterTime AsterTimeRange::end() const noexcept
{
    return m_end;
}

void AsterTimeRange::setStart(const AsterTime& start) noexcept
{
    m_start = start;
}

void AsterTimeRange::setEnd(const AsterTime& end) noexcept
{
    m_end = end;
}

bool AsterTimeRange::crossesMidnight() const noexcept
{
    return isValid() && m_end < m_start;
}

bool AsterTimeRange::contains(const AsterTime& time) const noexcept
{
    if (!isValid() || !time.isValid())
    {
        return false;
    }
    if (crossesMidnight())
    {
        return time >= m_start || time < m_end;
    }
    return time >= m_start && time < m_end;
}

bool AsterTimeRange::contains(const AsterTimeRange& range) const noexcept
{
    if (!isValid() || !range.isValid())
    {
        return false;
    }
    if (range.isEmpty())
    {
        return true;
    }
    const int offset = AsterTimeRange(m_start, range.m_start).durationMSecs();
    return offset + range.durationMSecs() <= durationMSecs();
}

bool AsterTimeRange::intersects(const AsterTimeRange& range) const noexcept
{
    if (!isValid() || !range.isValid() || isEmpty() || range.isEmpty())
    {
        return false;
    }
    return contains(range.m_start) || range.contains(m_start);
}

bool AsterTimeRange::isAdjacentTo(const AsterTimeRange& range) const noexcept
{
    return isValid() && range.isValid() && !isEmpty() && !range.isEmpty() &&
           (m_end == range.m_start || m_start == range.m_end) && !intersects(range);
}

int AsterTimeRange::durationSecs() const noexcept
{
    return durationMSecs() / 1000;
}

int AsterTimeRange::durationMSecs() const noexcept
{
    if (!isValid())
    {
        return 0;
    }
    const int delta = m_start.msecsTo(m_end);
    return delta < 0 ? delta + m_msecsPerDay : delta;
}

std::chrono::milliseconds AsterTimeRange::duration() const noexcept
{
    return std::chrono::milliseconds{durationMSecs()};
}

std::string AsterTimeRange::toString() const
{
    return toString("HH:mm:ss");
}

std::string AsterTimeRange::toString(std::string_view format) const
{
    if (!isValid())
    {
        return std::string();
    }
    const std::string first = m_start.toString(format);
    const std::string last = m_end.toString(format);
    if (first.empty() || last.empty())
    {
        return std::string();
    }
    return first + "-" + last;
}

bool AsterTimeRange::operator==(const AsterTimeRange& other) const noexcept
{
    return m_start == other.m_start && m_end == other.m_end;
}

AsterTimeRange AsterTimeRange::fromString(std::string_view text)
{
    return fromString(text, "HH:mm:ss");
}

AsterTimeRange AsterTimeRange::fromString(std::string_view text, std::string_view format)
{
    std::size_t separator = 0;
    for (const char character : format)
    {
        if (character == '-')
        {
            separator = text.find('-', separator);
            if (separator == std::string_view::npos)
            {
                return AsterTimeRange();
            }
            ++separator;
        }
    }
    separator = text.find('-', separator);
    if (separator == std::string_view::npos)
    {
        return AsterTimeRange();
    }
    const AsterTime first = AsterTime::fromString(text.substr(0, separator), format);
    const AsterTime last = AsterTime::fromString(text.substr(separator + 1), format);
    if (!first.isValid() || !last.isValid())
    {
        return AsterTimeRange();
    }
    return AsterTimeRange(first, last);
}
