#include <cmath>
#include <limits>

#include "asterorderrequest.h"

AsterOrderRequest::AsterOrderRequest()
    : m_accountId()
    , m_investUnitId()
    , m_exchangeCode()
    , m_nativeInstrumentCode()
    , m_orderRef()
    , m_currency()
    , m_clientId()
    , m_businessUnit()
    , m_direction(Aster::Direction::Unknown)
    , m_offsetFlags()
    , m_hedgeFlags()
    , m_priceType(Aster::OrderPriceType::Unknown)
    , m_limitPrice(std::numeric_limits<double>::quiet_NaN())
    , m_originalVolume(0)
    , m_timeCondition(Aster::TimeCondition::Unknown)
    , m_gtdDate()
    , m_volumeCondition(Aster::VolumeCondition::Unknown)
    , m_minVolume(0)
    , m_contingentCondition(Aster::ContingentCondition::Unknown)
    , m_stopPrice(std::numeric_limits<double>::quiet_NaN())
    , m_forceCloseReason(Aster::ForceCloseReason::Unknown)
    , m_autoSuspend(false)
    , m_userForceClose(false)
    , m_swapOrder(false)
    , m_memo()
    , m_macAddress()
    , m_ipAddress()
    , m_sessionRequestSequence(0)
{
}

const std::string& AsterOrderRequest::accountId() const noexcept
{
    return m_accountId;
}

void AsterOrderRequest::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterOrderRequest::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterOrderRequest::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterOrderRequest::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterOrderRequest::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterOrderRequest::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterOrderRequest::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterOrderRequest::orderRef() const noexcept
{
    return m_orderRef;
}

void AsterOrderRequest::setOrderRef(const std::string& orderRef)
{
    m_orderRef = orderRef;
}

const std::string& AsterOrderRequest::currency() const noexcept
{
    return m_currency;
}

void AsterOrderRequest::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

const std::string& AsterOrderRequest::clientId() const noexcept
{
    return m_clientId;
}

void AsterOrderRequest::setClientId(const std::string& clientId)
{
    m_clientId = clientId;
}

const std::string& AsterOrderRequest::businessUnit() const noexcept
{
    return m_businessUnit;
}

void AsterOrderRequest::setBusinessUnit(const std::string& businessUnit)
{
    m_businessUnit = businessUnit;
}

Aster::Direction AsterOrderRequest::direction() const noexcept
{
    return m_direction;
}

void AsterOrderRequest::setDirection(Aster::Direction direction) noexcept
{
    m_direction = direction;
}

Aster::OffsetFlag AsterOrderRequest::offsetFlag() const noexcept
{
    return m_offsetFlags.front();
}

void AsterOrderRequest::setOffsetFlag(Aster::OffsetFlag offsetFlag) noexcept
{
    m_offsetFlags.front() = offsetFlag;
}

Aster::HedgeFlag AsterOrderRequest::hedgeFlag() const noexcept
{
    return m_hedgeFlags.front();
}

void AsterOrderRequest::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlags.front() = hedgeFlag;
}

Aster::OffsetFlag AsterOrderRequest::legOffsetFlag(std::size_t index) const
{
    return m_offsetFlags.at(index);
}

Aster::HedgeFlag AsterOrderRequest::legHedgeFlag(std::size_t index) const
{
    return m_hedgeFlags.at(index);
}

void AsterOrderRequest::setLegFlags(std::size_t index, Aster::OffsetFlag offsetFlag, Aster::HedgeFlag hedgeFlag)
{
    m_offsetFlags.at(index) = offsetFlag;
    m_hedgeFlags.at(index) = hedgeFlag;
}

Aster::OrderPriceType AsterOrderRequest::priceType() const noexcept
{
    return m_priceType;
}

void AsterOrderRequest::setPriceType(Aster::OrderPriceType priceType) noexcept
{
    m_priceType = priceType;
}

double AsterOrderRequest::limitPrice() const noexcept
{
    return m_limitPrice;
}

void AsterOrderRequest::setLimitPrice(double limitPrice) noexcept
{
    m_limitPrice = limitPrice;
}

int AsterOrderRequest::originalVolume() const noexcept
{
    return m_originalVolume;
}

void AsterOrderRequest::setOriginalVolume(int originalVolume) noexcept
{
    m_originalVolume = originalVolume;
}

Aster::TimeCondition AsterOrderRequest::timeCondition() const noexcept
{
    return m_timeCondition;
}

