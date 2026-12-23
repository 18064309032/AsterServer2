#include <cmath>
#include <limits>

#include "asterorder.h"

AsterOrder::AsterOrder()
    : m_brokerId()
    , m_investorId()
    , m_userId()
    , m_accountId()
    , m_investUnitId()
    , m_exchangeCode()
    , m_instrumentCode()
    , m_orderRef()
    , m_orderLocalId()
    , m_orderSysId()
    , m_frontId(0)
    , m_sessionId(0)
    , m_requestId(0)
    , m_direction(Aster::Direction::Unknown)
    , m_offsetFlag(Aster::OffsetFlag::Unknown)
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_priceType(Aster::OrderPriceType::Unknown)
    , m_limitPrice(std::numeric_limits<double>::quiet_NaN())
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
    , m_originalVolume(0)
    , m_tradedVolume(0)
    , m_remainingVolume(0)
    , m_status(Aster::OrderStatus::Unknown)
    , m_submitStatus(Aster::OrderSubmitStatus::Unknown)
    , m_source(Aster::OrderSource::Unknown)
    , m_type(Aster::OrderType::Unknown)
    , m_sequence(0)
    , m_statusMessage()
    , m_memo()
    , m_tradingDate()
    , m_insertTime()
    , m_activeTime()
    , m_suspendTime()
    , m_updateTime()
    , m_cancelTime()
{
}

const std::string& AsterOrder::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterOrder::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterOrder::investorId() const noexcept
{
    return m_investorId;
}

void AsterOrder::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterOrder::userId() const noexcept
{
    return m_userId;
}

void AsterOrder::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::string& AsterOrder::accountId() const noexcept
{
    return m_accountId;
}

void AsterOrder::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterOrder::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterOrder::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterOrder::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterOrder::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterOrder::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterOrder::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterOrder::orderRef() const noexcept
{
    return m_orderRef;
}

void AsterOrder::setOrderRef(const std::string& orderRef)
{
    m_orderRef = orderRef;
}

const std::string& AsterOrder::orderLocalId() const noexcept
{
    return m_orderLocalId;
}

void AsterOrder::setOrderLocalId(const std::string& orderLocalId)
{
    m_orderLocalId = orderLocalId;
}

const std::string& AsterOrder::orderSysId() const noexcept
{
    return m_orderSysId;
}

void AsterOrder::setOrderSysId(const std::string& orderSysId)
{
    m_orderSysId = orderSysId;
}

int AsterOrder::frontId() const noexcept
{
    return m_frontId;
}

void AsterOrder::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterOrder::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterOrder::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

int AsterOrder::requestId() const noexcept
{
    return m_requestId;
}

void AsterOrder::setRequestId(int requestId) noexcept
{
    m_requestId = requestId;
}

Aster::Direction AsterOrder::direction() const noexcept
{
    return m_direction;
}

void AsterOrder::setDirection(Aster::Direction direction) noexcept
{
    m_direction = direction;
}

Aster::OffsetFlag AsterOrder::offsetFlag() const noexcept
{
    return m_offsetFlag;
}

void AsterOrder::setOffsetFlag(Aster::OffsetFlag offsetFlag) noexcept
{
    m_offsetFlag = offsetFlag;
}

Aster::HedgeFlag AsterOrder::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterOrder::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

Aster::OrderPriceType AsterOrder::priceType() const noexcept
{
    return m_priceType;
}

void AsterOrder::setPriceType(Aster::OrderPriceType priceType) noexcept
{
    m_priceType = priceType;
}

double AsterOrder::limitPrice() const noexcept
{
    return m_limitPrice;
}

void AsterOrder::setLimitPrice(double limitPrice) noexcept
{
    m_limitPrice = limitPrice;
}

Aster::TimeCondition AsterOrder::timeCondition() const noexcept
{
    return m_timeCondition;
}

void AsterOrder::setTimeCondition(Aster::TimeCondition timeCondition) noexcept
{
    m_timeCondition = timeCondition;
}

AsterDate AsterOrder::gtdDate() const noexcept
{
    return m_gtdDate;
}

void AsterOrder::setGtdDate(const AsterDate& gtdDate) noexcept
{
    m_gtdDate = gtdDate;
}

Aster::VolumeCondition AsterOrder::volumeCondition() const noexcept
{
    return m_volumeCondition;
}

void AsterOrder::setVolumeCondition(Aster::VolumeCondition volumeCondition) noexcept
{
    m_volumeCondition = volumeCondition;
}

int AsterOrder::minVolume() const noexcept
{
    return m_minVolume;
}

void AsterOrder::setMinVolume(int minVolume) noexcept
{
    m_minVolume = minVolume;
}

