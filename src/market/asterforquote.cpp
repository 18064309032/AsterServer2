#include "asterforquote.h"

AsterForQuote::AsterForQuote(const std::string& exchangeCode, const std::string& instrumentCode)
    : m_exchangeCode(exchangeCode),
      m_instrumentCode(instrumentCode),
      m_forQuoteSysId(),
      m_tradingDay(),
      m_actionDay(),
      m_forQuoteTime()
{
}

void AsterForQuote::setInstrument(const std::string& exchangeCode, const std::string& instrumentCode)
{
    m_exchangeCode = exchangeCode;
    m_instrumentCode = instrumentCode;
}

const std::string& AsterForQuote::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterForQuote::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const std::string& AsterForQuote::forQuoteSysId() const noexcept
{
    return m_forQuoteSysId;
}

void AsterForQuote::setForQuoteSysId(const std::string& forQuoteSysId)
{
    m_forQuoteSysId = forQuoteSysId;
}

const AsterDate& AsterForQuote::tradingDay() const noexcept
{
    return m_tradingDay;
}

void AsterForQuote::setTradingDay(const AsterDate& tradingDay) noexcept
{
    m_tradingDay = tradingDay;
}

const AsterDate& AsterForQuote::actionDay() const noexcept
{
    return m_actionDay;
}

void AsterForQuote::setActionDay(const AsterDate& actionDay) noexcept
{
    m_actionDay = actionDay;
}

const AsterTime& AsterForQuote::forQuoteTime() const noexcept
{
    return m_forQuoteTime;
}

void AsterForQuote::setForQuoteTime(const AsterTime& forQuoteTime) noexcept
{
    m_forQuoteTime = forQuoteTime;
}

bool AsterForQuote::hasIdentity() const noexcept
{
    return !m_exchangeCode.empty() && !m_instrumentCode.empty() && !m_forQuoteSysId.empty();
}
