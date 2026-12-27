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
    , m_nativeInstrumentCode()
    , m_orderRef()
    , m_orderLocalId()
    , m_orderSysId()
    , m_frontId(0)
    , m_sessionId(0)
    , m_requestId(0)
    , m_direction(Aster::Direction::Unknown)
    , m_offsetFlags()
    , m_hedgeFlags()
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
    , m_status(AsterOrder::Status::Unknown)
    , m_submitStatus(AsterOrder::SubmitStatus::Unknown)
    , m_source(AsterOrder::Source::Unknown)
    , m_type(AsterOrder::Type::Unknown)
    , m_sequence(0)
    , m_brokerOrderSequence(0)
    , m_settlementId(0)
    , m_sessionRequestSequence(0)
    , m_notifySequence(0)
    , m_statusMessage()
    , m_memo()
    , m_tradingDate()
    , m_insertTime()
    , m_activeTime()
    , m_suspendTime()
    , m_updateTime()
    , m_cancelTime()
    , m_exchangeInstrumentCode()
    , m_clientId()
    , m_businessUnit()
    , m_participantId()
    , m_clearingParticipantId()
    , m_traderId()
    , m_currency()
    , m_relativeOrderSysId()
    , m_zceTotalTradedVolume(0)
    , m_activeTraderId()
    , m_activeUserId()
    , m_branchId()
    , m_userProductInfo()
    , m_installId(0)
    , m_macAddress()
    , m_ipAddress()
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

const std::string& AsterOrder::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterOrder::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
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
    return m_offsetFlags.front();
}

void AsterOrder::setOffsetFlag(Aster::OffsetFlag offsetFlag) noexcept
{
    m_offsetFlags.front() = offsetFlag;
}

Aster::HedgeFlag AsterOrder::hedgeFlag() const noexcept
{
    return m_hedgeFlags.front();
}

void AsterOrder::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlags.front() = hedgeFlag;
}

Aster::OffsetFlag AsterOrder::legOffsetFlag(std::size_t index) const
{
    return m_offsetFlags.at(index);
}

Aster::HedgeFlag AsterOrder::legHedgeFlag(std::size_t index) const
{
    return m_hedgeFlags.at(index);
}

