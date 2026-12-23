#include <algorithm>
#include <ctime>

#include "asterdate.h"

AsterDate::AsterDate() noexcept
    : m_julianDay(0)
{
}

AsterDate::AsterDate(int year, int month, int day) noexcept
    : m_julianDay(0)
{
    setDate(year, month, day);
}

AsterDate::AsterDate(std::chrono::year_month_day date) noexcept
    : AsterDate(int(date.year()), unsigned(date.month()), unsigned(date.day()))
{
}

bool AsterDate::isNull() const noexcept
{
    return m_julianDay == 0;
}

bool AsterDate::isValid() const noexcept
{
    return m_julianDay != 0;
}

int AsterDate::year() const noexcept
{
    return isValid() ? int(toChrono().year()) : 0;
}

int AsterDate::month() const noexcept
{
    return isValid() ? int(unsigned(toChrono().month())) : 0;
}

int AsterDate::day() const noexcept
{
    return isValid() ? int(unsigned(toChrono().day())) : 0;
}

int AsterDate::dayOfWeek() const noexcept
{
    return isValid() ? int((m_julianDay % 7) + 1) : 0;
}

int AsterDate::dayOfYear() const noexcept
{
    return isValid() ? int(startOfYear().daysTo(*this)) + 1 : 0;
}

int AsterDate::daysInMonth() const noexcept
{
    return isValid() ? int(unsigned((toChrono().year() / toChrono().month() / std::chrono::last).day())) : 0;
}

int AsterDate::daysInYear() const noexcept
{
    return isValid() ? (isLeapYear(year()) ? 366 : 365) : 0;
}

int AsterDate::quarter() const noexcept
{
    return isValid() ? (month() - 1) / 3 + 1 : 0;
}

int AsterDate::weekNumber(int* year) const noexcept
{
    const AsterDate thursday = addDays(4 - dayOfWeek());
    if (year)
    {
        *year = thursday.year();
    }
    return isValid() ? (thursday.dayOfYear() - 1) / 7 + 1 : 0;
}

bool AsterDate::setDate(int year, int month, int day) noexcept
{
    m_julianDay = 0;
    if (!isValid(year, month, day))
    {
        return false;
    }
    const std::chrono::year_month_day value{std::chrono::year{year}, std::chrono::month{unsigned(month)}, std::chrono::day{unsigned(day)}};
    m_julianDay = std::chrono::sys_days{value}.time_since_epoch().count() + m_epochDay;
    return true;
}

void AsterDate::getDate(int* year, int* month, int* day) const noexcept
{
    if (year)
    {
        *year = this->year();
    }
    if (month)
    {
        *month = this->month();
    }
    if (day)
    {
        *day = this->day();
    }
}

AsterDate AsterDate::addDays(std::int64_t days) const noexcept
{
    if (!isValid() || days < m_firstDay - m_julianDay || days > m_lastDay - m_julianDay)
    {
        return AsterDate();
    }
    return fromJulianDay(m_julianDay + days);
}

AsterDate AsterDate::addMonths(int months) const noexcept
{
    const std::int64_t index = (year() - 1) * 12 + month() - 1 + std::int64_t(months);
    if (!isValid() || index < 0 || index >= 9999 * 12)
    {
        return AsterDate();
    }
    const AsterDate first(int(index / 12 + 1), int(index % 12 + 1), 1);
    return first.addDays((std::min)(day(), first.daysInMonth()) - 1);
}

AsterDate AsterDate::addYears(int years) const noexcept
{
    return years < -9998 || years > 9998 ? AsterDate{} : addMonths(years * 12);
}

std::int64_t AsterDate::daysTo(const AsterDate& date) const noexcept
{
    return isValid() && date.isValid() ? date.m_julianDay - m_julianDay : 0;
}

bool AsterDate::isWeekend() const noexcept
{
    return dayOfWeek() >= 6;
}

AsterDate AsterDate::startOfWeek() const noexcept
{
    return addDays(1 - dayOfWeek());
}

AsterDate AsterDate::endOfWeek() const noexcept
{
    return addDays(7 - dayOfWeek());
}

bool AsterDate::isMonthEnd() const noexcept
{
    return isValid() && *this == endOfMonth();
}

AsterDate AsterDate::startOfMonth() const noexcept
{
    return AsterDate(year(), month(), 1);
}

AsterDate AsterDate::endOfMonth() const noexcept
{
    return AsterDate(year(), month(), daysInMonth());
}

bool AsterDate::isQuarterEnd() const noexcept
{
    return isValid() && *this == endOfQuarter();
}

AsterDate AsterDate::startOfQuarter() const noexcept
{
    return AsterDate(year(), quarter() * 3 - 2, 1);
}