void AsterOrderRequest::setTimeCondition(Aster::TimeCondition timeCondition) noexcept
{
    m_timeCondition = timeCondition;
}

AsterDate AsterOrderRequest::gtdDate() const noexcept
{
    return m_gtdDate;
}

void AsterOrderRequest::setGtdDate(const AsterDate& gtdDate) noexcept
{
    m_gtdDate = gtdDate;
}

Aster::VolumeCondition AsterOrderRequest::volumeCondition() const noexcept
{
    return m_volumeCondition;
}

void AsterOrderRequest::setVolumeCondition(Aster::VolumeCondition volumeCondition) noexcept
{
    m_volumeCondition = volumeCondition;
}

int AsterOrderRequest::minVolume() const noexcept
{
    return m_minVolume;
}

void AsterOrderRequest::setMinVolume(int minVolume) noexcept
{
    m_minVolume = minVolume;
}

Aster::ContingentCondition AsterOrderRequest::contingentCondition() const noexcept
{
    return m_contingentCondition;
}

void AsterOrderRequest::setContingentCondition(Aster::ContingentCondition contingentCondition) noexcept
{
    m_contingentCondition = contingentCondition;
}

double AsterOrderRequest::stopPrice() const noexcept
{
    return m_stopPrice;
}

void AsterOrderRequest::setStopPrice(double stopPrice) noexcept
{
    m_stopPrice = stopPrice;
}

Aster::ForceCloseReason AsterOrderRequest::forceCloseReason() const noexcept
{
    return m_forceCloseReason;
}

void AsterOrderRequest::setForceCloseReason(Aster::ForceCloseReason forceCloseReason) noexcept
{
    m_forceCloseReason = forceCloseReason;
}

bool AsterOrderRequest::isAutoSuspend() const noexcept
{
    return m_autoSuspend;
}

void AsterOrderRequest::setAutoSuspend(bool autoSuspend) noexcept
{
    m_autoSuspend = autoSuspend;
}

bool AsterOrderRequest::isUserForceClose() const noexcept
{
    return m_userForceClose;
}

void AsterOrderRequest::setUserForceClose(bool userForceClose) noexcept
{
    m_userForceClose = userForceClose;
}

bool AsterOrderRequest::isSwapOrder() const noexcept
{
    return m_swapOrder;
}

void AsterOrderRequest::setSwapOrder(bool swapOrder) noexcept
{
    m_swapOrder = swapOrder;
}

const std::string& AsterOrderRequest::memo() const noexcept
{
    return m_memo;
}

void AsterOrderRequest::setMemo(const std::string& memo)
{
    m_memo = memo;
}

const std::string& AsterOrderRequest::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterOrderRequest::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterOrderRequest::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterOrderRequest::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

int AsterOrderRequest::sessionRequestSequence() const noexcept
{
    return m_sessionRequestSequence;
}

void AsterOrderRequest::setSessionRequestSequence(int sessionRequestSequence) noexcept
{
    m_sessionRequestSequence = sessionRequestSequence;
}

