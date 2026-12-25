#include <cmath>

#include "asterctpfields.h"

#include "asteroptioncostquery.h"

AsterOptionCostQuery::AsterOptionCostQuery()
    : m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_inputPrice(0.0)
    , m_underlyingPrice(0.0)
    , m_exchangeCode()
    , m_investUnitId()
    , m_nativeInstrumentCode()
{
}

AsterOptionCostQuery::AsterOptionCostQuery(
    const std::string& nativeInstrumentCode,
    Aster::HedgeFlag hedgeFlag,
    double inputPrice,
    double underlyingPrice)
    : AsterOptionCostQuery()
{
    setNativeInstrumentCode(nativeInstrumentCode);
    setHedgeFlag(hedgeFlag);
    setInputPrice(inputPrice);
    setUnderlyingPrice(underlyingPrice);
}

Aster::HedgeFlag AsterOptionCostQuery::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterOptionCostQuery::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

double AsterOptionCostQuery::inputPrice() const noexcept
{
    return m_inputPrice;
}

void AsterOptionCostQuery::setInputPrice(double inputPrice) noexcept
{
    m_inputPrice = inputPrice;
}

double AsterOptionCostQuery::underlyingPrice() const noexcept
{
    return m_underlyingPrice;
}

void AsterOptionCostQuery::setUnderlyingPrice(double underlyingPrice) noexcept
{
    m_underlyingPrice = underlyingPrice;
}

const std::string& AsterOptionCostQuery::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterOptionCostQuery::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterOptionCostQuery::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterOptionCostQuery::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterOptionCostQuery::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterOptionCostQuery::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

bool AsterOptionCostQuery::isValid() const noexcept
{
    if (m_hedgeFlag <= Aster::HedgeFlag::Unknown || m_hedgeFlag > Aster::HedgeFlag::HedgeSpec)
    {
        return false;
    }
    if (!std::isfinite(m_inputPrice) || m_inputPrice < 0.0)
    {
        return false;
    }
    if (!std::isfinite(m_underlyingPrice) || m_underlyingPrice < 0.0)
    {
        return false;
    }
    if (!m_exchangeCode.empty() && !Aster::isValidCtpCode(m_exchangeCode, 8))
    {
        return false;
    }
    if (!m_investUnitId.empty() && !Aster::isValidCtpCode(m_investUnitId, 16))
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_nativeInstrumentCode, 80))
    {
        return false;
    }
    return true;
}

bool AsterOptionCostQuery::isEmpty() const noexcept
{
    return m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           m_inputPrice == 0.0 && m_underlyingPrice == 0.0 && m_exchangeCode.empty() && m_investUnitId.empty() &&
           m_nativeInstrumentCode.empty();
}

void AsterOptionCostQuery::clear()
{
    *this = AsterOptionCostQuery();
}
