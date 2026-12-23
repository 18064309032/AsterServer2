#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <utility>

#include "asterdatetime.h"
#include "astertimezoneoffset.h"

#include "astertimezone.h"

AsterTimeZone::AsterTimeZone() noexcept
    : m_timeSpec(Aster::TimeSpec::TimeZone)
    , m_offsetSeconds(m_invalidOffset)
    , m_timeZone(nullptr)
{
}

AsterTimeZone::AsterTimeZone(Initialization spec) noexcept
    : AsterTimeZone()
{
    if (spec == LocalTime || spec == UTC)
    {
        m_timeSpec = spec == UTC ? Aster::TimeSpec::UTC : Aster::TimeSpec::LocalTime;
        m_offsetSeconds = 0;
    }
}

AsterTimeZone::AsterTimeZone(std::string_view ianaId)
    : AsterTimeZone()
{
    if (ianaId.empty())
    {
        return;
    }
    if (ianaId == "UTC")
    {
        m_offsetSeconds = 0;
        return;
    }
    if (ianaId.starts_with("UTC+") || ianaId.starts_with("UTC-"))
    {
        m_offsetSeconds = parseOffset(ianaId);
        return;
    }
    try
    {
        m_timeZone = std::chrono::locate_zone(ianaId);
    }
    catch (const std::runtime_error&)
    {
        return;
    }
}

AsterTimeZone::AsterTimeZone(int offsetSeconds) noexcept
    : AsterTimeZone()
{
    if (offsetSeconds >= MinUtcOffsetSecs && offsetSeconds <= MaxUtcOffsetSecs)
    {
        m_offsetSeconds = offsetSeconds;
    }
}

bool AsterTimeZone::isValid() const noexcept
{
    return m_timeZone != nullptr || m_offsetSeconds != m_invalidOffset;
}

bool AsterTimeZone::isUtcOrFixedOffset() const noexcept
{
    return isUtcOrFixedOffset(m_timeSpec);
}

Aster::TimeSpec AsterTimeZone::timeSpec() const noexcept
{
    return m_timeSpec;
}

int AsterTimeZone::fixedSecondsAheadOfUtc() const noexcept
{
    return m_timeSpec == Aster::TimeSpec::OffsetFromUTC ? m_offsetSeconds : 0;
}

std::string AsterTimeZone::id() const
{
    if (!isValid())
    {
        return std::string();
    }
    if (m_timeSpec == Aster::TimeSpec::LocalTime)
    {
        return systemTimeZoneId();
    }
    if (m_timeZone != nullptr)
    {
        return std::string(m_timeZone->name());
    }
    if (m_offsetSeconds == 0)
    {
        return std::string("UTC");
    }
    const int magnitude = std::abs(m_offsetSeconds);
    std::string result(m_offsetSeconds < 0 ? "UTC-" : "UTC+");
    result += std::to_string(100 + magnitude / 3600).substr(1);
    if (magnitude % 3600 != 0)
    {
        result += ":" + std::to_string(100 + magnitude / 60 % 60).substr(1);
    }
    if (magnitude % 60 != 0)
    {
        result += ":" + std::to_string(100 + magnitude % 60).substr(1);
    }
    return result;
}

AsterTimeZone AsterTimeZone::asBackendZone() const
{
    if (m_timeSpec == Aster::TimeSpec::LocalTime)
    {
        return systemTimeZone();
    }
    return isUtcOrFixedOffset() ? AsterTimeZone(m_offsetSeconds) : *this;
}

std::string AsterTimeZone::abbreviation(const AsterDateTime& atDateTime) const
{
    return offsetData(atDateTime).abbreviation();
}

std::string AsterTimeZone::displayName(const AsterDateTime& atDateTime, NameType nameType) const
{
    const AsterTimeZone zone = asBackendZone();
    const AsterTimeZoneOffset data = zone.offsetData(atDateTime);
    if (!data.isValid())
    {
        return std::string();
    }
    if (nameType == LongName)
    {
        return zone.id();
    }
    if (nameType == OffsetName)
    {
        return AsterTimeZone(data.offsetFromUtc()).id();
    }
    return data.abbreviation().empty() ? zone.id() : data.abbreviation();
}

int AsterTimeZone::offsetFromUtc(const AsterDateTime& atDateTime) const
{
    return offsetData(atDateTime).offsetFromUtc();
}

int AsterTimeZone::standardTimeOffset(const AsterDateTime& atDateTime) const
{
    return offsetData(atDateTime).standardTimeOffset();
}

int AsterTimeZone::daylightTimeOffset(const AsterDateTime& atDateTime) const
{
    return offsetData(atDateTime).daylightTimeOffset();
}