void AsterOrder::setLegFlags(std::size_t index, Aster::OffsetFlag offsetFlag, Aster::HedgeFlag hedgeFlag)
{
    m_offsetFlags.at(index) = offsetFlag;
    m_hedgeFlags.at(index) = hedgeFlag;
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

AsterOrder::Status AsterOrder::status() const noexcept
{
    return m_status;
}

void AsterOrder::setStatus(AsterOrder::Status status) noexcept
{
    m_status = status;
}

AsterOrder::SubmitStatus AsterOrder::submitStatus() const noexcept
{
    return m_submitStatus;
}

void AsterOrder::setSubmitStatus(AsterOrder::SubmitStatus submitStatus) noexcept
{
    m_submitStatus = submitStatus;
}

AsterOrder::Source AsterOrder::source() const noexcept
{
    return m_source;
}

void AsterOrder::setSource(AsterOrder::Source source) noexcept
{
    m_source = source;
}

AsterOrder::Type AsterOrder::type() const noexcept
{
    return m_type;
}

void AsterOrder::setType(AsterOrder::Type type) noexcept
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

int AsterOrder::brokerOrderSequence() const noexcept
{
    return m_brokerOrderSequence;
}

void AsterOrder::setBrokerOrderSequence(int brokerOrderSequence) noexcept
{
    m_brokerOrderSequence = brokerOrderSequence;
}

int AsterOrder::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterOrder::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

int AsterOrder::sessionRequestSequence() const noexcept
{
    return m_sessionRequestSequence;
}

void AsterOrder::setSessionRequestSequence(int sessionRequestSequence) noexcept
{
    m_sessionRequestSequence = sessionRequestSequence;
}

int AsterOrder::notifySequence() const noexcept
{
    return m_notifySequence;
}

void AsterOrder::setNotifySequence(int notifySequence) noexcept
{
    m_notifySequence = notifySequence;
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

const std::string& AsterOrder::exchangeInstrumentCode() const noexcept
{
    return m_exchangeInstrumentCode;
}

void AsterOrder::setExchangeInstrumentCode(const std::string& exchangeInstrumentCode)
{
    m_exchangeInstrumentCode = exchangeInstrumentCode;
}

const std::string& AsterOrder::clientId() const noexcept
{
    return m_clientId;
}

void AsterOrder::setClientId(const std::string& clientId)
{
    m_clientId = clientId;
}

const std::string& AsterOrder::businessUnit() const noexcept
{
    return m_businessUnit;
}

void AsterOrder::setBusinessUnit(const std::string& businessUnit)
{
    m_businessUnit = businessUnit;
}

const std::string& AsterOrder::participantId() const noexcept
{
    return m_participantId;
}

void AsterOrder::setParticipantId(const std::string& participantId)
{
    m_participantId = participantId;
}

const std::string& AsterOrder::clearingParticipantId() const noexcept
{
    return m_clearingParticipantId;
}

void AsterOrder::setClearingParticipantId(const std::string& clearingParticipantId)
{
    m_clearingParticipantId = clearingParticipantId;
}

const std::string& AsterOrder::traderId() const noexcept
{
    return m_traderId;
}

void AsterOrder::setTraderId(const std::string& traderId)
{
    m_traderId = traderId;
}

const std::string& AsterOrder::currency() const noexcept
{
    return m_currency;
}

void AsterOrder::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

const std::string& AsterOrder::relativeOrderSysId() const noexcept
{
    return m_relativeOrderSysId;
}

void AsterOrder::setRelativeOrderSysId(const std::string& relativeOrderSysId)
{
    m_relativeOrderSysId = relativeOrderSysId;
}

int AsterOrder::zceTotalTradedVolume() const noexcept
{
    return m_zceTotalTradedVolume;
}

void AsterOrder::setZceTotalTradedVolume(int zceTotalTradedVolume) noexcept
{
    m_zceTotalTradedVolume = zceTotalTradedVolume;
}

const std::string& AsterOrder::activeTraderId() const noexcept
{
    return m_activeTraderId;
}

void AsterOrder::setActiveTraderId(const std::string& activeTraderId)
{
    m_activeTraderId = activeTraderId;
}

const std::string& AsterOrder::activeUserId() const noexcept
{
    return m_activeUserId;
}

void AsterOrder::setActiveUserId(const std::string& activeUserId)
{
    m_activeUserId = activeUserId;
}

const std::string& AsterOrder::branchId() const noexcept
{
    return m_branchId;
}

void AsterOrder::setBranchId(const std::string& branchId)
{
    m_branchId = branchId;
}

const std::string& AsterOrder::userProductInfo() const noexcept
{
    return m_userProductInfo;
}

void AsterOrder::setUserProductInfo(const std::string& userProductInfo)
{
    m_userProductInfo = userProductInfo;
}

int AsterOrder::installId() const noexcept
{
    return m_installId;
}

void AsterOrder::setInstallId(int installId) noexcept
{
    m_installId = installId;
}

const std::string& AsterOrder::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterOrder::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterOrder::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterOrder::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

bool AsterOrder::isValid() const noexcept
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
    if (m_zceTotalTradedVolume < 0 ||
        m_installId < 0)
    {
        return false;
    }
    if (!hasText(m_brokerId) || !hasText(m_investorId) || !isValidCode(m_instrumentCode) ||
        (!m_nativeInstrumentCode.empty() && !isValidCode(m_nativeInstrumentCode)) || !m_tradingDate.isValid() ||
        m_brokerOrderSequence < 0 || m_settlementId < 0 || m_sessionRequestSequence < 0 || m_notifySequence < 0 ||
        (!hasText(m_orderRef) && !hasText(m_orderLocalId) && !(hasText(m_exchangeCode) && hasText(m_orderSysId))))
    {
        return false;
    }
    if (m_direction <= Aster::Direction::Unknown || m_direction > Aster::Direction::Sell ||
        m_priceType <= Aster::OrderPriceType::Unknown || m_priceType > Aster::OrderPriceType::FiveLevelPrice ||
        m_timeCondition <= Aster::TimeCondition::Unknown || m_timeCondition > Aster::TimeCondition::GFA ||
        m_volumeCondition <= Aster::VolumeCondition::Unknown || m_volumeCondition > Aster::VolumeCondition::All ||
        m_contingentCondition < Aster::ContingentCondition::Unknown || m_contingentCondition > Aster::ContingentCondition::BidPriceLesserEqualStopPrice ||
        m_forceCloseReason < Aster::ForceCloseReason::Unknown || m_forceCloseReason > Aster::ForceCloseReason::LocalViolation ||
        m_status < AsterOrder::Status::Unknown || m_status > AsterOrder::Status::Touched ||
        m_submitStatus < AsterOrder::SubmitStatus::Unknown || m_submitStatus > AsterOrder::SubmitStatus::ModifyRejected ||
        m_source < AsterOrder::Source::Unknown || m_source > AsterOrder::Source::Administrator ||
        m_type < AsterOrder::Type::Unknown || m_type > AsterOrder::Type::DeriveFromEfpTrade ||
        (m_status == AsterOrder::Status::Unknown && m_submitStatus == AsterOrder::SubmitStatus::Unknown))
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
        return m_tradedVolume == 0 && (m_status == AsterOrder::Status::Canceled ||
                                        m_status == AsterOrder::Status::Unknown ||
                                        m_status == AsterOrder::Status::NoTradeNotQueueing);
    }
    switch (m_status)
    {
    case AsterOrder::Status::AllTraded:
        return m_tradedVolume == m_originalVolume;
    case AsterOrder::Status::PartTradedQueueing:
        return m_tradedVolume > 0 && m_remainingVolume == m_originalVolume - m_tradedVolume &&
               m_remainingVolume > 0;
    case AsterOrder::Status::PartTradedNotQueueing:
        return m_tradedVolume > 0 && m_tradedVolume < m_originalVolume;
    case AsterOrder::Status::NoTradeQueueing:
        return m_tradedVolume == 0 && m_remainingVolume == m_originalVolume;
    case AsterOrder::Status::NoTradeNotQueueing:
    case AsterOrder::Status::NotTouched:
        return m_tradedVolume == 0;
    case AsterOrder::Status::Canceled:
        return m_tradedVolume < m_originalVolume;
    default:
        return true;
    }
}

