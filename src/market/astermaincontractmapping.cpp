#include <limits>

#include "astermaincontractmapping.h"

AsterMainContractMapping::AsterMainContractMapping(const std::string& exchangeCode, const std::string& productCode)
    : m_exchangeCode(exchangeCode),
      m_productCode(productCode),
      m_tradingDay(),
      m_fromCode(),
      m_toCode(),
      m_fromPrice(std::numeric_limits<double>::quiet_NaN()),
      m_toPrice(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterMainContractMapping::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterMainContractMapping::productCode() const noexcept
{
    return m_productCode;
}

const AsterDate& AsterMainContractMapping::tradingDay() const noexcept
{
    return m_tradingDay;
}

const std::string& AsterMainContractMapping::fromCode() const noexcept
{
    return m_fromCode;
}

const std::string& AsterMainContractMapping::toCode() const noexcept
{
    return m_toCode;
}

double AsterMainContractMapping::fromPrice() const noexcept
{
    return m_fromPrice;
}

double AsterMainContractMapping::toPrice() const noexcept
{
    return m_toPrice;
}

void AsterMainContractMapping::setTradingDay(const AsterDate& tradingDay)
{
    m_tradingDay = tradingDay;
}

void AsterMainContractMapping::setFromCode(const std::string& fromCode)
{
    m_fromCode = fromCode;
}

void AsterMainContractMapping::setToCode(const std::string& toCode)
{
    m_toCode = toCode;
}

void AsterMainContractMapping::setFromPrice(double price) noexcept
{
    m_fromPrice = price;
}

void AsterMainContractMapping::setToPrice(double price) noexcept
{
    m_toPrice = price;
}
