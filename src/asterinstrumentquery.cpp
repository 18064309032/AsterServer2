#include "asterctpfields.h"

#include "asterinstrumentquery.h"

AsterInstrumentQuery::AsterInstrumentQuery()
    : m_nativeInstrumentCode()
    , m_exchangeCode()
    , m_exchangeInstrumentCode()
    , m_productCode()
    , m_tradingType(AsterInstrumentQuery::TradingType::All)
    , m_instrumentClass(AsterInstrumentQuery::InstrumentClass::All)
{
}

AsterInstrumentQuery::AsterInstrumentQuery(AsterInstrumentQuery::InstrumentClass instrumentClass, AsterInstrumentQuery::TradingType tradingType)
    : AsterInstrumentQuery()
{
    setInstrumentClass(instrumentClass);
    setTradingType(tradingType);
}

const std::string& AsterInstrumentQuery::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterInstrumentQuery::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterInstrumentQuery::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterInstrumentQuery::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterInstrumentQuery::exchangeInstrumentCode() const noexcept
{
    return m_exchangeInstrumentCode;
}

void AsterInstrumentQuery::setExchangeInstrumentCode(const std::string& exchangeInstrumentCode)
{
    m_exchangeInstrumentCode = exchangeInstrumentCode;
}

const std::string& AsterInstrumentQuery::productCode() const noexcept
{
    return m_productCode;
}

void AsterInstrumentQuery::setProductCode(const std::string& productCode)
{
    m_productCode = productCode;
}

AsterInstrumentQuery::TradingType AsterInstrumentQuery::tradingType() const noexcept
{
    return m_tradingType;
}

void AsterInstrumentQuery::setTradingType(AsterInstrumentQuery::TradingType tradingType) noexcept
{
    m_tradingType = tradingType;
}

AsterInstrumentQuery::InstrumentClass AsterInstrumentQuery::instrumentClass() const noexcept
{
    return m_instrumentClass;
}

void AsterInstrumentQuery::setInstrumentClass(AsterInstrumentQuery::InstrumentClass instrumentClass) noexcept
{
    m_instrumentClass = instrumentClass;
}

bool AsterInstrumentQuery::isValid() const noexcept
{
    if (!m_nativeInstrumentCode.empty() && !Aster::isValidCtpCode(m_nativeInstrumentCode, 80))
    {
        return false;
    }
    if (!m_exchangeCode.empty() && !Aster::isValidCtpCode(m_exchangeCode, 8))
    {
        return false;
    }
    if (!m_exchangeInstrumentCode.empty() && !Aster::isValidCtpCode(m_exchangeInstrumentCode, 80))
    {
        return false;
    }
    if (!m_productCode.empty() && !Aster::isValidCtpCode(m_productCode, 80))
    {
        return false;
    }
    if (m_tradingType < AsterInstrumentQuery::TradingType::All || m_tradingType > AsterInstrumentQuery::TradingType::NotTrading)
    {
        return false;
    }
    if (m_instrumentClass < AsterInstrumentQuery::InstrumentClass::All || m_instrumentClass > AsterInstrumentQuery::InstrumentClass::Combination)
    {
        return false;
    }
    return true;
}

bool AsterInstrumentQuery::isEmpty() const noexcept
{
    return m_nativeInstrumentCode.empty() && m_exchangeCode.empty() && m_exchangeInstrumentCode.empty() &&
           m_productCode.empty() && m_tradingType == AsterInstrumentQuery::TradingType::All &&
           m_instrumentClass == AsterInstrumentQuery::InstrumentClass::All;
}

void AsterInstrumentQuery::clear()
{
    *this = AsterInstrumentQuery();
}
