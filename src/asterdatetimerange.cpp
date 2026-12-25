#include "asterdatetimerange.h"

AsterDateTimeRange::AsterDateTimeRange() noexcept
    : m_start()
    , m_end()
{
}

AsterDateTimeRange::AsterDateTimeRange(const AsterDateTime& start, const AsterDateTime& end)
    : m_start(start)
    , m_end(end)
{
}

bool AsterDateTimeRange::isNull() const noexcept
{
    return m_start.isNull() && m_end.isNull();
}

bool AsterDateTimeRange::isValid() const noexcept
{
    return m_start.isValid() && m_end.isValid() && m_start <= m_end;
}

bool AsterDateTimeRange::isEmpty() const noexcept
{
    return isValid() && m_start == m_end;
}

const AsterDateTime& AsterDateTimeRange::start() const noexcept
{
    return m_start;
}

const AsterDateTime& AsterDateTimeRange::end() const noexcept
{
    return m_end;
}

void AsterDateTimeRange::setStart(const AsterDateTime& start)
{
    m_start = start;
}

void AsterDateTimeRange::setEnd(const AsterDateTime& end)
{
    m_end = end;
}

bool AsterDateTimeRange::contains(const AsterDateTime& dateTime) const noexcept
{
    return isValid() && dateTime.isValid() && m_start <= dateTime && dateTime < m_end;
}

bool AsterDateTimeRange::contains(const AsterDateTimeRange& range) const noexcept
{
    return isValid() && range.isValid() &&
           (range.isEmpty() || (m_start <= range.m_start && range.m_end <= m_end));
}

bool AsterDateTimeRange::intersects(const AsterDateTimeRange& range) const noexcept
{
    return isValid() && range.isValid() && !isEmpty() && !range.isEmpty() &&
           m_start < range.m_end && range.m_start < m_end;
}

bool AsterDateTimeRange::isAdjacentTo(const AsterDateTimeRange& range) const noexcept
{
    return isValid() && range.isValid() && !isEmpty() && !range.isEmpty() &&
           (m_end == range.m_start || range.m_end == m_start);
}

std::int64_t AsterDateTimeRange::durationSecs() const
{
    return durationMSecs() / 1000;
}

std::int64_t AsterDateTimeRange::durationMSecs() const
{
    return isValid() ? m_start.msecsTo(m_end) : 0;
}

std::chrono::milliseconds AsterDateTimeRange::duration() const
{
    return std::chrono::milliseconds(durationMSecs());
}

void AsterDateTimeRange::clear() noexcept
{
    *this = AsterDateTimeRange();
}

std::string AsterDateTimeRange::toString() const
{
    if (!isValid())
    {
        return std::string();
    }
    return "[" + m_start.toString("yyyy-MM-dd HH:mm:ss.zzz ttt") + ", " +
           m_end.toString("yyyy-MM-dd HH:mm:ss.zzz ttt") + ")";
}
