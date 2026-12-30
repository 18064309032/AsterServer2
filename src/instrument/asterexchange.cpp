#include "asterexchange.h"

AsterExchange::AsterExchange(const std::string& code)
    : m_code(code),
      m_name(),
      m_shortName(),
      m_countryCode(),
      m_countryName(),
      m_timezone(),
      m_website(),
      m_address(),
      m_phone(),
      m_email(),
      m_description()
{
}

const std::string& AsterExchange::code() const noexcept
{
    return m_code;
}

const std::string& AsterExchange::name() const noexcept
{
    return m_name;
}

const std::string& AsterExchange::shortName() const noexcept
{
    return m_shortName;
}

const std::string& AsterExchange::countryCode() const noexcept
{
    return m_countryCode;
}

const std::string& AsterExchange::countryName() const noexcept
{
    return m_countryName;
}

const std::string& AsterExchange::timezone() const noexcept
{
    return m_timezone;
}

const std::string& AsterExchange::website() const noexcept
{
    return m_website;
}

const std::string& AsterExchange::address() const noexcept
{
    return m_address;
}

const std::string& AsterExchange::phone() const noexcept
{
    return m_phone;
}

const std::string& AsterExchange::email() const noexcept
{
    return m_email;
}

const std::string& AsterExchange::description() const noexcept
{
    return m_description;
}

void AsterExchange::setName(const std::string& name)
{
    m_name = name;
}

void AsterExchange::setShortName(const std::string& shortName)
{
    m_shortName = shortName;
}

void AsterExchange::setCountryCode(const std::string& countryCode)
{
    m_countryCode = countryCode;
}

void AsterExchange::setCountryName(const std::string& countryName)
{
    m_countryName = countryName;
}

void AsterExchange::setTimezone(const std::string& timezone)
{
    m_timezone = timezone;
}

void AsterExchange::setWebsite(const std::string& website)
{
    m_website = website;
}

void AsterExchange::setAddress(const std::string& address)
{
    m_address = address;
}

void AsterExchange::setPhone(const std::string& phone)
{
    m_phone = phone;
}

void AsterExchange::setEmail(const std::string& email)
{
    m_email = email;
}

void AsterExchange::setDescription(const std::string& description)
{
    m_description = description;
}
