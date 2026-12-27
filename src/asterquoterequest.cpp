#include <cmath>

#include "asterctpfields.h"

#include "asterquoterequest.h"

AsterQuoteRequest::AsterQuoteRequest()
    : m_quoteRef()
    , m_askPrice(0.0)
    , m_bidPrice(0.0)
    , m_askVolume(0)
    , m_bidVolume(0)
    , m_businessUnit()
    , m_askOffsetFlag(Aster::OffsetFlag::Unknown)
    , m_bidOffsetFlag(Aster::OffsetFlag::Unknown)
    , m_askHedgeFlag(Aster::HedgeFlag::Unknown)
    , m_bidHedgeFlag(Aster::HedgeFlag::Unknown)
    , m_askOrderRef()
    , m_bidOrderRef()
    , m_forQuoteSysId()
    , m_exchangeCode()
    , m_investUnitId()
    , m_clientId()
    , m_macAddress()
    , m_nativeInstrumentCode()
    , m_ipAddress()
    , m_replaceSysId()
    , m_timeCondition(Aster::TimeCondition::GFD)
    , m_memo()
    , m_sessionRequestSequence(0)
{
}

AsterQuoteRequest::AsterQuoteRequest(
    const std::string& nativeInstrumentCode,
    double askPrice,
    int askVolume,
    double bidPrice,
    int bidVolume)
    : AsterQuoteRequest()
{
    setNativeInstrumentCode(nativeInstrumentCode);
    setAskPrice(askPrice);
    setAskVolume(askVolume);
    setBidPrice(bidPrice);
    setBidVolume(bidVolume);
}

const std::string& AsterQuoteRequest::quoteRef() const noexcept
{
    return m_quoteRef;
}

void AsterQuoteRequest::setQuoteRef(const std::string& quoteRef)
{
    m_quoteRef = quoteRef;
}

double AsterQuoteRequest::askPrice() const noexcept
{
    return m_askPrice;
}

void AsterQuoteRequest::setAskPrice(double askPrice) noexcept
{
    m_askPrice = askPrice;
}

double AsterQuoteRequest::bidPrice() const noexcept
{
    return m_bidPrice;
}

void AsterQuoteRequest::setBidPrice(double bidPrice) noexcept
{
    m_bidPrice = bidPrice;
}

int AsterQuoteRequest::askVolume() const noexcept
{
    return m_askVolume;
}

void AsterQuoteRequest::setAskVolume(int askVolume) noexcept
{
    m_askVolume = askVolume;
}

int AsterQuoteRequest::bidVolume() const noexcept
{
    return m_bidVolume;
}

void AsterQuoteRequest::setBidVolume(int bidVolume) noexcept
{
    m_bidVolume = bidVolume;
}

const std::string& AsterQuoteRequest::businessUnit() const noexcept
{
    return m_businessUnit;
}

void AsterQuoteRequest::setBusinessUnit(const std::string& businessUnit)
{
    m_businessUnit = businessUnit;
}

Aster::OffsetFlag AsterQuoteRequest::askOffsetFlag() const noexcept
{
    return m_askOffsetFlag;
}

void AsterQuoteRequest::setAskOffsetFlag(Aster::OffsetFlag askOffsetFlag) noexcept
{
    m_askOffsetFlag = askOffsetFlag;
}

Aster::OffsetFlag AsterQuoteRequest::bidOffsetFlag() const noexcept
{
    return m_bidOffsetFlag;
}

void AsterQuoteRequest::setBidOffsetFlag(Aster::OffsetFlag bidOffsetFlag) noexcept
{
    m_bidOffsetFlag = bidOffsetFlag;
}

Aster::HedgeFlag AsterQuoteRequest::askHedgeFlag() const noexcept
{
    return m_askHedgeFlag;
}

void AsterQuoteRequest::setAskHedgeFlag(Aster::HedgeFlag askHedgeFlag) noexcept
{
    m_askHedgeFlag = askHedgeFlag;
}

Aster::HedgeFlag AsterQuoteRequest::bidHedgeFlag() const noexcept
{
    return m_bidHedgeFlag;
}

void AsterQuoteRequest::setBidHedgeFlag(Aster::HedgeFlag bidHedgeFlag) noexcept
{
    m_bidHedgeFlag = bidHedgeFlag;
}

const std::string& AsterQuoteRequest::askOrderRef() const noexcept
{
    return m_askOrderRef;
}

void AsterQuoteRequest::setAskOrderRef(const std::string& askOrderRef)
{
    m_askOrderRef = askOrderRef;
}

const std::string& AsterQuoteRequest::bidOrderRef() const noexcept
{
    return m_bidOrderRef;
}

void AsterQuoteRequest::setBidOrderRef(const std::string& bidOrderRef)
{
    m_bidOrderRef = bidOrderRef;
}

const std::string& AsterQuoteRequest::forQuoteSysId() const noexcept
{
    return m_forQuoteSysId;
}

void AsterQuoteRequest::setForQuoteSysId(const std::string& forQuoteSysId)
{
    m_forQuoteSysId = forQuoteSysId;
}

const std::string& AsterQuoteRequest::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterQuoteRequest::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterQuoteRequest::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterQuoteRequest::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterQuoteRequest::clientId() const noexcept
{
    return m_clientId;
}

void AsterQuoteRequest::setClientId(const std::string& clientId)
{
    m_clientId = clientId;
}

