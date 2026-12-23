#include "asterproduct.h"

AsterProduct::AsterProduct()
    : m_exchangeCode()
    , m_code()
    , m_name()
    , m_type(Aster::ProductType::Unknown)
    , m_currency()
    , m_tradingHours()
{
}

bool AsterProduct::isValid() const noexcept
{
    if (!isValidCode(m_exchangeCode) || !m_tradingHours.isValid())
    {
        return false;
    }
    if (m_type <= Aster::ProductType::Unknown || m_type > Aster::ProductType::MetalIndex)
    {
        return false;
    }
    if (!isValidCode(m_code) || !isValidCode(m_currency))
    {
        return false;
    }
    return m_name.find_first_not_of(" \t\n\r\f\v") != std::string::npos && m_name.find('\0') == std::string::npos;
}

const std::string& AsterProduct::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterProduct::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterProduct::code() const noexcept
{
    return m_code;
}

void AsterProduct::setCode(const std::string& code)
{
    m_code = code;
}

const std::string& AsterProduct::name() const noexcept
{
    return m_name;
}

void AsterProduct::setName(const std::string& name)
{
    m_name = name;
}

Aster::ProductType AsterProduct::type() const noexcept
{
    return m_type;
}

void AsterProduct::setType(Aster::ProductType type) noexcept
{
    m_type = type;
}

const std::string& AsterProduct::currency() const noexcept
{
    return m_currency;
}

void AsterProduct::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

const AsterTradingHours& AsterProduct::tradingHours() const noexcept
{
    return m_tradingHours;
}

void AsterProduct::setTradingHours(const AsterTradingHours& tradingHours)
{
    m_tradingHours = tradingHours;
}

bool AsterProduct::operator==(const AsterProduct& other) const noexcept
{
    return m_exchangeCode == other.m_exchangeCode && m_code == other.m_code && m_name == other.m_name &&
           m_type == other.m_type && m_currency == other.m_currency && m_tradingHours == other.m_tradingHours;
}

bool AsterProduct::isValidCode(const std::string& code) noexcept
{
    for (const unsigned char character : code)
    {
        if (character <= 0x20 || character == 0x7f)
        {
            return false;
        }
    }
    return !code.empty();
}
