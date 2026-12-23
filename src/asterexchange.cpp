#include "asterexchange.h"

AsterExchange::AsterExchange()
    : m_code()
    , m_name()
    , m_timeZone()
{
}

AsterExchange::AsterExchange(const std::string& code, const std::string& name, const AsterTimeZone& timeZone)
    : AsterExchange()
{
    if (code.empty() || !timeZone.isValid())
    {
        return;
    }
    for (const unsigned char character : code)
    {
        if (character <= 0x20 || character == 0x7f)
        {
            return;
        }
    }
    if (name.find_first_not_of(" \t\n\r\f\v") == std::string::npos || name.find('\0') != std::string::npos)
    {
        return;
    }
    m_code = code;
    m_name = name;
    m_timeZone = timeZone;
}

bool AsterExchange::isValid() const noexcept
{
    return !m_code.empty() && !m_name.empty() && m_timeZone.isValid();
}

const std::string& AsterExchange::code() const noexcept
{
    return m_code;
}

const std::string& AsterExchange::name() const noexcept
{
    return m_name;
}

const AsterTimeZone& AsterExchange::timeZone() const noexcept
{
    return m_timeZone;
}

AsterDateTime AsterExchange::currentDateTime() const
{
    if (!isValid())
    {
        return AsterDateTime();
    }
    return AsterDateTime::currentDateTime(m_timeZone);
}

bool AsterExchange::operator==(const AsterExchange& other) const noexcept
{
    return m_code == other.m_code && m_name == other.m_name && m_timeZone == other.m_timeZone;
}
