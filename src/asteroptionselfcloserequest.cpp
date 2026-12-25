#include "asterctpfields.h"

#include "asteroptionselfcloserequest.h"

AsterOptionSelfCloseRequest::AsterOptionSelfCloseRequest()
    : m_optionSelfCloseRef()
    , m_volume(0)
    , m_businessUnit()
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_selfCloseFlag(AsterOptionSelfCloseRequest::CloseFlag::Unknown)
    , m_exchangeCode()
    , m_investUnitId()
    , m_accountId()
    , m_currency()
    , m_clientId()
    , m_macAddress()
    , m_nativeInstrumentCode()
    , m_ipAddress()
{
}

AsterOptionSelfCloseRequest::AsterOptionSelfCloseRequest(
    const std::string& nativeInstrumentCode,
    int volume,
    AsterOptionSelfCloseRequest::CloseFlag selfCloseFlag)
    : AsterOptionSelfCloseRequest()
{
    setNativeInstrumentCode(nativeInstrumentCode);
    setVolume(volume);
    setSelfCloseFlag(selfCloseFlag);
}

const std::string& AsterOptionSelfCloseRequest::optionSelfCloseRef() const noexcept
{
    return m_optionSelfCloseRef;
}

void AsterOptionSelfCloseRequest::setOptionSelfCloseRef(const std::string& optionSelfCloseRef)
{
    m_optionSelfCloseRef = optionSelfCloseRef;
}

int AsterOptionSelfCloseRequest::volume() const noexcept
{
    return m_volume;
}

void AsterOptionSelfCloseRequest::setVolume(int volume) noexcept
{
    m_volume = volume;
}

const std::string& AsterOptionSelfCloseRequest::businessUnit() const noexcept
{
    return m_businessUnit;
}

void AsterOptionSelfCloseRequest::setBusinessUnit(const std::string& businessUnit)
{
    m_businessUnit = businessUnit;
}

Aster::HedgeFlag AsterOptionSelfCloseRequest::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterOptionSelfCloseRequest::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

AsterOptionSelfCloseRequest::CloseFlag AsterOptionSelfCloseRequest::selfCloseFlag() const noexcept
{
    return m_selfCloseFlag;
}

void AsterOptionSelfCloseRequest::setSelfCloseFlag(AsterOptionSelfCloseRequest::CloseFlag selfCloseFlag) noexcept
{
    m_selfCloseFlag = selfCloseFlag;
}

const std::string& AsterOptionSelfCloseRequest::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterOptionSelfCloseRequest::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterOptionSelfCloseRequest::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterOptionSelfCloseRequest::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterOptionSelfCloseRequest::accountId() const noexcept
{
    return m_accountId;
}

void AsterOptionSelfCloseRequest::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterOptionSelfCloseRequest::currency() const noexcept
{
    return m_currency;
}

void AsterOptionSelfCloseRequest::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

const std::string& AsterOptionSelfCloseRequest::clientId() const noexcept
{
    return m_clientId;
}

void AsterOptionSelfCloseRequest::setClientId(const std::string& clientId)
{
    m_clientId = clientId;
}

const std::string& AsterOptionSelfCloseRequest::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterOptionSelfCloseRequest::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterOptionSelfCloseRequest::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterOptionSelfCloseRequest::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterOptionSelfCloseRequest::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterOptionSelfCloseRequest::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

bool AsterOptionSelfCloseRequest::isValid() const noexcept
{
    if (!m_optionSelfCloseRef.empty() && !Aster::isValidCtpCode(m_optionSelfCloseRef, 12))
    {
        return false;
    }
    if (m_volume <= 0)
    {
        return false;
    }
    if (m_businessUnit.size() > 20 || m_businessUnit.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_hedgeFlag <= Aster::HedgeFlag::Unknown || m_hedgeFlag > Aster::HedgeFlag::HedgeSpec)
    {
        return false;
    }
    if (m_selfCloseFlag <= AsterOptionSelfCloseRequest::CloseFlag::Unknown || m_selfCloseFlag > AsterOptionSelfCloseRequest::CloseFlag::ReserveFuturePosition)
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
    if (!m_accountId.empty() && !Aster::isValidCtpCode(m_accountId, 12))
    {
        return false;
    }
    if (!m_currency.empty() && !Aster::isValidCtpCode(m_currency, 3))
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
    return true;
}

bool AsterOptionSelfCloseRequest::isEmpty() const noexcept
{
    return m_optionSelfCloseRef.empty() && m_volume == 0 && m_businessUnit.empty() && m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           m_selfCloseFlag == AsterOptionSelfCloseRequest::CloseFlag::Unknown && m_exchangeCode.empty() &&
           m_investUnitId.empty() && m_accountId.empty() && m_currency.empty() && m_clientId.empty() &&
           m_macAddress.empty() && m_nativeInstrumentCode.empty() && m_ipAddress.empty();
}

void AsterOptionSelfCloseRequest::clear()
{
    *this = AsterOptionSelfCloseRequest();
}
