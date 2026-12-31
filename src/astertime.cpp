#include <format>
#include <stdexcept>

#include "astertime.h"

AsterTime::AsterTime()
    : m_time(-1)
{
}

AsterTime::AsterTime(int hour, int minute, int second, int microsecond)
    : m_time(0)
{
    if (!isValid(hour, minute, second, microsecond))
    {
        throw std::invalid_argument("日内时刻无效");
    }
    m_time = std::chrono::hours(hour) + std::chrono::minutes(minute) +
             std::chrono::seconds(second) + std::chrono::microseconds(microsecond);
}

bool AsterTime::isValid() const noexcept
{
    return m_time >= std::chrono::microseconds::zero() && m_time < std::chrono::days(1);
}

int AsterTime::hour() const
{
    if (!isValid())
    {
        throw std::invalid_argument("未设置时刻，无法读取小时");
    }
    return static_cast<int>(std::chrono::hh_mm_ss<std::chrono::microseconds>(m_time).hours().count());
}

int AsterTime::minute() const
{
    if (!isValid())
    {
        throw std::invalid_argument("未设置时刻，无法读取分钟");
    }
    return static_cast<int>(std::chrono::hh_mm_ss<std::chrono::microseconds>(m_time).minutes().count());
}

int AsterTime::second() const
{
    if (!isValid())
    {
        throw std::invalid_argument("未设置时刻，无法读取秒");
    }
    return static_cast<int>(std::chrono::hh_mm_ss<std::chrono::microseconds>(m_time).seconds().count());
}

int AsterTime::millisecond() const
{
    return static_cast<int>(microsecond() / 1000);
}

int AsterTime::microsecond() const
{
    if (!isValid())
    {
        throw std::invalid_argument("未设置时刻，无法读取微秒");
    }
    return static_cast<int>(std::chrono::hh_mm_ss<std::chrono::microseconds>(m_time).subseconds().count());
}

AsterTime AsterTime::addDuration(std::chrono::microseconds offset) const
{
    if (!isValid())
    {
        throw std::invalid_argument("未设置时刻，无法计算时间偏移");
    }
    if (offset < -m_time || offset >= std::chrono::days(1) - m_time)
    {
        throw std::out_of_range("日内时刻偏移跨日");
    }
    return fromMicroseconds((m_time + offset).count());
}

std::chrono::microseconds AsterTime::durationTo(const AsterTime& other) const
{
    if (!isValid() || !other.isValid())
    {
        throw std::invalid_argument("时刻差计算要求两个时刻均已设置");
    }
    return other.m_time - m_time;
}

std::string AsterTime::toString() const
{
    if (!isValid())
    {
        return std::string();
    }
    const std::chrono::hh_mm_ss<std::chrono::microseconds> time(m_time);
    return std::format("{:02}:{:02}:{:02}.{:06}", time.hours().count(), time.minutes().count(), time.seconds().count(), time.subseconds().count());
}

std::int64_t AsterTime::millisecondsSinceStartOfDay() const
{
    if (!isValid())
    {
        throw std::invalid_argument("未设置时刻，无法读取日内毫秒数");
    }
    return std::chrono::duration_cast<std::chrono::milliseconds>(m_time).count();
}

std::int64_t AsterTime::microsecondsSinceStartOfDay() const
{
    if (!isValid())
    {
        throw std::invalid_argument("未设置时刻，无法读取日内微秒数");
    }
    return m_time.count();
}

bool AsterTime::isValid(int hour, int minute, int second, int microsecond)
{
    return hour >= 0 && hour < 24 && minute >= 0 && minute < 60 && second >= 0 && second < 60 &&
           microsecond >= 0 && microsecond < 1000000;
}

AsterTime AsterTime::fromMicroseconds(std::int64_t value)
{
    if (value < 0 || value >= 86400000000LL)
    {
        throw std::out_of_range("日内微秒数越界");
    }
    AsterTime result(0, 0);
    result.m_time = std::chrono::microseconds(value);
    return result;
}

AsterTime AsterTime::fromMilliseconds(std::int64_t value)
{
    if (value < 0 || value >= 86400000)
    {
        throw std::out_of_range("日内毫秒数越界");
    }
    return fromMicroseconds(value * 1000);
}

AsterTime AsterTime::currentTime(const std::chrono::time_zone& zone)
{
    const std::chrono::local_time<std::chrono::microseconds> now =
        std::chrono::floor<std::chrono::microseconds>(zone.to_local(std::chrono::system_clock::now()));
    return fromMicroseconds((now - std::chrono::floor<std::chrono::days>(now)).count());
}

AsterTime AsterTime::fromString(std::string_view text)
{
    if (text.size() < 8 || text.size() > 15 || text[2] != ':' || text[5] != ':' ||
        (text.size() != 8 && (text.size() == 9 || text[8] != '.')))
    {
        throw std::invalid_argument("日期或时间格式无效");
    }
    int parts[4] = {0, 0, 0, 0};
    for (std::size_t i = 0; i < text.size(); ++i)
    {
        if (i == 2 || i == 5 || i == 8)
        {
            continue;
        }
        if (text[i] < '0' || text[i] > '9')
        {
            throw std::invalid_argument("日期或时间格式无效");
        }
        int& part = parts[i < 8 ? i / 3 : 3];
        part = part * 10 + (text[i] - '0');
    }
    for (std::size_t i = text.size(); i < 15; ++i)
    {
        parts[3] *= 10;
    }
    return AsterTime(parts[0], parts[1], parts[2], parts[3]);
}