bool AsterOrder::isEmpty() const noexcept
{
    for (std::size_t index = 0; index < m_offsetFlags.size(); ++index)
    {
        if (m_offsetFlags[index] != Aster::OffsetFlag::Unknown || m_hedgeFlags[index] != Aster::HedgeFlag::Unknown)
        {
            return false;
        }
    }
    return m_brokerId.empty() && m_investorId.empty() && m_userId.empty() && m_accountId.empty() &&
           m_investUnitId.empty() && m_exchangeCode.empty() && m_instrumentCode.empty() && m_nativeInstrumentCode.empty() &&
           m_orderRef.empty() && m_orderLocalId.empty() && m_orderSysId.empty() && m_frontId == 0 &&
           m_sessionId == 0 && m_requestId == 0 && m_direction == Aster::Direction::Unknown &&
           m_priceType == Aster::OrderPriceType::Unknown && std::isnan(m_limitPrice) &&
           m_timeCondition == Aster::TimeCondition::Unknown && m_gtdDate.isNull() &&
           m_volumeCondition == Aster::VolumeCondition::Unknown && m_minVolume == 0 &&
           m_contingentCondition == Aster::ContingentCondition::Unknown && std::isnan(m_stopPrice) &&
           m_forceCloseReason == Aster::ForceCloseReason::Unknown && !m_autoSuspend && !m_userForceClose &&
           !m_swapOrder && m_originalVolume == 0 && m_tradedVolume == 0 && m_remainingVolume == 0 &&
           m_status == AsterOrder::Status::Unknown && m_submitStatus == AsterOrder::SubmitStatus::Unknown &&
           m_source == AsterOrder::Source::Unknown && m_type == AsterOrder::Type::Unknown &&
           m_sequence == 0 && m_brokerOrderSequence == 0 && m_settlementId == 0 &&
           m_sessionRequestSequence == 0 && m_notifySequence == 0 &&
           m_statusMessage.empty() && m_memo.empty() && m_tradingDate.isNull() &&
           m_insertTime.isNull() && m_activeTime.isNull() && m_suspendTime.isNull() &&
           m_updateTime.isNull() && m_cancelTime.isNull() &&
           m_exchangeInstrumentCode.empty() &&
           m_clientId.empty() &&
           m_businessUnit.empty() &&
           m_participantId.empty() &&
           m_clearingParticipantId.empty() &&
           m_traderId.empty() &&
           m_currency.empty() &&
           m_relativeOrderSysId.empty() &&
           m_zceTotalTradedVolume == 0 &&
           m_activeTraderId.empty() &&
           m_activeUserId.empty() &&
           m_branchId.empty() &&
           m_userProductInfo.empty() &&
           m_installId == 0 &&
           m_macAddress.empty() &&
           m_ipAddress.empty();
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
    return m_offsetFlags.front() == Aster::OffsetFlag::Open;
}

