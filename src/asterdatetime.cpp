#include <cstdlib>
#include <stdexcept>
#include <utility>

#include "asterdatetime.h"

AsterDateTime::AsterDateTime() noexcept
    : m_zone(AsterTimeZone::LocalTime)
    , m_msecs(m_invalid)
    , m_pendingDate()
    , m_pendingTime()
{
}

AsterDateTime::AsterDateTime(const AsterDate& date, const AsterTime& time, TransitionResolution resolve)
    : AsterDateTime(date, time, AsterTimeZone(AsterTimeZone::LocalTime), resolve)
{
}

AsterDateTime::AsterDateTime(const AsterDate& date, const AsterTime& time, const AsterTimeZone& zone, TransitionResolution resolve)
    : m_zone(zone)
    , m_msecs(m_invalid)
    , m_pendingDate()
    , m_pendingTime()
{
    if (!date.isValid() || !time.isValid())
    {
        m_pendingDate = date;
        m_pendingTime = time;
        return;
    }
    if (!zone.isValid())
    {
        return;
    }
    const std::int64_t wall = AsterDate(1970, 1, 1).daysTo(date) * m_day + time.msecsSinceStartOfDay();
    try
    {
        const std::chrono::local_time<std::chrono::milliseconds> local{std::chrono::milliseconds{wall}};
        const std::chrono::local_info info = localInfo(local, zone);
        const bool gap = info.result == std::chrono::local_info::nonexistent;
        bool second = false;
        if (info.result != std::chrono::local_info::unique)
        {
            switch (resolve)
            {
            case TransitionResolution::Reject:
                return;
            case TransitionResolution::RelativeToBefore:
                break;
            case TransitionResolution::RelativeToAfter:
                second = true;
                break;
            case TransitionResolution::PreferBefore:
                second = gap;
                break;
            case TransitionResolution::PreferAfter:
                second = !gap;
                break;
            case TransitionResolution::PreferStandard:
            case TransitionResolution::PreferDaylightSaving:
            {
                const bool preferDst = resolve == TransitionResolution::PreferDaylightSaving;
                const bool firstDst = info.first.save != std::chrono::minutes::zero();
                second = (preferDst != firstDst) != gap;
                break;
            }
            }
        }
        const std::chrono::seconds offset = second ? info.second.offset : info.first.offset;
        setMSecsSinceEpoch(wall - offset.count() * 1000);
    }
    catch (const std::runtime_error&)
    {
        m_msecs = m_invalid;
    }
}

bool AsterDateTime::isNull() const noexcept
{
    return m_msecs == m_invalid && m_pendingDate.isNull() && m_pendingTime.isNull();
}

bool AsterDateTime::isValid() const noexcept
{
    return m_msecs != m_invalid;
}

AsterDate AsterDateTime::date() const
{
    const std::int64_t wall = wallMSecs();
    if (wall == m_invalid)
    {
        return m_pendingDate;
    }
    return AsterDate(1970, 1, 1).addDays(wall / m_day - (wall % m_day < 0 ? 1 : 0));
}

AsterTime AsterDateTime::time() const
{
    const std::int64_t wall = wallMSecs();
    if (wall == m_invalid)
    {
        return m_pendingTime;
    }
    return AsterTime::fromMSecsSinceStartOfDay(static_cast<int>((wall % m_day + m_day) % m_day));
}

void AsterDateTime::setDate(const AsterDate& date, TransitionResolution resolve)
{
    *this = AsterDateTime(date, time(), m_zone, resolve);
}

void AsterDateTime::setTime(const AsterTime& time, TransitionResolution resolve)
{
    *this = AsterDateTime(date(), time, m_zone, resolve);
}

void AsterDateTime::setTimeZone(const AsterTimeZone& zone, TransitionResolution resolve)
{
    *this = AsterDateTime(date(), time(), zone, resolve);
}

AsterDateTime AsterDateTime::addDays(std::int64_t days) const
{
    if (days == 0 || !isValid())
    {
        return *this;
    }
    const AsterDate target = date().addDays(days);
    if (!target.isValid())
    {
        return AsterDateTime();
    }
    return AsterDateTime(target, time(), m_zone, days > 0 ? TransitionResolution::RelativeToBefore : TransitionResolution::RelativeToAfter);
}