bool AsterTimeZone::hasDaylightTime() const
{
    const AsterTimeZone zone = asBackendZone();
    if (!zone.m_timeZone)
    {
        return false;
    }
    try
    {
        std::chrono::sys_seconds cursor(std::chrono::sys_days{std::chrono::year{1} / 1 / 1});
        const std::chrono::sys_seconds limit(std::chrono::sys_days{std::chrono::year{10000} / 1 / 1});
        while (cursor < limit)
        {
            const std::chrono::sys_info info = zone.m_timeZone->get_info(cursor);
            if (info.save != std::chrono::minutes::zero())
            {
                return true;
            }
            if (info.end <= cursor)
            {
                break;
            }
            cursor = info.end;
        }
    }
    catch (const std::runtime_error&)
    {
        return false;
    }
    return false;
}

bool AsterTimeZone::isDaylightTime(const AsterDateTime& atDateTime) const
{
    return offsetData(atDateTime).isDaylightTime();
}

bool AsterTimeZone::hasTransitions() const
{
    const AsterTimeZone zone = asBackendZone();
    if (!zone.m_timeZone)
    {
        return false;
    }
    try
    {
        const std::chrono::sys_seconds first(std::chrono::sys_days{std::chrono::year{1} / 1 / 1});
        const std::chrono::sys_seconds limit(std::chrono::sys_days{std::chrono::year{10000} / 1 / 1});
        const std::chrono::sys_info info = zone.m_timeZone->get_info(std::chrono::sys_seconds{});
        return info.begin >= first || info.end < limit;
    }
    catch (const std::runtime_error&)
    {
        return false;
    }
}

AsterTimeZoneOffset AsterTimeZone::offsetData(const AsterDateTime& forDateTime) const
{
    if (!forDateTime.isValid())
    {
        return AsterTimeZoneOffset();
    }
    const AsterTimeZone zone = asBackendZone();
    if (!zone.isValid())
    {
        return AsterTimeZoneOffset();
    }
    try
    {
        std::chrono::sys_info info{};
        if (zone.m_timeZone)
        {
            info = zone.m_timeZone->get_info(forDateTime.toStdSysMilliseconds());
        }
        else
        {
            info.begin = (std::chrono::sys_seconds::min)();
            info.end = (std::chrono::sys_seconds::max)();
            info.offset = std::chrono::seconds{zone.m_offsetSeconds};
            info.abbrev = zone.id();
        }
        return AsterTimeZoneOffset(forDateTime, info);
    }
    catch (const std::runtime_error&)
    {
        return AsterTimeZoneOffset();
    }
}

AsterTimeZoneOffset AsterTimeZone::nextTransition(const AsterDateTime& afterDateTime) const
{
    const AsterTimeZone zone = asBackendZone();
    if (!zone.m_timeZone || !afterDateTime.isValid())
    {
        return AsterTimeZoneOffset();
    }
    try
    {
        const std::chrono::sys_info info = zone.m_timeZone->get_info(afterDateTime.toStdSysMilliseconds());
        const AsterDateTime utc = AsterDateTime::fromSecsSinceEpoch(
            info.end.time_since_epoch().count(), AsterTimeZone(AsterTimeZone::UTC));
        if (!utc.isValid() || utc <= afterDateTime)
        {
            return AsterTimeZoneOffset();
        }
        return AsterTimeZoneOffset(utc, zone.m_timeZone->get_info(info.end));
    }
    catch (const std::runtime_error&)
    {
        return AsterTimeZoneOffset();
    }
}

AsterTimeZoneOffset AsterTimeZone::previousTransition(const AsterDateTime& beforeDateTime) const
{
    const AsterTimeZone zone = asBackendZone();
    if (!zone.m_timeZone || !beforeDateTime.isValid())
    {
        return AsterTimeZoneOffset();
    }
    try
    {
        const std::chrono::sys_info info = zone.m_timeZone->get_info(beforeDateTime.toStdSysMilliseconds() - std::chrono::milliseconds{1});
        const AsterDateTime utc = AsterDateTime::fromSecsSinceEpoch(
            info.begin.time_since_epoch().count(), AsterTimeZone(AsterTimeZone::UTC));
        if (!utc.isValid() || utc >= beforeDateTime)
        {
            return AsterTimeZoneOffset();
        }
        return AsterTimeZoneOffset(utc, info);
    }
    catch (const std::runtime_error&)
    {
        return AsterTimeZoneOffset();
    }
}

std::vector<AsterTimeZoneOffset> AsterTimeZone::transitions(const AsterDateTime& fromDateTime, const AsterDateTime& toDateTime) const
{
    const AsterTimeZone zone = asBackendZone();
    if (!zone.m_timeZone || !fromDateTime.isValid() || !toDateTime.isValid() || fromDateTime > toDateTime)
    {
        return std::vector<AsterTimeZoneOffset>();
    }
    std::vector<AsterTimeZoneOffset> records;
    try
    {
        const std::chrono::sys_info prior = zone.m_timeZone->get_info(fromDateTime.toStdSysMilliseconds() - std::chrono::milliseconds{1});
        std::chrono::sys_seconds cursor = prior.end;
        const std::chrono::sys_seconds last = std::chrono::floor<std::chrono::seconds>(toDateTime.toStdSysMilliseconds());
        while (cursor <= last)
        {
            const std::chrono::sys_info info = zone.m_timeZone->get_info(cursor);
            if (info.end <= cursor)
            {
                return std::vector<AsterTimeZoneOffset>();
            }
            const AsterDateTime utc = AsterDateTime::fromSecsSinceEpoch(
                cursor.time_since_epoch().count(), AsterTimeZone(AsterTimeZone::UTC));
            if (utc.isValid())
            {
                records.emplace_back(utc, info);
            }
            cursor = info.end;
        }
    }
    catch (const std::runtime_error&)
    {
        return std::vector<AsterTimeZoneOffset>();
    }
    return records;
}