bool AsterOrder::isClose() const noexcept
{
    return m_offsetFlags.front() >= Aster::OffsetFlag::Close && m_offsetFlags.front() <= Aster::OffsetFlag::LocalForceClose;
}

bool AsterOrder::isCloseToday() const noexcept
{
    return m_offsetFlags.front() == Aster::OffsetFlag::CloseToday;
}

bool AsterOrder::isCloseYesterday() const noexcept
{
    return m_offsetFlags.front() == Aster::OffsetFlag::CloseYesterday;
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
    return !isRejected() && (m_status == AsterOrder::Status::NoTradeQueueing ||
                             m_status == AsterOrder::Status::PartTradedQueueing ||
                             m_status == AsterOrder::Status::NotTouched || m_status == AsterOrder::Status::Touched);
}

bool AsterOrder::isCompleted() const noexcept
{
    return isRejected() || isAllTraded() || isCanceled() ||
           m_status == AsterOrder::Status::PartTradedNotQueueing ||
           m_status == AsterOrder::Status::NoTradeNotQueueing;
}

bool AsterOrder::isAllTraded() const noexcept
{
    return m_status == AsterOrder::Status::AllTraded;
}

bool AsterOrder::isPartiallyTraded() const noexcept
{
    return m_status == AsterOrder::Status::PartTradedQueueing ||
           m_status == AsterOrder::Status::PartTradedNotQueueing;
}

bool AsterOrder::isCanceled() const noexcept
{
    return m_status == AsterOrder::Status::Canceled && !isRejected();
}

bool AsterOrder::isRejected() const noexcept
{
    return m_submitStatus == AsterOrder::SubmitStatus::InsertRejected;
}

bool AsterOrder::isCancelable() const noexcept
{
    if (!isValid() || !isActive() || m_remainingVolume == 0 ||
        m_submitStatus == AsterOrder::SubmitStatus::InsertSubmitted ||
        m_submitStatus == AsterOrder::SubmitStatus::CancelSubmitted ||
        m_submitStatus == AsterOrder::SubmitStatus::ModifySubmitted)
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

bool AsterOrder::isValidCode(const std::string& code) noexcept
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