Aster::ContingentCondition AsterOrder::contingentCondition() const noexcept
{
    return m_contingentCondition;
}

void AsterOrder::setContingentCondition(Aster::ContingentCondition contingentCondition) noexcept
{
    m_contingentCondition = contingentCondition;
}

double AsterOrder::stopPrice() const noexcept
{
    return m_stopPrice;
}

void AsterOrder::setStopPrice(double stopPrice) noexcept
{
    m_stopPrice = stopPrice;
}

Aster::ForceCloseReason AsterOrder::forceCloseReason() const noexcept
{
    return m_forceCloseReason;
}

void AsterOrder::setForceCloseReason(Aster::ForceCloseReason forceCloseReason) noexcept
{
    m_forceCloseReason = forceCloseReason;
}

bool AsterOrder::isAutoSuspend() const noexcept
{
    return m_autoSuspend;
}

void AsterOrder::setAutoSuspend(bool autoSuspend) noexcept
{
    m_autoSuspend = autoSuspend;
}

bool AsterOrder::isUserForceClose() const noexcept
{
    return m_userForceClose;
}

void AsterOrder::setUserForceClose(bool userForceClose) noexcept
{
    m_userForceClose = userForceClose;
}

bool AsterOrder::isSwapOrder() const noexcept
{
    return m_swapOrder;
}

void AsterOrder::setSwapOrder(bool swapOrder) noexcept
{
    m_swapOrder = swapOrder;
}

int AsterOrder::originalVolume() const noexcept
{
    return m_originalVolume;
}

void AsterOrder::setOriginalVolume(int originalVolume) noexcept
{
    m_originalVolume = originalVolume;
}

int AsterOrder::tradedVolume() const noexcept
{
    return m_tradedVolume;
}

void AsterOrder::setTradedVolume(int tradedVolume) noexcept
{
    m_tradedVolume = tradedVolume;
}

int AsterOrder::remainingVolume() const noexcept
{
    return m_remainingVolume;
}

void AsterOrder::setRemainingVolume(int remainingVolume) noexcept
{
    m_remainingVolume = remainingVolume;
}

Aster::OrderStatus AsterOrder::status() const noexcept
{
    return m_status;
}

void AsterOrder::setStatus(Aster::OrderStatus status) noexcept
{
    m_status = status;
}

Aster::OrderSubmitStatus AsterOrder::submitStatus() const noexcept
{
    return m_submitStatus;
}

void AsterOrder::setSubmitStatus(Aster::OrderSubmitStatus submitStatus) noexcept
{
    m_submitStatus = submitStatus;
}

Aster::OrderSource AsterOrder::source() const noexcept
{
    return m_source;
}

void AsterOrder::setSource(Aster::OrderSource source) noexcept
{
    m_source = source;
}

Aster::OrderType AsterOrder::type() const noexcept
{
    return m_type;
}

void AsterOrder::setType(Aster::OrderType type) noexcept
{
    m_type = type;
}

int AsterOrder::sequence() const noexcept
{
    return m_sequence;
}

void AsterOrder::setSequence(int sequence) noexcept
{
    m_sequence = sequence;
}

const std::string& AsterOrder::statusMessage() const noexcept
{
    return m_statusMessage;
}

void AsterOrder::setStatusMessage(const std::string& statusMessage)
{
    m_statusMessage = statusMessage;
}

const std::string& AsterOrder::memo() const noexcept
{
    return m_memo;
}

void AsterOrder::setMemo(const std::string& memo)
{
    m_memo = memo;
}

AsterDate AsterOrder::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterOrder::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

AsterDateTime AsterOrder::insertTime() const
{
    return m_insertTime;
}

void AsterOrder::setInsertTime(const AsterDateTime& insertTime)
{
    m_insertTime = insertTime;
}

AsterDateTime AsterOrder::activeTime() const
{
    return m_activeTime;
}

void AsterOrder::setActiveTime(const AsterDateTime& activeTime)
{
    m_activeTime = activeTime;
}

AsterDateTime AsterOrder::suspendTime() const
{
    return m_suspendTime;
}

void AsterOrder::setSuspendTime(const AsterDateTime& suspendTime)
{
    m_suspendTime = suspendTime;
}

AsterDateTime AsterOrder::updateTime() const
{
    return m_updateTime;
}

void AsterOrder::setUpdateTime(const AsterDateTime& updateTime)
{
    m_updateTime = updateTime;
}

AsterDateTime AsterOrder::cancelTime() const
{
    return m_cancelTime;
}

void AsterOrder::setCancelTime(const AsterDateTime& cancelTime)
{
    m_cancelTime = cancelTime;
}