AsterDateTime AsterDateTime::addMonths(int months) const
{
    if (months == 0 || !isValid())
    {
        return *this;
    }
    const AsterDate target = date().addMonths(months);
    if (!target.isValid())
    {
        return AsterDateTime();
    }
    return AsterDateTime(target, time(), m_zone, months > 0 ? TransitionResolution::RelativeToBefore : TransitionResolution::RelativeToAfter);
}

AsterDateTime AsterDateTime::addYears(int years) const
{
    if (years == 0 || !isValid())
    {
        return *this;
    }
    const AsterDate target = date().addYears(years);
    if (!target.isValid())
    {
        return AsterDateTime();
    }
    return AsterDateTime(target, time(), m_zone, years > 0 ? TransitionResolution::RelativeToBefore : TransitionResolution::RelativeToAfter);
}

AsterDateTime AsterDateTime::addSecs(std::int64_t secs) const
{
    if (secs < -m_span / 1000 || secs > m_span / 1000)
    {
        return AsterDateTime();
    }
    return addMSecs(secs * 1000);
}

AsterDateTime AsterDateTime::addMSecs(std::int64_t msecs) const
{
    if (!isValid() || msecs < -m_span || msecs > m_span)
    {
        return AsterDateTime();
    }
    return fromMSecsSinceEpoch(m_msecs + msecs, m_zone);
}

AsterDateTime AsterDateTime::addDuration(std::chrono::milliseconds duration) const
{
    return addMSecs(duration.count());
}

std::int64_t AsterDateTime::daysTo(const AsterDateTime& other) const
{
    return date().daysTo(other.date());
}

std::int64_t AsterDateTime::secsTo(const AsterDateTime& other) const
{
    return msecsTo(other) / 1000;
}

std::int64_t AsterDateTime::msecsTo(const AsterDateTime& other) const
{
    return isValid() && other.isValid() ? other.m_msecs - m_msecs : 0;
}

std::int64_t AsterDateTime::toSecsSinceEpoch() const noexcept
{
    return isValid() ? m_msecs / 1000 : m_invalid;
}

std::int64_t AsterDateTime::toMSecsSinceEpoch() const noexcept
{
    return m_msecs;
}

void AsterDateTime::setSecsSinceEpoch(std::int64_t secs)
{
    setMSecsSinceEpoch(secs < m_min / 1000 || secs > m_max / 1000 ? m_invalid : secs * 1000);
}

void AsterDateTime::setMSecsSinceEpoch(std::int64_t msecs)
{
    m_pendingDate = AsterDate();
    m_pendingTime = AsterTime();
    m_msecs = m_zone.isValid() && msecs >= m_min && msecs <= m_max ? msecs : m_invalid;
    if (wallMSecs() == m_invalid)
    {
        m_msecs = m_invalid;
    }
}

AsterDateTime AsterDateTime::toUTC() const
{
    return fromMSecsSinceEpoch(m_msecs, AsterTimeZone(AsterTimeZone::UTC));
}

AsterDateTime AsterDateTime::toLocalTime() const
{
    return fromMSecsSinceEpoch(m_msecs, AsterTimeZone(AsterTimeZone::LocalTime));
}

AsterDateTime AsterDateTime::toOffsetFromUtc(int offsetSeconds) const
{
    return fromMSecsSinceEpoch(m_msecs, AsterTimeZone::fromSecondsAheadOfUtc(offsetSeconds));
}

AsterDateTime AsterDateTime::toTimeZone(const AsterTimeZone& zone) const
{
    return fromMSecsSinceEpoch(m_msecs, zone);
}

Aster::TimeSpec AsterDateTime::timeSpec() const noexcept
{
    return m_zone.timeSpec();
}

AsterTimeZone AsterDateTime::timeRepresentation() const noexcept
{
    return m_zone;
}

AsterTimeZone AsterDateTime::timeZone() const
{
    return m_zone.asBackendZone();
}

int AsterDateTime::offsetFromUtc() const
{
    const std::optional<std::chrono::sys_info> info = systemInfo();
    return info ? static_cast<int>(info->offset.count()) : 0;
}

bool AsterDateTime::isDaylightTime() const
{
    const std::optional<std::chrono::sys_info> info = systemInfo();
    return info ? info->save != std::chrono::minutes::zero() : false;
}

std::string AsterDateTime::timeZoneAbbreviation() const
{
    const std::optional<std::chrono::sys_info> info = systemInfo();
    return info ? info->abbrev : std::string{};
}