AsterDate AsterDate::endOfQuarter() const noexcept
{
    return AsterDate(year(), quarter() * 3, 1).endOfMonth();
}

bool AsterDate::isYearEnd() const noexcept
{
    return isValid() && *this == endOfYear();
}

AsterDate AsterDate::startOfYear() const noexcept
{
    return AsterDate(year(), 1, 1);
}

AsterDate AsterDate::endOfYear() const noexcept
{
    return AsterDate(year(), 12, 31);
}

std::int64_t AsterDate::toJulianDay() const noexcept
{
    return m_julianDay;
}

std::chrono::year_month_day AsterDate::toChrono() const noexcept
{
    if (!isValid())
    {
        return std::chrono::year_month_day{std::chrono::year{0}, std::chrono::month{0}, std::chrono::day{0}};
    }
    return std::chrono::year_month_day{std::chrono::sys_days{std::chrono::days{static_cast<int>(m_julianDay - m_epochDay)}}};
}

std::string AsterDate::toString() const
{
    return toString("yyyy-MM-dd");
}

std::string AsterDate::toString(std::string_view format) const
{
    if (!isValid() || !isValidFormat(format))
    {
        return std::string();
    }
    std::string result(format);
    for (std::size_t i = 0; i < format.size();)
    {
        const char token = format[i];
        if (token != 'y' && token != 'M' && token != 'd')
        {
            ++i;
            continue;
        }
        int value = token == 'y' ? year() : token == 'M' ? month() : day();
        const std::size_t width = token == 'y' ? 4 : 2;
        i += width;
        for (std::size_t j = 1; j <= width; ++j)
        {
            result[i - j] = static_cast<char>('0' + value % 10);
            value /= 10;
        }
    }
    return result;
}

bool AsterDate::operator==(const AsterDate& other) const noexcept
{
    return m_julianDay == other.m_julianDay;
}

std::strong_ordering AsterDate::operator<=>(const AsterDate& other) const noexcept
{
    return m_julianDay <=> other.m_julianDay;
}

AsterDate AsterDate::currentDate()
{
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    if (now == std::time_t(-1) || localtime_s(&local, &now) != 0)
    {
        return AsterDate();
    }
    return AsterDate(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
}

AsterDate AsterDate::fromString(std::string_view text)
{
    return fromString(text, text.size() == 8 ? "yyyyMMdd" : "yyyy-MM-dd");
}

AsterDate AsterDate::fromString(std::string_view text, std::string_view format)
{
    if (text.size() != format.size() || !isValidFormat(format))
    {
        return AsterDate();
    }
    int year = 0;
    int month = 0;
    int day = 0;
    for (std::size_t i = 0; i < format.size(); ++i)
    {
        const char token = format[i];
        if (token != 'y' && token != 'M' && token != 'd')
        {
            if (text[i] != token)
            {
                return AsterDate();
            }
            continue;
        }
        if (text[i] < '0' || text[i] > '9')
        {
            return AsterDate();
        }
        int& value = token == 'y' ? year : token == 'M' ? month : day;
        value = value * 10 + (text[i] - '0');
    }
    return AsterDate(year, month, day);
}

AsterDate AsterDate::fromJulianDay(std::int64_t day) noexcept
{
    AsterDate result;
    if (day >= m_firstDay && day <= m_lastDay)
    {
        result.m_julianDay = day;
    }
    return result;
}

bool AsterDate::isValid(int year, int month, int day) noexcept
{
    if (year < 1 || year > 9999 || month < 1 || month > 12 || day < 1 || day > 31)
    {
        return false;
    }
    return std::chrono::year_month_day{std::chrono::year{year}, std::chrono::month{unsigned(month)}, std::chrono::day{unsigned(day)}}.ok();
}

bool AsterDate::isLeapYear(int year) noexcept
{
    return year >= 1 && year <= 9999 && std::chrono::year{year}.is_leap();
}

bool AsterDate::isValidFormat(std::string_view format) noexcept
{
    unsigned seen = 0;
    for (std::size_t i = 0; i < format.size();)
    {
        const char token = format[i];
        if (token != 'y' && token != 'M' && token != 'd')
        {
            ++i;
            continue;
        }
        const unsigned flag = token == 'y' ? 1u : token == 'M' ? 2u : 4u;
        const std::string_view field(token == 'y' ? "yyyy" : token == 'M' ? "MM" : "dd");
        if ((seen & flag) != 0 || !format.substr(i).starts_with(field))
        {
            return false;
        }
        seen |= flag;
        i += field.size();
    }
    return seen == 7;
}
