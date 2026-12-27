#include "asterexchange.h"

AsterExchange::AsterExchange()
    : m_code()
    , m_name()
    , m_timeZone()
    , m_property(Property::Unknown)
{
}

AsterExchange::AsterExchange(const std::string& code, const std::string& name, Property property)
    : AsterExchange()
{
    if (code.empty() || property < Property::Unknown || property > Property::GenerateOrderByTrade)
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
    m_property = property;
}

AsterExchange::AsterExchange(const std::string& code, const std::string& name, const AsterTimeZone& timeZone)
    : AsterExchange(code, name, Property::Unknown)
{
    if (!timeZone.isValid())
    {
        *this = AsterExchange();
        return;
    }
    if (!m_code.empty())
    {
        m_timeZone = timeZone;
    }
}

bool AsterExchange::hasValidDefinition() const noexcept
{
    if (m_property < Property::Unknown || m_property > Property::GenerateOrderByTrade)
    {
        return false;
    }
    return !m_code.empty() && !m_name.empty();
}

bool AsterExchange::isValid() const noexcept
{
    return hasValidDefinition() && m_timeZone.isValid();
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

AsterExchange::Property AsterExchange::property() const noexcept
{
    return m_property;
}

void AsterExchange::setProperty(Property property) noexcept
{
    m_property = property;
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
    return m_code == other.m_code && m_name == other.m_name && m_timeZone == other.m_timeZone &&
           m_property == other.m_property;
}