const std::string& AsterQuoteRequest::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterQuoteRequest::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterQuoteRequest::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterQuoteRequest::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterQuoteRequest::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterQuoteRequest::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

const std::string& AsterQuoteRequest::replaceSysId() const noexcept
{
    return m_replaceSysId;
}

void AsterQuoteRequest::setReplaceSysId(const std::string& replaceSysId)
{
    m_replaceSysId = replaceSysId;
}

Aster::TimeCondition AsterQuoteRequest::timeCondition() const noexcept
{
    return m_timeCondition;
}

void AsterQuoteRequest::setTimeCondition(Aster::TimeCondition timeCondition) noexcept
{
    m_timeCondition = timeCondition;
}

const std::string& AsterQuoteRequest::memo() const noexcept
{
    return m_memo;
}

void AsterQuoteRequest::setMemo(const std::string& memo)
{
    m_memo = memo;
}

int AsterQuoteRequest::sessionRequestSequence() const noexcept
{
    return m_sessionRequestSequence;
}

void AsterQuoteRequest::setSessionRequestSequence(int sessionRequestSequence) noexcept
{
    m_sessionRequestSequence = sessionRequestSequence;
}

bool AsterQuoteRequest::isValid() const noexcept
{
    if (m_sessionRequestSequence < 0)
    {
        return false;
    }
    if (!m_quoteRef.empty() && !Aster::isValidCtpCode(m_quoteRef, 12))
    {
        return false;
    }
    if (!std::isfinite(m_askPrice) || m_askPrice <= 0.0)
    {
        return false;
    }
    if (!std::isfinite(m_bidPrice) || m_bidPrice <= 0.0)
    {
        return false;
    }
    if (m_askVolume <= 0)
    {
        return false;
    }
    if (m_bidVolume <= 0)
    {
        return false;
    }
    if (m_businessUnit.size() > 20 || m_businessUnit.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_askOffsetFlag <= Aster::OffsetFlag::Unknown || m_askOffsetFlag > Aster::OffsetFlag::LocalForceClose)
    {
        return false;
    }
    if (m_bidOffsetFlag <= Aster::OffsetFlag::Unknown || m_bidOffsetFlag > Aster::OffsetFlag::LocalForceClose)
    {
        return false;
    }
    if (m_askHedgeFlag <= Aster::HedgeFlag::Unknown || m_askHedgeFlag > Aster::HedgeFlag::HedgeSpec)
    {
        return false;
    }
    if (m_bidHedgeFlag <= Aster::HedgeFlag::Unknown || m_bidHedgeFlag > Aster::HedgeFlag::HedgeSpec)
    {
        return false;
    }
    if (!m_askOrderRef.empty() && !Aster::isValidCtpCode(m_askOrderRef, 12))
    {
        return false;
    }
    if (!m_bidOrderRef.empty() && !Aster::isValidCtpCode(m_bidOrderRef, 12))
    {
        return false;
    }
    if (m_forQuoteSysId.size() > 20 || m_forQuoteSysId.find('\0') != std::string::npos)
    {
        return false;
    }
    if (!m_forQuoteSysId.empty() && m_forQuoteSysId.find_first_not_of(" \t\r\n") == std::string::npos)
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
    if (!m_clientId.empty() && !Aster::isValidCtpCode(m_clientId, 10))
    {
        return false;
    }
    if (!m_macAddress.empty() && !Aster::isValidCtpCode(m_macAddress, 20))
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_nativeInstrumentCode, 80))
    {
        return false;
    }
    if (!m_ipAddress.empty() && !Aster::isValidCtpCode(m_ipAddress, 32))
    {
        return false;
    }
    if (m_replaceSysId.size() > 20 || m_replaceSysId.find('\0') != std::string::npos)
    {
        return false;
    }
    if (!m_replaceSysId.empty() && m_replaceSysId.find_first_not_of(" \t\r\n") == std::string::npos)
    {
        return false;
    }
    if (m_timeCondition <= Aster::TimeCondition::Unknown || m_timeCondition > Aster::TimeCondition::GFA)
    {
        return false;
    }
    if (m_memo.size() > 12 || m_memo.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_bidPrice >= m_askPrice)
    {
        return false;
    }
    return true;
}

bool AsterQuoteRequest::isEmpty() const noexcept
{
    return m_quoteRef.empty() && m_askPrice == 0.0 && m_bidPrice == 0.0 && m_askVolume == 0 && m_bidVolume == 0 &&
           m_businessUnit.empty() && m_askOffsetFlag == Aster::OffsetFlag::Unknown &&
           m_bidOffsetFlag == Aster::OffsetFlag::Unknown && m_askHedgeFlag == Aster::HedgeFlag::Unknown &&
           m_bidHedgeFlag == Aster::HedgeFlag::Unknown && m_askOrderRef.empty() && m_bidOrderRef.empty() &&
           m_forQuoteSysId.empty() && m_exchangeCode.empty() && m_investUnitId.empty() && m_clientId.empty() &&
           m_macAddress.empty() && m_nativeInstrumentCode.empty() && m_ipAddress.empty() && m_replaceSysId.empty() &&
           m_timeCondition == Aster::TimeCondition::GFD && m_memo.empty() &&
           m_sessionRequestSequence == 0;
}

void AsterQuoteRequest::clear()
{
    *this = AsterQuoteRequest();
}
