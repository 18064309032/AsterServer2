#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterexchangerate.h"

AsterExchangeRate::AsterExchangeRate()
    : m_kind(Kind::Unknown)
    , m_brokerId()
    , m_fromCurrency()
    , m_fromCurrencyUnit(std::numeric_limits<double>::quiet_NaN())
    , m_toCurrency()
    , m_exchangeCode()
    , m_productCode()
    , m_quoteCurrency()
    , m_rate(std::numeric_limits<double>::quiet_NaN())
{
}

AsterExchangeRate::Kind AsterExchangeRate::kind() const noexcept
{
    return m_kind;
}

void AsterExchangeRate::setKind(Kind kind) noexcept
{
    m_kind = kind;
}

const std::string& AsterExchangeRate::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterExchangeRate::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterExchangeRate::fromCurrency() const noexcept
{
    return m_fromCurrency;
}

void AsterExchangeRate::setFromCurrency(const std::string& fromCurrency)
{
    m_fromCurrency = fromCurrency;
}

double AsterExchangeRate::fromCurrencyUnit() const noexcept
{
    return m_fromCurrencyUnit;
}

void AsterExchangeRate::setFromCurrencyUnit(double fromCurrencyUnit) noexcept
{
    m_fromCurrencyUnit = fromCurrencyUnit;
}

const std::string& AsterExchangeRate::toCurrency() const noexcept
{
    return m_toCurrency;
}

void AsterExchangeRate::setToCurrency(const std::string& toCurrency)
{
    m_toCurrency = toCurrency;
}

const std::string& AsterExchangeRate::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterExchangeRate::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterExchangeRate::productCode() const noexcept
{
    return m_productCode;
}

void AsterExchangeRate::setProductCode(const std::string& productCode)
{
    m_productCode = productCode;
}

const std::string& AsterExchangeRate::quoteCurrency() const noexcept
{
    return m_quoteCurrency;
}

void AsterExchangeRate::setQuoteCurrency(const std::string& quoteCurrency)
{
    m_quoteCurrency = quoteCurrency;
}

double AsterExchangeRate::rate() const noexcept
{
    return m_rate;
}

void AsterExchangeRate::setRate(double rate) noexcept
{
    m_rate = rate;
}

bool AsterExchangeRate::isValid() const noexcept
{
    return m_kind >= Kind::Unknown &&
           m_kind <= Kind::Product &&
           (std::isnan(m_fromCurrencyUnit) || (std::isfinite(m_fromCurrencyUnit) && m_fromCurrencyUnit >= 0.0)) &&
           std::isfinite(m_rate) &&
           m_rate > 0.0 &&
           ((m_kind == Kind::Currency &&
            Aster::isValidCtpCode(m_brokerId, 10) &&
            Aster::isValidCtpCode(m_fromCurrency, 3) &&
            Aster::isValidCtpCode(m_toCurrency, 3) &&
            m_fromCurrencyUnit > 0.0 &&
            m_exchangeCode.empty() &&
            m_productCode.empty() &&
            m_quoteCurrency.empty()) ||
            (m_kind == Kind::Product &&
            Aster::isValidCtpCode(m_exchangeCode, 8) &&
            Aster::isValidCtpCode(m_productCode, 40) &&
            Aster::isValidCtpCode(m_quoteCurrency, 3) &&
            m_brokerId.empty() &&
            m_fromCurrency.empty() &&
            m_toCurrency.empty() &&
            std::isnan(m_fromCurrencyUnit)));
}

bool AsterExchangeRate::isEmpty() const noexcept
{
    return m_kind == Kind::Unknown &&
           m_brokerId.empty() &&
           m_fromCurrency.empty() &&
           std::isnan(m_fromCurrencyUnit) &&
           m_toCurrency.empty() &&
           m_exchangeCode.empty() &&
           m_productCode.empty() &&
           m_quoteCurrency.empty() &&
           std::isnan(m_rate);
}

void AsterExchangeRate::clear()
{
    *this = AsterExchangeRate();
}
