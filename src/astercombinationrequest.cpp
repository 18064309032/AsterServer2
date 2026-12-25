#include "asterctpfields.h"

#include "astercombinationrequest.h"

AsterCombinationRequest::AsterCombinationRequest()
    : m_combActionRef()
    , m_direction(Aster::Direction::Unknown)
    , m_volume(0)
    , m_combDirection(AsterCombinationRequest::Direction::Unknown)
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_exchangeCode()
    , m_macAddress()
    , m_investUnitId()
    , m_frontId(0)
    , m_sessionId(0)
    , m_nativeInstrumentCode()
    , m_ipAddress()
{
}

AsterCombinationRequest::AsterCombinationRequest(
    const std::string& nativeInstrumentCode,
    int volume,
    AsterCombinationRequest::Direction combDirection)
    : AsterCombinationRequest()
{
    setNativeInstrumentCode(nativeInstrumentCode);
    setVolume(volume);
    setCombDirection(combDirection);
}

const std::string& AsterCombinationRequest::combActionRef() const noexcept
{
    return m_combActionRef;
}

void AsterCombinationRequest::setCombActionRef(const std::string& combActionRef)
{
    m_combActionRef = combActionRef;
}

Aster::Direction AsterCombinationRequest::direction() const noexcept
{
    return m_direction;
}

void AsterCombinationRequest::setDirection(Aster::Direction direction) noexcept
{
    m_direction = direction;
}

int AsterCombinationRequest::volume() const noexcept
{
    return m_volume;
}

void AsterCombinationRequest::setVolume(int volume) noexcept
{
    m_volume = volume;
}

AsterCombinationRequest::Direction AsterCombinationRequest::combDirection() const noexcept
{
    return m_combDirection;
}

void AsterCombinationRequest::setCombDirection(AsterCombinationRequest::Direction combDirection) noexcept
{
    m_combDirection = combDirection;
}

Aster::HedgeFlag AsterCombinationRequest::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterCombinationRequest::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

const std::string& AsterCombinationRequest::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterCombinationRequest::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterCombinationRequest::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterCombinationRequest::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterCombinationRequest::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterCombinationRequest::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

int AsterCombinationRequest::frontId() const noexcept
{
    return m_frontId;
}

void AsterCombinationRequest::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterCombinationRequest::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterCombinationRequest::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

const std::string& AsterCombinationRequest::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterCombinationRequest::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterCombinationRequest::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterCombinationRequest::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

bool AsterCombinationRequest::isValid() const noexcept
{
    if (!m_combActionRef.empty() && !Aster::isValidCtpCode(m_combActionRef, 12))
    {
        return false;
    }
    if (m_direction <= Aster::Direction::Unknown || m_direction > Aster::Direction::Sell)
    {
        return false;
    }
    if (m_volume <= 0)
    {
        return false;
    }
    if (m_combDirection <= AsterCombinationRequest::Direction::Unknown || m_combDirection > AsterCombinationRequest::Direction::DeleteCombination)
    {
        return false;
    }
    if (m_hedgeFlag <= Aster::HedgeFlag::Unknown || m_hedgeFlag > Aster::HedgeFlag::HedgeSpec)
    {
        return false;
    }
    if (!m_exchangeCode.empty() && !Aster::isValidCtpCode(m_exchangeCode, 8))
    {
        return false;
    }
    if (!m_macAddress.empty() && !Aster::isValidCtpCode(m_macAddress, 20))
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
    if (!m_ipAddress.empty() && !Aster::isValidCtpCode(m_ipAddress, 32))
    {
        return false;
    }
    if ((m_frontId == 0) != (m_sessionId == 0))
    {
        return false;
    }
    return true;
}

bool AsterCombinationRequest::isEmpty() const noexcept
{
    return m_combActionRef.empty() && m_direction == Aster::Direction::Unknown && m_volume == 0 &&
           m_combDirection == AsterCombinationRequest::Direction::Unknown && m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           m_exchangeCode.empty() && m_macAddress.empty() && m_investUnitId.empty() && m_frontId == 0 &&
           m_sessionId == 0 && m_nativeInstrumentCode.empty() && m_ipAddress.empty();
}

void AsterCombinationRequest::clear()
{
    *this = AsterCombinationRequest();
}
