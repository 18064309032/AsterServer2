#include <Windows.h>

#include "astertime.h"

AsterTime::AsterTime() noexcept
    : m_msecs(-1)
{
}

AsterTime::AsterTime(int h, int m, int s, int ms) noexcept
    : m_msecs(-1)
{
    setHMS(h, m, s, ms);
}

bool AsterTime::isNull() const noexcept
{
    return m_msecs == -1;
}

bool AsterTime::isValid() const noexcept
{
    return m_msecs >= 0 && m_msecs < m_msecsPerDay;
}

int AsterTime::hour() const noexcept
{
    return isValid() ? m_msecs / m_msecsPerHour : -1;
}

int AsterTime::minute() const noexcept
{
    return isValid() ? m_msecs / m_msecsPerMinute % 60 : -1;
}

int AsterTime::second() const noexcept
{
    return isValid() ? m_msecs / m_msecsPerSecond % 60 : -1;
}

int AsterTime::msec() const noexcept
{
    return isValid() ? m_msecs % m_msecsPerSecond : -1;
}

bool AsterTime::setHMS(int h, int m, int s, int ms) noexcept
{
    if (!isValid(h, m, s, ms))
    {
        m_msecs = -1;
        return false;
    }
    m_msecs = h * m_msecsPerHour + m * m_msecsPerMinute + s * m_msecsPerSecond + ms;
    return true;
}

AsterTime AsterTime::addSecs(int s) const noexcept
{
    return addMSecs((s % (m_msecsPerDay / m_msecsPerSecond)) * m_msecsPerSecond);
}

AsterTime AsterTime::addMSecs(int ms) const noexcept
{
    if (!isValid())
    {
        return AsterTime();
    }
    return fromMSecsSinceStartOfDay((m_msecs + ms % m_msecsPerDay + m_msecsPerDay) % m_msecsPerDay);
}

int AsterTime::secsTo(AsterTime time) const noexcept
{
    return isValid() && time.isValid() ? time.m_msecs / m_msecsPerSecond - m_msecs / m_msecsPerSecond : 0;
}

int AsterTime::msecsTo(AsterTime time) const noexcept
{
    return isValid() && time.isValid() ? time.m_msecs - m_msecs : 0;
}

int AsterTime::msecsSinceStartOfDay() const noexcept
{
    return m_msecs;
}

std::string AsterTime::toString() const
{
    return toString("HH:mm:ss");
}

std::string AsterTime::toString(std::string_view format) const
{
    if (!isValid())
    {
        return std::string();
    }
    const bool twelveHour = hasDayPeriod(format);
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
            continue;
        }
        if (field == 'A' || field == 'a')
        {
            result.append(field == 'A' ? (hour() < 12 ? "AM" : "PM") : (hour() < 12 ? "am" : "pm"));
            continue;
        }
        if (field == 'z')
        {
            std::string digits = std::to_string(1000 + msec()).substr(1);
            if (token.size() < 3)
            {
                while (digits.size() > 1 && digits.back() == '0')
                {
                    digits.pop_back();
                }
            }
            result.append(digits);
            continue;
        }
        int value = 0;
        switch (field)
        {
        case 'h':
            value = twelveHour ? (hour() + 11) % 12 + 1 : hour();
            break;
        case 'H':
            value = hour();
            break;
        case 'm':
            value = minute();
            break;
        case 's':
            value = second();
            break;
        default:
            result.append(token);
            continue;
        }
        if (token.size() == 2 && value < 10)
        {
            result.push_back('0');
        }
        result.append(std::to_string(value));
    }
    return result;
}

bool AsterTime::operator==(const AsterTime& other) const noexcept
{
    return m_msecs == other.m_msecs;
}

std::strong_ordering AsterTime::operator<=>(const AsterTime& other) const noexcept
{
    return m_msecs <=> other.m_msecs;
}

AsterTime AsterTime::currentTime()
{
    SYSTEMTIME local{};
    ::GetLocalTime(&local);
    return AsterTime(local.wHour, local.wMinute, local.wSecond, local.wMilliseconds);
}