bool AsterOrderRequest::isValid() const noexcept
{
    bool ended = false;
    for (std::size_t index = 0; index < m_offsetFlags.size(); ++index)
    {
        const Aster::OffsetFlag offset = m_offsetFlags[index];
        const Aster::HedgeFlag hedge = m_hedgeFlags[index];
        if (index > 0 && offset == Aster::OffsetFlag::Unknown && hedge == Aster::HedgeFlag::Unknown)
        {
            ended = true;
            continue;
        }
        if (ended || offset <= Aster::OffsetFlag::Unknown || offset > Aster::OffsetFlag::LocalForceClose ||
            hedge <= Aster::HedgeFlag::Unknown || hedge > Aster::HedgeFlag::HedgeSpec)
        {
            return false;
        }
    }
    if (!isValidCode(m_nativeInstrumentCode) ||
        (!m_exchangeCode.empty() && !isValidCode(m_exchangeCode)) ||
        (!m_investUnitId.empty() && !isValidCode(m_investUnitId)) ||
        m_sessionRequestSequence < 0)
    {
        return false;
    }
    if (!isValidCode(m_orderRef) || (!m_currency.empty() && !isValidCode(m_currency)) ||
        (!m_accountId.empty() && !isValidCode(m_accountId)) || (!m_clientId.empty() && !isValidCode(m_clientId)))
    {
        return false;
    }
    if (m_direction <= Aster::Direction::Unknown || m_direction > Aster::Direction::Sell ||
        m_priceType <= Aster::OrderPriceType::Unknown || m_priceType > Aster::OrderPriceType::FiveLevelPrice ||
        m_timeCondition <= Aster::TimeCondition::Unknown || m_timeCondition > Aster::TimeCondition::GFA ||
        m_volumeCondition <= Aster::VolumeCondition::Unknown || m_volumeCondition > Aster::VolumeCondition::All ||
        m_contingentCondition <= Aster::ContingentCondition::Unknown ||
        m_contingentCondition > Aster::ContingentCondition::BidPriceLesserEqualStopPrice ||
        m_forceCloseReason <= Aster::ForceCloseReason::Unknown || m_forceCloseReason > Aster::ForceCloseReason::LocalViolation)
    {
        return false;
    }
    if (m_originalVolume <= 0 || m_minVolume < 0 || m_minVolume > m_originalVolume ||
        (m_volumeCondition == Aster::VolumeCondition::Minimum && m_minVolume == 0) ||
        (m_timeCondition == Aster::TimeCondition::GTD && !m_gtdDate.isValid()))
    {
        return false;
    }
    const bool needsTrigger = m_contingentCondition != Aster::ContingentCondition::Immediately &&
                              m_contingentCondition != Aster::ContingentCondition::ParkedOrder;
    return !std::isinf(m_limitPrice) && !std::isinf(m_stopPrice) &&
           (!isLimitPrice() || m_limitPrice > 0.0) && (!needsTrigger || m_stopPrice > 0.0);
}

bool AsterOrderRequest::isEmpty() const noexcept
{
    for (std::size_t index = 0; index < m_offsetFlags.size(); ++index)
    {
        if (m_offsetFlags[index] != Aster::OffsetFlag::Unknown || m_hedgeFlags[index] != Aster::HedgeFlag::Unknown)
        {
            return false;
        }
    }
    return m_accountId.empty() &&
           m_investUnitId.empty() && m_exchangeCode.empty() && m_nativeInstrumentCode.empty() &&
           m_orderRef.empty() && m_currency.empty() && m_clientId.empty() &&
           m_businessUnit.empty() && m_direction == Aster::Direction::Unknown &&
           m_priceType == Aster::OrderPriceType::Unknown && std::isnan(m_limitPrice) &&
           m_originalVolume == 0 && m_timeCondition == Aster::TimeCondition::Unknown && m_gtdDate.isNull() &&
           m_volumeCondition == Aster::VolumeCondition::Unknown && m_minVolume == 0 &&
           m_contingentCondition == Aster::ContingentCondition::Unknown && std::isnan(m_stopPrice) &&
           m_forceCloseReason == Aster::ForceCloseReason::Unknown && !m_autoSuspend && !m_userForceClose &&
           !m_swapOrder && m_memo.empty() && m_macAddress.empty() && m_ipAddress.empty() &&
           m_sessionRequestSequence == 0;
}

bool AsterOrderRequest::isBuy() const noexcept
{
    return m_direction == Aster::Direction::Buy;
}

bool AsterOrderRequest::isSell() const noexcept
{
    return m_direction == Aster::Direction::Sell;
}

bool AsterOrderRequest::isOpen() const noexcept
{
    return m_offsetFlags.front() == Aster::OffsetFlag::Open;
}

bool AsterOrderRequest::isClose() const noexcept
{
    return m_offsetFlags.front() >= Aster::OffsetFlag::Close && m_offsetFlags.front() <= Aster::OffsetFlag::LocalForceClose;
}

bool AsterOrderRequest::isCloseToday() const noexcept
{
    return m_offsetFlags.front() == Aster::OffsetFlag::CloseToday;
}

bool AsterOrderRequest::isCloseYesterday() const noexcept
{
    return m_offsetFlags.front() == Aster::OffsetFlag::CloseYesterday;
}

bool AsterOrderRequest::isLimitPrice() const noexcept
{
    return m_priceType == Aster::OrderPriceType::LimitPrice;
}

bool AsterOrderRequest::isMarketPrice() const noexcept
{
    return m_priceType == Aster::OrderPriceType::AnyPrice;
}

void AsterOrderRequest::clear()
{
    *this = AsterOrderRequest();
}

bool AsterOrderRequest::isValidCode(const std::string& code) noexcept
{
    for (const unsigned char character : code)
    {
        if (character <= 0x20 || character == 0x7f)
        {
            return false;
        }
    }
    return !code.empty();
}
