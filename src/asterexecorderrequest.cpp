#include "asterctpfields.h"

#include "asterexecorderrequest.h"

AsterExecOrderRequest::AsterExecOrderRequest()
    : m_execOrderRef()
    , m_volume(0)
    , m_businessUnit()
    , m_offsetFlag(Aster::OffsetFlag::Unknown)
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_actionType(AsterExecOrderRequest::Type::Unknown)
    , m_positionDirection(Aster::PositionDirection::Unknown)
    , m_closeFlag(AsterExecOrderRequest::CloseFlag::Unknown)
    , m_reservePosition(false)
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

AsterExecOrderRequest::AsterExecOrderRequest(const std::string& nativeInstrumentCode, int volume, AsterExecOrderRequest::Type actionType)
    : AsterExecOrderRequest()
{
    setNativeInstrumentCode(nativeInstrumentCode);
    setVolume(volume);
    setActionType(actionType);
}

const std::string& AsterExecOrderRequest::execOrderRef() const noexcept
{
    return m_execOrderRef;
}

void AsterExecOrderRequest::setExecOrderRef(const std::string& execOrderRef)
{
    m_execOrderRef = execOrderRef;
}

int AsterExecOrderRequest::volume() const noexcept
{
    return m_volume;
}

void AsterExecOrderRequest::setVolume(int volume) noexcept
{
    m_volume = volume;
}

const std::string& AsterExecOrderRequest::businessUnit() const noexcept
{
    return m_businessUnit;
}

void AsterExecOrderRequest::setBusinessUnit(const std::string& businessUnit)
{
    m_businessUnit = businessUnit;
}

Aster::OffsetFlag AsterExecOrderRequest::offsetFlag() const noexcept
{
    return m_offsetFlag;
}

void AsterExecOrderRequest::setOffsetFlag(Aster::OffsetFlag offsetFlag) noexcept
{
    m_offsetFlag = offsetFlag;
}

Aster::HedgeFlag AsterExecOrderRequest::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterExecOrderRequest::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

AsterExecOrderRequest::Type AsterExecOrderRequest::actionType() const noexcept
{
    return m_actionType;
}

void AsterExecOrderRequest::setActionType(AsterExecOrderRequest::Type actionType) noexcept
{
    m_actionType = actionType;
}

Aster::PositionDirection AsterExecOrderRequest::positionDirection() const noexcept
{
    return m_positionDirection;
}

void AsterExecOrderRequest::setPositionDirection(Aster::PositionDirection positionDirection) noexcept
{
    m_positionDirection = positionDirection;
}

AsterExecOrderRequest::CloseFlag AsterExecOrderRequest::closeFlag() const noexcept
{
    return m_closeFlag;
}

void AsterExecOrderRequest::setCloseFlag(AsterExecOrderRequest::CloseFlag closeFlag) noexcept
{
    m_closeFlag = closeFlag;
}

bool AsterExecOrderRequest::reservePosition() const noexcept
{
    return m_reservePosition;
}

void AsterExecOrderRequest::setReservePosition(bool reserve) noexcept
{
    m_reservePosition = reserve;
}

const std::string& AsterExecOrderRequest::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterExecOrderRequest::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterExecOrderRequest::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterExecOrderRequest::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterExecOrderRequest::accountId() const noexcept
{
    return m_accountId;
}

void AsterExecOrderRequest::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterExecOrderRequest::currency() const noexcept
{
    return m_currency;
}

void AsterExecOrderRequest::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

const std::string& AsterExecOrderRequest::clientId() const noexcept
{
    return m_clientId;
}

void AsterExecOrderRequest::setClientId(const std::string& clientId)
{
    m_clientId = clientId;
}

const std::string& AsterExecOrderRequest::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterExecOrderRequest::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterExecOrderRequest::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterExecOrderRequest::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterExecOrderRequest::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterExecOrderRequest::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

bool AsterExecOrderRequest::isValid() const noexcept
{
    if (!m_execOrderRef.empty() && !Aster::isValidCtpCode(m_execOrderRef, 12))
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
    if (m_offsetFlag <= Aster::OffsetFlag::Unknown || m_offsetFlag > Aster::OffsetFlag::LocalForceClose)
    {
        return false;
    }
    if (m_hedgeFlag <= Aster::HedgeFlag::Unknown || m_hedgeFlag > Aster::HedgeFlag::HedgeSpec)
    {
        return false;
    }
    if (m_actionType <= AsterExecOrderRequest::Type::Unknown || m_actionType > AsterExecOrderRequest::Type::Abandon)
    {
        return false;
    }
    if (m_positionDirection <= Aster::PositionDirection::Unknown || m_positionDirection > Aster::PositionDirection::Short)
    {
        return false;
    }
    if (m_closeFlag <= AsterExecOrderRequest::CloseFlag::Unknown || m_closeFlag > AsterExecOrderRequest::CloseFlag::NotToClose)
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

bool AsterExecOrderRequest::isEmpty() const noexcept
{
    return m_execOrderRef.empty() && m_volume == 0 && m_businessUnit.empty() && m_offsetFlag == Aster::OffsetFlag::Unknown &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown && m_actionType == AsterExecOrderRequest::Type::Unknown &&
           m_positionDirection == Aster::PositionDirection::Unknown &&
           !m_reservePosition && m_closeFlag == AsterExecOrderRequest::CloseFlag::Unknown && m_exchangeCode.empty() &&
           m_investUnitId.empty() && m_accountId.empty() && m_currency.empty() && m_clientId.empty() &&
           m_macAddress.empty() && m_nativeInstrumentCode.empty() && m_ipAddress.empty();
}

void AsterExecOrderRequest::clear()
{
    *this = AsterExecOrderRequest();
}
