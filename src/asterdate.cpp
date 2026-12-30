#include <algorithm>
#include <format>
#include <stdexcept>

#include "asterdate.h"

AsterDate::AsterDate()
    : m_date(std::chrono::year(0), std::chrono::month(0), std::chrono::day(0))
{
}

AsterDate::AsterDate(int year, int month, int day)
    : m_date(std::chrono::year(year), std::chrono::month(static_cast<unsigned>(month)), std::chrono::day(static_cast<unsigned>(day)))
{
    if (!isValid(year, month, day))
    {
        throw std::invalid_argument("日期无效");
    }
}

bool AsterDate::isValid() const noexcept
{
    return m_date.ok();
}

int AsterDate::year() const
{
    return static_cast<int>(m_date.year());
}

int AsterDate::month() const
{
    return static_cast<int>(static_cast<unsigned>(m_date.month()));
}

int AsterDate::day() const
{
    return static_cast<int>(static_cast<unsigned>(m_date.day()));
}

int AsterDate::dayOfWeek() const
{
    if (!isValid())
    {
        throw std::invalid_argument("日期为空");
    }
    return std::chrono::weekday(std::chrono::sys_days(m_date)).iso_encoding();
}

int AsterDate::dayOfYear() const
{
    return AsterDate(year(), 1, 1).daysTo(*this) + 1;
}

int AsterDate::daysInMonth() const
{
    if (!isValid())
    {
        throw std::invalid_argument("日期为空");
    }
    return static_cast<unsigned>((m_date.year() / m_date.month() / std::chrono::last).day());
}

int AsterDate::daysInYear() const
{
    return isLeapYear() ? 366 : 365;
}

bool AsterDate::isLeapYear() const
{
    if (!isValid())
    {
        throw std::invalid_argument("日期为空");
    }
    return m_date.year().is_leap();
}

AsterDate AsterDate::addDays(int count) const
{
    if (count < daysTo(AsterDate(1, 1, 1)) || count > daysTo(AsterDate(9999, 12, 31)))
    {
        throw std::out_of_range("日期偏移越界");
    }
    const std::chrono::year_month_day result(std::chrono::sys_days(m_date) + std::chrono::days(count));
    return AsterDate(static_cast<int>(result.year()), static_cast<unsigned>(result.month()), static_cast<unsigned>(result.day()));
}

AsterDate AsterDate::addMonths(int count) const
{
    if (!isValid())
    {
        throw std::invalid_argument("日期为空");
    }
    const int index = (year() - 1) * 12 + month() - 1;
    if (count < -index || count >= 9999 * 12 - index)
    {
        throw std::out_of_range("月份偏移越界");
    }
    const std::chrono::year_month target = m_date.year() / m_date.month() + std::chrono::months(count);
    const int lastDay = static_cast<unsigned>((target / std::chrono::last).day());
    return AsterDate(static_cast<int>(target.year()), static_cast<unsigned>(target.month()), std::min(day(), lastDay));
}

AsterDate AsterDate::addYears(int count) const
{
    if (!isValid())
    {
        throw std::invalid_argument("日期为空");
    }
    if (count < 1 - year() || count > 9999 - year())
    {
        throw std::out_of_range("年份偏移越界");
    }
    return addMonths(count * 12);
}

int AsterDate::daysTo(const AsterDate& other) const
{
    if (!isValid() || !other.isValid())
    {
        throw std::invalid_argument("日期为空");
    }
    return static_cast<int>((std::chrono::sys_days(other.m_date) - std::chrono::sys_days(m_date)).count());
}

std::string AsterDate::toString(bool compact) const
{
    if (!isValid())
    {
        return std::string();
    }
    return compact ? std::format("{:04}{:02}{:02}", year(), month(), day()) : std::format("{:04}-{:02}-{:02}", year(), month(), day());
}

std::chrono::year_month_day AsterDate::toChrono() const
{
    return m_date;
}

bool AsterDate::isValid(int year, int month, int day)
{
    return year >= 1 && year <= 9999 && month >= 1 && month <= 12 && day >= 1 && day <= 31 &&
           std::chrono::year_month_day(std::chrono::year(year), std::chrono::month(static_cast<unsigned>(month)),
                                       std::chrono::day(static_cast<unsigned>(day))).ok();
}

AsterDate AsterDate::fromString(std::string_view text)
{
    const bool separated = text.size() == 10 && text[4] == '-' && text[7] == '-';
    if (!separated && text.size() != 8)
    {
        throw std::invalid_argument("日期或时间格式无效");
    }
    int value = 0;
    for (std::size_t i = 0; i < text.size(); ++i)
    {
        if (separated && (i == 4 || i == 7))
        {
            continue;
        }
        if (text[i] < '0' || text[i] > '9')
        {
            throw std::invalid_argument("日期或时间格式无效");
        }
        value = value * 10 + (text[i] - '0');
    }
    const int year = value / 10000;
    const int month = value / 100 % 100;
    const int day = value % 100;
    return AsterDate(year, month, day);
}

AsterDate AsterDate::currentDate(const std::chrono::time_zone& zone)
{
    const std::chrono::year_month_day date(std::chrono::floor<std::chrono::days>(zone.to_local(std::chrono::system_clock::now())));
    return AsterDate(static_cast<int>(date.year()), static_cast<unsigned>(date.month()), static_cast<unsigned>(date.day()));
}