std::chrono::sys_seconds AsterDateTime::toStdSysSeconds() const noexcept
{
    return std::chrono::sys_seconds{std::chrono::seconds{toSecsSinceEpoch()}};
}

std::chrono::sys_time<std::chrono::milliseconds> AsterDateTime::toStdSysMilliseconds() const noexcept
{
    return std::chrono::sys_time<std::chrono::milliseconds>{std::chrono::milliseconds{m_msecs}};
}

std::string AsterDateTime::toString() const
{
    return toString("yyyy-MM-dd HH:mm:ss");
}

std::string AsterDateTime::toString(std::string_view format) const
{
    const AsterDate calendar = date();
    const AsterTime clock = time();
    if (!calendar.isValid() || !clock.isValid())
    {
        return std::string();
    }
    bool twelveHour = false;
    std::string_view remaining = format;
    while (!remaining.empty())
    {
        const std::string_view field = takeToken(remaining);
        if (field.empty())
        {
            return std::string();
        }
        twelveHour = twelveHour || field == "AP" || field == "ap";
    }
    std::string result;
    while (!format.empty())
    {
        const std::string_view token = takeToken(format);
        if (token.empty())
        {
            return std::string();
        }
        const char field = token.front();
        if (field == '\'')
        {
            result.append(token.size() == 2 ? std::string_view("'") : token.substr(1, token.size() - 2));
        }
        else if (field == 'y' || field == 'M' || field == 'd')
        {
            const int value = field == 'y' ? calendar.year() : field == 'M' ? calendar.month() : calendar.day();
            std::string digits = std::to_string(field == 'y' && token.size() == 2 ? value % 100 : value);
            if (digits.size() < token.size())
            {
                result.append(token.size() - digits.size(), '0');
            }
            result += digits;
        }
        else if (token == "AP" || token == "ap")
        {
            result += clock.toString(token);
        }
        else if (field == 't')
        {
            if (token.size() == 1)
            {
                result += timeZoneAbbreviation();
            }
            else if (token.size() == 4)
            {
                result += m_zone.id();
            }
            else
            {
                const int offset = offsetFromUtc();
                const int magnitude = std::abs(offset);
                result += offset < 0 ? '-' : '+';
                result += std::to_string(100 + magnitude / 3600).substr(1);
                if (token.size() == 3)
                {
                    result += ':';
                }
                result += std::to_string(100 + magnitude / 60 % 60).substr(1);
            }
        }
        else if (field == 'H' || field == 'h' || field == 'm' || field == 's' || field == 'z')
        {
            if (field == 'h' && twelveHour)
            {
                const std::string value = clock.toString(token.size() == 2 ? "hhAP" : "hAP");
                result.append(value, 0, value.size() - 2);
            }
            else
            {
                result += clock.toString(token);
            }
        }
        else
        {
            result.append(token);
        }
    }
    return result;
}

void AsterDateTime::swap(AsterDateTime& other) noexcept
{
    m_zone.swap(other.m_zone);
    std::swap(m_msecs, other.m_msecs);
    std::swap(m_pendingDate, other.m_pendingDate);
    std::swap(m_pendingTime, other.m_pendingTime);
}

bool AsterDateTime::operator==(const AsterDateTime& other) const noexcept
{
    return m_msecs == other.m_msecs;
}

std::strong_ordering AsterDateTime::operator<=>(const AsterDateTime& other) const noexcept
{
    return m_msecs <=> other.m_msecs;
}

AsterDateTime AsterDateTime::currentDateTime()
{
    return fromMSecsSinceEpoch(currentMSecsSinceEpoch(), AsterTimeZone(AsterTimeZone::LocalTime));
}

AsterDateTime AsterDateTime::currentDateTime(const AsterTimeZone& zone)
{
    return fromMSecsSinceEpoch(currentMSecsSinceEpoch(), zone);
}

AsterDateTime AsterDateTime::currentDateTimeUtc()
{
    return fromMSecsSinceEpoch(currentMSecsSinceEpoch(), AsterTimeZone(AsterTimeZone::UTC));
}

