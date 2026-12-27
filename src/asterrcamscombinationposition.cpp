#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterrcamscombinationposition.h"

AsterRcamsCombinationPosition::AsterRcamsCombinationPosition()
    : m_exchangeCode()
    , m_brokerId()
    , m_investorId()
    , m_nativeInstrumentCode()
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_positionDirection(Aster::PositionDirection::Unknown)
    , m_combinationInstrumentCode()
    , m_legId(-1)
    , m_exchangeCombinationInstrumentCode()
    , m_volume(0)
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_margin(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterRcamsCombinationPosition::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterRcamsCombinationPosition::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterRcamsCombinationPosition::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterRcamsCombinationPosition::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterRcamsCombinationPosition::investorId() const noexcept
{
    return m_investorId;
}

void AsterRcamsCombinationPosition::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterRcamsCombinationPosition::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterRcamsCombinationPosition::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

Aster::HedgeFlag AsterRcamsCombinationPosition::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterRcamsCombinationPosition::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

Aster::PositionDirection AsterRcamsCombinationPosition::positionDirection() const noexcept
{
    return m_positionDirection;
}

void AsterRcamsCombinationPosition::setPositionDirection(Aster::PositionDirection positionDirection) noexcept
{
    m_positionDirection = positionDirection;
}

const std::string& AsterRcamsCombinationPosition::combinationInstrumentCode() const noexcept
{
    return m_combinationInstrumentCode;
}

void AsterRcamsCombinationPosition::setCombinationInstrumentCode(const std::string& combinationInstrumentCode)
{
    m_combinationInstrumentCode = combinationInstrumentCode;
}

int AsterRcamsCombinationPosition::legId() const noexcept
{
    return m_legId;
}

void AsterRcamsCombinationPosition::setLegId(int legId) noexcept
{
    m_legId = legId;
}

const std::string& AsterRcamsCombinationPosition::exchangeCombinationInstrumentCode() const noexcept
{
    return m_exchangeCombinationInstrumentCode;
}

void AsterRcamsCombinationPosition::setExchangeCombinationInstrumentCode(const std::string& exchangeCombinationInstrumentCode)
{
    m_exchangeCombinationInstrumentCode = exchangeCombinationInstrumentCode;
}

int AsterRcamsCombinationPosition::volume() const noexcept
{
    return m_volume;
}

void AsterRcamsCombinationPosition::setVolume(int volume) noexcept
{
    m_volume = volume;
}

double AsterRcamsCombinationPosition::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterRcamsCombinationPosition::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

double AsterRcamsCombinationPosition::margin() const noexcept
{
    return m_margin;
}

void AsterRcamsCombinationPosition::setMargin(double margin) noexcept
{
    m_margin = margin;
}

bool AsterRcamsCombinationPosition::isValid() const noexcept
{
    return Aster::isValidCtpCode(m_exchangeCode, 8) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_nativeInstrumentCode, 80) &&
           m_hedgeFlag > Aster::HedgeFlag::Unknown &&
               m_hedgeFlag <= Aster::HedgeFlag::HedgeSpec &&
           m_positionDirection > Aster::PositionDirection::Unknown &&
               m_positionDirection <= Aster::PositionDirection::Short &&
           m_combinationInstrumentCode.find_first_not_of(" \t\r\n") != std::string::npos &&
           m_legId >= 0 &&
           (m_exchangeCombinationInstrumentCode.empty() || m_exchangeCombinationInstrumentCode.find_first_not_of(" \t\r\n") != std::string::npos) &&
           m_volume >= 0 &&
           isNonNegativeOrMissing(m_exchangeMargin) &&
           std::isfinite(m_margin) && m_margin >= 0.0;
}

bool AsterRcamsCombinationPosition::isEmpty() const noexcept
{
    return m_exchangeCode.empty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_nativeInstrumentCode.empty() &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           m_positionDirection == Aster::PositionDirection::Unknown &&
           m_combinationInstrumentCode.empty() &&
           m_legId == -1 &&
           m_exchangeCombinationInstrumentCode.empty() &&
           m_volume == 0 &&
           std::isnan(m_exchangeMargin) &&
           std::isnan(m_margin);
}

void AsterRcamsCombinationPosition::clear()
{
    *this = AsterRcamsCombinationPosition();
}

bool AsterRcamsCombinationPosition::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