bool AsterOrder::isValid() const noexcept
{
    if (!hasText(m_brokerId) || !hasText(m_investorId) || !hasText(m_instrumentCode) || !m_tradingDate.isValid() ||
        (!hasText(m_orderRef) && !hasText(m_orderLocalId) && !(hasText(m_exchangeCode) && hasText(m_orderSysId))))
    {
        return false;
    }
    for (const unsigned char character : m_instrumentCode)
    {
        if (character <= 0x20 || character == 0x7f)
        {
            return false;
        }
    }
    if (m_direction <= Aster::Direction::Unknown || m_direction > Aster::Direction::Sell ||
        m_offsetFlag <= Aster::OffsetFlag::Unknown || m_offsetFlag > Aster::OffsetFlag::LocalForceClose ||
        m_hedgeFlag <= Aster::HedgeFlag::Unknown || m_hedgeFlag > Aster::HedgeFlag::MarketMaker ||
        m_priceType <= Aster::OrderPriceType::Unknown || m_priceType > Aster::OrderPriceType::FiveLevelPrice ||
        m_timeCondition <= Aster::TimeCondition::Unknown || m_timeCondition > Aster::TimeCondition::GFA ||
        m_volumeCondition <= Aster::VolumeCondition::Unknown || m_volumeCondition > Aster::VolumeCondition::All ||
        m_contingentCondition < Aster::ContingentCondition::Unknown || m_contingentCondition > Aster::ContingentCondition::BidPriceLesserEqualStopPrice ||
        m_forceCloseReason < Aster::ForceCloseReason::Unknown || m_forceCloseReason > Aster::ForceCloseReason::LocalViolation ||
        m_status < Aster::OrderStatus::Unknown || m_status > Aster::OrderStatus::Touched ||
        m_submitStatus < Aster::OrderSubmitStatus::Unknown || m_submitStatus > Aster::OrderSubmitStatus::ModifyRejected ||
        m_source < Aster::OrderSource::Unknown || m_source > Aster::OrderSource::Administrator ||
        m_type < Aster::OrderType::Unknown || m_type > Aster::OrderType::DeriveFromEfpTrade ||
        (m_status == Aster::OrderStatus::Unknown && m_submitStatus == Aster::OrderSubmitStatus::Unknown))
    {
        return false;
    }
    if (m_originalVolume <= 0 || m_tradedVolume < 0 || m_tradedVolume > m_originalVolume ||
        m_remainingVolume < 0 || m_remainingVolume > m_originalVolume - m_tradedVolume ||
        m_minVolume < 0 || m_minVolume > m_originalVolume ||
        (m_volumeCondition == Aster::VolumeCondition::Minimum && m_minVolume == 0) ||
        (m_timeCondition == Aster::TimeCondition::GTD && !m_gtdDate.isValid()))
    {
        return false;
    }
    const bool needsTrigger = m_contingentCondition != Aster::ContingentCondition::Unknown &&
                              m_contingentCondition != Aster::ContingentCondition::Immediately &&
                              m_contingentCondition != Aster::ContingentCondition::ParkedOrder;
    if (std::isinf(m_limitPrice) || std::isinf(m_stopPrice) || (isLimitPrice() && !(m_limitPrice > 0.0)) ||
        (needsTrigger && !(m_stopPrice > 0.0)))
    {
        return false;
    }
    if (isRejected())
    {
        return m_tradedVolume == 0 && (m_status == Aster::OrderStatus::Canceled ||
                                        m_status == Aster::OrderStatus::Unknown ||
                                        m_status == Aster::OrderStatus::NoTradeNotQueueing);
    }
    switch (m_status)
    {
    case Aster::OrderStatus::AllTraded:
        return m_tradedVolume == m_originalVolume;
    case Aster::OrderStatus::PartTradedQueueing:
        return m_tradedVolume > 0 && m_remainingVolume == m_originalVolume - m_tradedVolume &&
               m_remainingVolume > 0;
    case Aster::OrderStatus::PartTradedNotQueueing:
        return m_tradedVolume > 0 && m_tradedVolume < m_originalVolume;
    case Aster::OrderStatus::NoTradeQueueing:
        return m_tradedVolume == 0 && m_remainingVolume == m_originalVolume;
    case Aster::OrderStatus::NoTradeNotQueueing:
    case Aster::OrderStatus::NotTouched:
        return m_tradedVolume == 0;
    case Aster::OrderStatus::Canceled:
        return m_tradedVolume < m_originalVolume;
    default:
        return true;
    }
}