std::int64_t AsterDateTime::currentSecsSinceEpoch() noexcept
{
    return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

AsterDateTime AsterDateTime::fromSecsSinceEpoch(std::int64_t secs, const AsterTimeZone& zone)
{
    AsterDateTime result;
    result.m_zone = zone;
    result.setSecsSinceEpoch(secs);
    return result;
}

std::int64_t AsterDateTime::currentMSecsSinceEpoch() noexcept
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

AsterDateTime AsterDateTime::fromMSecsSinceEpoch(std::int64_t msecs, const AsterTimeZone& zone)
{
    AsterDateTime result;
    result.m_zone = zone;
    result.setMSecsSinceEpoch(msecs);
    return result;
}

AsterDateTime AsterDateTime::fromString(std::string_view text)
{
    if (text.size() == 10)
    {
        return fromString(text, "yyyy-MM-dd");
    }
    if (text.size() < 19 || (text[10] != 'T' && text[10] != ' '))
    {
        return AsterDateTime();
    }
    std::string format(text[10] == 'T' ? "yyyy-MM-ddTHH:mm:ss" : "yyyy-MM-dd HH:mm:ss");
    if (text.size() > 19 && text[19] == '.')
    {
        format += ".z";
    }
    if (text.find_first_of("Z+-", 19) != std::string_view::npos)
    {
        format += 't';
    }
    return fromString(text, format);
}

AsterDateTime AsterDateTime::fromString(std::string_view text, std::string_view format)
{
    int period = -1;
    bool twelveHour = false;
    int year = -1;
    int month = -1;
    int day = -1;
    int hour = -1;
    int minute = -1;
    int second = -1;
    int millisecond = -1;
    AsterTimeZone zone(AsterTimeZone::LocalTime);
    while (!format.empty())
    {
        const std::string_view token = takeToken(format);
        if (token.empty())
        {
            return AsterDateTime();
        }
        const char field = token.front();
        if (token == "AP" || token == "ap")
        {
            const std::string_view marker = text.substr(0, 2);
            if (period >= 0 || (marker != "AM" && marker != "PM" && marker != "am" && marker != "pm"))
            {
                return AsterDateTime();
            }
            period = marker == "AM" || marker == "am" ? 0 : 1;
            text.remove_prefix(2);
            continue;
        }
        if (field == 't')
        {
            if (!format.empty() || text.empty())
            {
                return AsterDateTime();
            }
            if (text == "Z" || text == "UTC")
            {
                zone = AsterTimeZone(AsterTimeZone::UTC);
            }
            else if (text.front() == '+' || text.front() == '-')
            {
                zone = AsterTimeZone::fromSecondsAheadOfUtc(parseOffset(text));
            }
            else
            {
                zone = AsterTimeZone(text);
            }
            text = std::string_view();
            continue;
        }
        int* component = nullptr;
        switch (field)
        {
        case 'y':
            component = &year;
            break;
        case 'M':
            component = &month;
            break;
        case 'd':
            component = &day;
            break;
        case 'h':
        case 'H':
            twelveHour = field == 'h';
            component = &hour;
            break;
        case 'm':
            component = &minute;
            break;
        case 's':
            component = &second;
            break;
        case 'z':
            component = &millisecond;
            break;
        default:
        {
            std::string_view literal = token;
            if (field == '\'')
            {
                literal = token.size() == 2 ? std::string_view("'") : token.substr(1, token.size() - 2);
            }
            if (!text.starts_with(literal))
            {
                return AsterDateTime();
            }
            text.remove_prefix(literal.size());
            continue;
        }
        }
        if (*component != -1)
        {
            return AsterDateTime();
        }
        const std::size_t width = field == 'z' ? 3 : token.size() == 1 ? 2 : token.size();
        std::size_t count = 0;
        int value = 0;
        while (count < width && !text.empty() && text.front() >= '0' && text.front() <= '9')
        {
            value = value * 10 + (text.front() - '0');
            ++count;
            text.remove_prefix(1);
        }
        if (count == 0 || (token.size() > 1 && count != token.size()))
        {
            return AsterDateTime();
        }
        if (field == 'z')
        {
            value *= count == 1 ? 100 : count == 2 ? 10 : 1;
        }
        if (token == "yy")
        {
            value += 1900;
        }
        *component = value;
    }
    if (period >= 0 && twelveHour)
    {
        if (hour < 1 || hour > 12)
        {
            return AsterDateTime();
        }
        hour = hour % 12 + period * 12;
    }
    else if (period >= 0 && (hour < 0 || hour / 12 != period))
    {
        return AsterDateTime();
    }
    const AsterDate calendar(year, month, day);
    const AsterTime clock(hour < 0 ? 0 : hour, minute < 0 ? 0 : minute,
                          second < 0 ? 0 : second, millisecond < 0 ? 0 : millisecond);
    if (!text.empty() || !calendar.isValid() || !clock.isValid() || !zone.isValid())
    {
        return AsterDateTime();
    }
    return AsterDateTime(calendar, clock, zone);
}

std::int64_t AsterDateTime::wallMSecs() const
{
    const std::optional<std::chrono::sys_info> info = systemInfo();
    if (!info)
    {
        return m_invalid;
    }
    const std::int64_t wall = m_msecs + info->offset.count() * 1000;
    return wall >= m_firstWall && wall <= m_lastWall ? wall : m_invalid;
}

std::optional<std::chrono::sys_info> AsterDateTime::systemInfo() const
{
    if (!isValid())
    {
        return std::nullopt;
    }
    try
    {
        std::chrono::sys_info fixed{};
        const std::chrono::time_zone* backend = resolveZone(m_zone, fixed);
        return std::optional<std::chrono::sys_info>(backend ? backend->get_info(toStdSysMilliseconds()) : fixed);
    }
    catch (const std::runtime_error&)
    {
        return std::nullopt;
    }
}

std::chrono::local_info AsterDateTime::localInfo(std::chrono::local_time<std::chrono::milliseconds> local, const AsterTimeZone& zone)
{
    std::chrono::local_info info{};
    const std::chrono::time_zone* backend = resolveZone(zone, info.first);
    if (backend != nullptr)
    {
        return backend->get_info(local);
    }
    info.result = std::chrono::local_info::unique;
    return info;
}

const std::chrono::time_zone* AsterDateTime::resolveZone(const AsterTimeZone& zone, std::chrono::sys_info& fixed)
{
    if (zone.timeSpec() == Aster::TimeSpec::LocalTime)
    {
        return std::chrono::current_zone();
    }
    if (zone.isUtcOrFixedOffset())
    {
        fixed.offset = std::chrono::seconds{zone.fixedSecondsAheadOfUtc()};
        fixed.abbrev = zone.id();
        return nullptr;
    }
    const std::string id = zone.id();
    if (id != "UTC" && !id.starts_with("UTC+") && !id.starts_with("UTC-"))
    {
        return std::chrono::locate_zone(id);
    }
    fixed.abbrev = id;
    if (id != "UTC")
    {
        fixed.offset = std::chrono::seconds{parseOffset(std::string_view(id).substr(3))};
    }
    return nullptr;
}

int AsterDateTime::parseOffset(std::string_view text) noexcept
{
    const int invalid = AsterTimeZone::MaxUtcOffsetSecs + 1;
    if (text.empty() || (text.front() != '+' && text.front() != '-'))
    {
        return invalid;
    }
    const int sign = text.front() == '-' ? -1 : 1;
    text.remove_prefix(1);
    const bool colon = text.size() > 2 && text[2] == ':';
    int total = 0;
    for (int unit = 3600; unit > 0; unit /= 60)
    {
        if (text.size() < 2 || text[0] < '0' || text[0] > '9' || text[1] < '0' || text[1] > '9')
        {
            return invalid;
        }
        const int value = (text[0] - '0') * 10 + (text[1] - '0');
        if (unit < 3600 && value > 59)
        {
            return invalid;
        }
        total += value * unit;
        text.remove_prefix(2);
        if (text.empty())
        {
            return total <= AsterTimeZone::MaxUtcOffsetSecs ? sign * total : invalid;
        }
        if (colon)
        {
            if (text.front() != ':')
            {
                return invalid;
            }
            text.remove_prefix(1);
        }
    }
    return invalid;
}

std::string_view AsterDateTime::takeToken(std::string_view& format) noexcept
{
    const char field = format.front();
    std::size_t length = 1;
    if (field == '\'')
    {
        const std::size_t end = format.find('\'', 1);
        if (end == std::string_view::npos)
        {
            return std::string_view();
        }
        length = end + 1;
    }
    else if (format.starts_with("AP") || format.starts_with("ap"))
    {
        length = 2;
    }
    else if (std::string_view("yMdHhmszt").find(field) != std::string_view::npos)
    {
        while (length < format.size() && format[length] == field)
        {
            ++length;
        }
        const std::size_t limit = field == 'y' || field == 't' ? 4 : field == 'z' ? 3 : 2;
        if (length > limit || (field == 'y' && length != 2 && length != 4))
        {
            return std::string_view();
        }
    }
    const std::string_view token = format.substr(0, length);
    format.remove_prefix(length);
    return token;
}