AsterTime AsterTime::fromMSecsSinceStartOfDay(int msecs) noexcept
{
    AsterTime result;
    if (msecs >= 0 && msecs < m_msecsPerDay)
    {
        result.m_msecs = msecs;
    }
    return result;
}

AsterTime AsterTime::fromString(std::string_view text)
{
    return fromString(text, text.size() > 8 ? "HH:mm:ss.z" : "HH:mm:ss");
}

AsterTime AsterTime::fromString(std::string_view text, int ms)
{
    const AsterTime time = fromString(text, "HH:mm:ss");
    return AsterTime(time.hour(), time.minute(), time.second(), ms);
}

AsterTime AsterTime::fromString(std::string_view text, std::string_view format)
{
    int h = -1;
    int m = -1;
    int s = -1;
    int ms = -1;
    int period = -1;
    bool useClockHour = false;
    while (!format.empty())
    {
        const std::string_view token = takeToken(format);
        if (token.empty())
        {
            return AsterTime();
        }
        const char field = token.front();
        if (field == 'A' || field == 'a')
        {
            const std::string_view marker = text.substr(0, 2);
            if (period != -1 || (marker != "AM" && marker != "PM" && marker != "am" && marker != "pm"))
            {
                return AsterTime();
            }
            period = marker == "PM" || marker == "pm" ? 1 : 0;
            text.remove_prefix(2);
            continue;
        }
        if (field != 'H' && field != 'h' && field != 'm' && field != 's' && field != 'z')
        {
            std::string_view literal = token;
            if (field == '\'')
            {
                literal = token.size() == 2 ? std::string_view("'") : token.substr(1, token.size() - 2);
            }
            if (!text.starts_with(literal))
            {
                return AsterTime();
            }
            text.remove_prefix(literal.size());
            continue;
        }
        const int width = field == 'z' ? 3 : 2;
        int count = 0;
        int value = 0;
        while (count < width && !text.empty() && text.front() >= '0' && text.front() <= '9')
        {
            value = value * 10 + (text.front() - '0');
            text.remove_prefix(1);
            ++count;
        }
        if (count == 0 || (token.size() == static_cast<std::size_t>(width) && count != width))
        {
            return AsterTime();
        }
        if (field == 'z')
        {
            value *= count == 1 ? 100 : count == 2 ? 10 : 1;
        }
        int& component = field == 'z' ? ms : field == 's' ? s : field == 'm' ? m : h;
        if (component != -1 && component != value)
        {
            return AsterTime();
        }
        component = value;
        useClockHour = useClockHour || field == 'h';
    }
    if (!text.empty() || (h < 0 && m < 0 && s < 0 && ms < 0))
    {
        return AsterTime();
    }
    if (period >= 0)
    {
        if (useClockHour)
        {
            if (h < 1 || h > 12)
            {
                return AsterTime();
            }
            h = h % 12 + period * 12;
        }
        else if (h < 0 || h / 12 != period)
        {
            return AsterTime();
        }
    }
    return AsterTime(h < 0 ? 0 : h, m < 0 ? 0 : m, s < 0 ? 0 : s, ms < 0 ? 0 : ms);
}

bool AsterTime::isValid(int h, int m, int s, int ms) noexcept
{
    return h >= 0 && h < 24 && m >= 0 && m < 60 && s >= 0 && s < 60 && ms >= 0 && ms < 1000;
}

bool AsterTime::hasDayPeriod(std::string_view format) noexcept
{
    while (!format.empty())
    {
        const std::string_view token = takeToken(format);
        if (token.empty())
        {
            return false;
        }
        if (token.front() == 'A' || token.front() == 'a')
        {
            return true;
        }
    }
    return false;
}

std::string_view AsterTime::takeToken(std::string_view& format) noexcept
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
    else if (field == 'h' || field == 'H' || field == 'm' || field == 's' || field == 'z')
    {
        const std::size_t limit = field == 'z' ? 3 : 2;
        while (length < limit && length < format.size() && format[length] == field)
        {
            ++length;
        }
    }
    const std::string_view token = format.substr(0, length);
    format.remove_prefix(length);
    return token;
}
