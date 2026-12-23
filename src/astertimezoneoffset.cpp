#include <cstdint>
#include <limits>
#include <utility>

#include "astertimezoneoffset.h"

AsterTimeZoneOffset::AsterTimeZoneOffset() noexcept
    : m_atUtc()
    , m_abbreviation()
    , m_standardTimeOffset(0)
    , m_daylightTimeOffset(0)
{
}

AsterTimeZoneOffset::AsterTimeZoneOffset(const AsterDateTime& atUtc, const std::chrono::sys_info& info)
    : AsterTimeZoneOffset()
{
    if (!atUtc.isValid())
    {
        return;
    }
    const std::chrono::sys_seconds instant = std::chrono::floor<std::chrono::seconds>(atUtc.toStdSysMilliseconds());
    if (instant < info.begin || instant >= info.end)
    {
        return;
    }
    const std::int64_t total = info.offset.count();
    const std::int64_t minutes = info.save.count();
    if (!std::in_range<int>(total) || minutes < (std::numeric_limits<int>::min)() / 60 ||
        minutes > (std::numeric_limits<int>::max)() / 60)
    {
        return;
    }
    const std::int64_t daylight = minutes * 60;
    if (!std::in_range<int>(total - daylight))
    {
        return;
    }
    m_atUtc = atUtc.timeSpec() == Aster::TimeSpec::UTC ? atUtc : atUtc.toUTC();
    if (!m_atUtc.isValid())
    {
        return;
    }
    m_abbreviation = info.abbrev;
    m_standardTimeOffset = static_cast<int>(total - daylight);
    m_daylightTimeOffset = static_cast<int>(daylight);
}

bool AsterTimeZoneOffset::isValid() const noexcept
{
    return m_atUtc.isValid();
}

const AsterDateTime& AsterTimeZoneOffset::atUtc() const noexcept
{
    return m_atUtc;
}

const std::string& AsterTimeZoneOffset::abbreviation() const noexcept
{
    return m_abbreviation;
}

int AsterTimeZoneOffset::offsetFromUtc() const noexcept
{
    return m_standardTimeOffset + m_daylightTimeOffset;
}

int AsterTimeZoneOffset::standardTimeOffset() const noexcept
{
    return m_standardTimeOffset;
}

int AsterTimeZoneOffset::daylightTimeOffset() const noexcept
{
    return m_daylightTimeOffset;
}

bool AsterTimeZoneOffset::isDaylightTime() const noexcept
{
    return m_daylightTimeOffset != 0;
}