void AsterTimeZone::swap(AsterTimeZone& other) noexcept
{
    std::swap(m_timeSpec, other.m_timeSpec);
    std::swap(m_offsetSeconds, other.m_offsetSeconds);
    std::swap(m_timeZone, other.m_timeZone);
}

bool AsterTimeZone::operator==(const AsterTimeZone& other) const noexcept
{
    if (m_timeSpec != other.m_timeSpec || m_offsetSeconds != other.m_offsetSeconds)
    {
        return false;
    }
    return m_timeZone == other.m_timeZone ||
           (m_timeZone != nullptr && other.m_timeZone != nullptr && m_timeZone->name() == other.m_timeZone->name());
}

AsterTimeZone AsterTimeZone::utc() noexcept
{
    return AsterTimeZone(0);
}

AsterTimeZone AsterTimeZone::systemTimeZone()
{
    try
    {
        return fromStdTimeZonePtr(std::chrono::current_zone());
    }
    catch (const std::runtime_error&)
    {
        return AsterTimeZone();
    }
}

std::string AsterTimeZone::systemTimeZoneId()
{
    return systemTimeZone().id();
}

AsterTimeZone AsterTimeZone::fromSecondsAheadOfUtc(int offset) noexcept
{
    AsterTimeZone zone(offset);
    if (zone.isValid())
    {
        zone.m_timeSpec = offset == 0 ? Aster::TimeSpec::UTC : Aster::TimeSpec::OffsetFromUTC;
    }
    return zone;
}

AsterTimeZone AsterTimeZone::fromDurationAheadOfUtc(std::chrono::seconds offset) noexcept
{
    if (offset.count() < MinUtcOffsetSecs || offset.count() > MaxUtcOffsetSecs)
    {
        return AsterTimeZone();
    }
    return fromSecondsAheadOfUtc(static_cast<int>(offset.count()));
}

AsterTimeZone AsterTimeZone::fromStdTimeZonePtr(const std::chrono::time_zone* timeZone)
{
    return timeZone ? AsterTimeZone(timeZone->name()) : AsterTimeZone{};
}

bool AsterTimeZone::isUtcOrFixedOffset(Aster::TimeSpec spec) noexcept
{
    return spec == Aster::TimeSpec::UTC || spec == Aster::TimeSpec::OffsetFromUTC;
}

bool AsterTimeZone::isTimeZoneIdAvailable(std::string_view ianaId)
{
    return AsterTimeZone(ianaId).isValid();
}

std::vector<std::string> AsterTimeZone::availableTimeZoneIds()
{
    std::vector<std::string> ids;
    try
    {
        const std::chrono::tzdb& database = std::chrono::get_tzdb();
        ids.reserve(database.zones.size() + database.links.size() + 1);
        ids.emplace_back("UTC");
        for (const std::chrono::time_zone& zone : database.zones)
        {
            ids.emplace_back(zone.name());
        }
        for (const std::chrono::time_zone_link& link : database.links)
        {
            ids.emplace_back(link.name());
        }
    }
    catch (const std::runtime_error&)
    {
        return std::vector<std::string>();
    }
    std::sort(ids.begin(), ids.end());
    ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
    return ids;
}

int AsterTimeZone::parseOffset(std::string_view ianaId) noexcept
{
    const int sign = ianaId[3] == '-' ? -1 : 1;
    ianaId.remove_prefix(4);
    int total = 0;
    for (int unit = 3600; unit > 0; unit /= 60)
    {
        const std::size_t colon = ianaId.find(':');
        const std::string_view field = ianaId.substr(0, colon);
        if (field.empty() || field.size() > 2 || (unit != 3600 && field.size() != 2))
        {
            return m_invalidOffset;
        }
        int value = 0;
        for (const char digit : field)
        {
            if (digit < '0' || digit > '9')
            {
                return m_invalidOffset;
            }
            value = value * 10 + (digit - '0');
        }
        if (unit != 3600 && value >= 60)
        {
            return m_invalidOffset;
        }
        total += value * unit;
        if (colon == std::string_view::npos)
        {
            const int offset = sign * total;
            return offset >= MinUtcOffsetSecs && offset <= MaxUtcOffsetSecs ? offset : m_invalidOffset;
        }
        ianaId.remove_prefix(colon + 1);
    }
    return m_invalidOffset;
}
