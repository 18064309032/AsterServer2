#include <stdexcept>

#include "asterdatetime.h"

AsterDateTime::AsterDateTime(std::chrono::sys_time<std::chrono::microseconds> point)
    : m_timePoint(point)
{
    if (point < std::chrono::sys_days(std::chrono::year(1) / 1 / 1) ||
        point >= std::chrono::sys_days(std::chrono::year(10000) / 1 / 1))
    {
        throw std::out_of_range("时间点越界");
    }
}

AsterDate AsterDateTime::date(const std::chrono::time_zone& zone) const
{
    const std::chrono::year_month_day value(std::chrono::floor<std::chrono::days>(zone.to_local(m_timePoint)));
    return AsterDate(static_cast<int>(value.year()), static_cast<unsigned>(value.month()), static_cast<unsigned>(value.day()));
}

AsterTime AsterDateTime::time(const std::chrono::time_zone& zone) const
{
    const std::chrono::local_time<std::chrono::microseconds> value = zone.to_local(m_timePoint);
    return AsterTime::fromMicroseconds((value - std::chrono::floor<std::chrono::days>(value)).count());
}

AsterDateTime AsterDateTime::addDuration(std::chrono::microseconds offset) const
{
    if (offset < std::chrono::sys_days(std::chrono::year(1) / 1 / 1) - m_timePoint ||
        offset >= std::chrono::sys_days(std::chrono::year(10000) / 1 / 1) - m_timePoint)
    {
        throw std::out_of_range("时间偏移越界");
    }
    return AsterDateTime(m_timePoint + offset);
}

std::chrono::microseconds AsterDateTime::durationTo(const AsterDateTime& other) const
{
    return other.m_timePoint - m_timePoint;
}

std::string AsterDateTime::toString(const std::chrono::time_zone& zone) const
{
    return date(zone).toString() + " " + time(zone).toString();
}

std::chrono::sys_time<std::chrono::microseconds> AsterDateTime::toChrono() const
{
    return m_timePoint;
}

std::int64_t AsterDateTime::secondsSinceEpoch() const
{
    return std::chrono::floor<std::chrono::seconds>(m_timePoint.time_since_epoch()).count();
}

std::int64_t AsterDateTime::millisecondsSinceEpoch() const
{
    return std::chrono::floor<std::chrono::milliseconds>(m_timePoint.time_since_epoch()).count();
}

std::int64_t AsterDateTime::microsecondsSinceEpoch() const
{
    return std::chrono::floor<std::chrono::microseconds>(m_timePoint.time_since_epoch()).count();
}

AsterDateTime AsterDateTime::currentDateTime()
{
    return AsterDateTime(std::chrono::floor<std::chrono::microseconds>(std::chrono::system_clock::now()));
}

AsterDateTime AsterDateTime::fromDateTime(const AsterDate& date, const AsterTime& time, const std::chrono::time_zone& zone)
{
    return AsterDateTime(zone.to_sys(std::chrono::local_days(date.toChrono()) +
                                    std::chrono::microseconds(time.microsecondsSinceStartOfDay())));
}

AsterDateTime AsterDateTime::fromString(std::string_view text, const std::chrono::time_zone& zone)
{
    if (text.size() < 19 || (text[10] != ' ' && text[10] != 'T'))
    {
        throw std::invalid_argument("日期或时间格式无效");
    }
    const AsterDate date = AsterDate::fromString(text.substr(0, 10));
    const AsterTime time = AsterTime::fromString(text.substr(11));
    return fromDateTime(date, time, zone);
}

AsterDateTime AsterDateTime::fromSecondsSinceEpoch(std::int64_t value)
{
    if (value < std::chrono::duration_cast<std::chrono::seconds>(std::chrono::sys_days(std::chrono::year(1) / 1 / 1).time_since_epoch()).count() ||
        value >= std::chrono::duration_cast<std::chrono::seconds>(std::chrono::sys_days(std::chrono::year(10000) / 1 / 1).time_since_epoch()).count())
    {
        throw std::out_of_range("时间戳越界");
    }
    return AsterDateTime(std::chrono::sys_time<std::chrono::microseconds>(std::chrono::seconds(value)));
}

AsterDateTime AsterDateTime::fromMillisecondsSinceEpoch(std::int64_t value)
{
    if (value < std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::sys_days(std::chrono::year(1) / 1 / 1).time_since_epoch()).count() ||
        value >= std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::sys_days(std::chrono::year(10000) / 1 / 1).time_since_epoch()).count())
    {
        throw std::out_of_range("时间戳越界");
    }
    return AsterDateTime(std::chrono::sys_time<std::chrono::microseconds>(std::chrono::milliseconds(value)));
}

AsterDateTime AsterDateTime::fromMicrosecondsSinceEpoch(std::int64_t value)
{
    return AsterDateTime(std::chrono::sys_time<std::chrono::microseconds>(std::chrono::microseconds(value)));
}