bool AsterOrder::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_investorId.empty() && m_userId.empty() && m_accountId.empty() &&
           m_investUnitId.empty() && m_exchangeCode.empty() && m_instrumentCode.empty() &&
           m_orderRef.empty() && m_orderLocalId.empty() && m_orderSysId.empty() && m_frontId == 0 &&
           m_sessionId == 0 && m_requestId == 0 && m_direction == Aster::Direction::Unknown &&
           m_offsetFlag == Aster::OffsetFlag::Unknown && m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           m_priceType == Aster::OrderPriceType::Unknown && std::isnan(m_limitPrice) &&
           m_timeCondition == Aster::TimeCondition::Unknown && m_gtdDate.isNull() &&
           m_volumeCondition == Aster::VolumeCondition::Unknown && m_minVolume == 0 &&
           m_contingentCondition == Aster::ContingentCondition::Unknown && std::isnan(m_stopPrice) &&
           m_forceCloseReason == Aster::ForceCloseReason::Unknown && !m_autoSuspend && !m_userForceClose &&
           !m_swapOrder && m_originalVolume == 0 && m_tradedVolume == 0 && m_remainingVolume == 0 &&
           m_status == Aster::OrderStatus::Unknown && m_submitStatus == Aster::OrderSubmitStatus::Unknown &&
           m_source == Aster::OrderSource::Unknown && m_type == Aster::OrderType::Unknown &&
           m_sequence == 0 && m_statusMessage.empty() && m_memo.empty() && m_tradingDate.isNull() &&
           m_insertTime.isNull() && m_activeTime.isNull() && m_suspendTime.isNull() &&
           m_updateTime.isNull() && m_cancelTime.isNull();
}

bool AsterOrder::isBuy() const noexcept
{
    return m_direction == Aster::Direction::Buy;
}

bool AsterOrder::isSell() const noexcept
{
    return m_direction == Aster::Direction::Sell;
}

bool AsterOrder::isOpen() const noexcept
{
    return m_offsetFlag == Aster::OffsetFlag::Open;
}

bool AsterOrder::isClose() const noexcept
{
    return m_offsetFlag >= Aster::OffsetFlag::Close && m_offsetFlag <= Aster::OffsetFlag::LocalForceClose;
}

bool AsterOrder::isCloseToday() const noexcept
{
    return m_offsetFlag == Aster::OffsetFlag::CloseToday;
}

bool AsterOrder::isCloseYesterday() const noexcept
{
    return m_offsetFlag == Aster::OffsetFlag::CloseYesterday;
}

bool AsterOrder::isLimitPrice() const noexcept
{
    return m_priceType == Aster::OrderPriceType::LimitPrice;
}

bool AsterOrder::isMarketPrice() const noexcept
{
    return m_priceType == Aster::OrderPriceType::AnyPrice;
}

bool AsterOrder::isActive() const noexcept
{
    return !isRejected() && (m_status == Aster::OrderStatus::NoTradeQueueing ||
                             m_status == Aster::OrderStatus::PartTradedQueueing ||
                             m_status == Aster::OrderStatus::NotTouched || m_status == Aster::OrderStatus::Touched);
}

bool AsterOrder::isCompleted() const noexcept
{
    return isRejected() || isAllTraded() || isCanceled() ||
           m_status == Aster::OrderStatus::PartTradedNotQueueing ||
           m_status == Aster::OrderStatus::NoTradeNotQueueing;
}

bool AsterOrder::isAllTraded() const noexcept
{
    return m_status == Aster::OrderStatus::AllTraded;
}

bool AsterOrder::isPartiallyTraded() const noexcept
{
    return m_status == Aster::OrderStatus::PartTradedQueueing ||
           m_status == Aster::OrderStatus::PartTradedNotQueueing;
}

bool AsterOrder::isCanceled() const noexcept
{
    return m_status == Aster::OrderStatus::Canceled && !isRejected();
}

bool AsterOrder::isRejected() const noexcept
{
    return m_submitStatus == Aster::OrderSubmitStatus::InsertRejected;
}

bool AsterOrder::isCancelable() const noexcept
{
    if (!isValid() || !isActive() || m_remainingVolume == 0 ||
        m_submitStatus == Aster::OrderSubmitStatus::InsertSubmitted ||
        m_submitStatus == Aster::OrderSubmitStatus::CancelSubmitted ||
        m_submitStatus == Aster::OrderSubmitStatus::ModifySubmitted)
    {
        return false;
    }
    return (hasText(m_exchangeCode) && hasText(m_orderSysId)) ||
           (m_frontId != 0 && m_sessionId != 0 && hasText(m_orderRef));
}

void AsterOrder::clear()
{
    *this = AsterOrder();
}

bool AsterOrder::hasText(const std::string& text) noexcept
{
    return text.find_first_not_of(" \t\n\r\f\v") != std::string::npos && text.find('\0') == std::string::npos;
}
