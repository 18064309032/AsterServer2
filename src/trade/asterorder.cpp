#include <limits>

#include "asterorder.h"

AsterOrder::AsterOrder(std::int64_t accountId, const std::string& exchangeCode, const std::string& instrumentCode)
    : m_id(0),
      m_accountId(accountId),
      m_exchangeCode(exchangeCode),
      m_instrumentCode(instrumentCode),
      m_tradingDay(),
      m_frontId(-1),
      m_sessionId(-1),
      m_orderRef(),
      m_orderSysId(),
      m_orderLocalId(),
      m_source(),
      m_reference(),
      m_direction(),
      m_offsetFlags(),
      m_hedgeFlags(),
      m_priceType(),
      m_limitPrice(std::numeric_limits<double>::quiet_NaN()),
      m_volume(-1),
      m_timeCondition(),
      m_volumeCondition(),
      m_minVolume(-1),
      m_forceCloseReason(),
      m_status(),
      m_submitStatus(),
      m_statusMsg(),
      m_tradedVolume(-1),
      m_remainingVolume(-1),
      m_insertDate(),
      m_insertTime(),
      m_updateTime(),
      m_cancelTime(),
      m_receivedAt()
{
}

std::int64_t AsterOrder::id() const noexcept
{
    return m_id;
}

std::int64_t AsterOrder::accountId() const noexcept
{
    return m_accountId;
}

const std::string& AsterOrder::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterOrder::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterDate& AsterOrder::tradingDay() const noexcept
{
    return m_tradingDay;
}

int AsterOrder::frontId() const noexcept
{
    return m_frontId;
}

int AsterOrder::sessionId() const noexcept
{
    return m_sessionId;
}

const std::string& AsterOrder::orderRef() const noexcept
{
    return m_orderRef;
}

const std::string& AsterOrder::orderSysId() const noexcept
{
    return m_orderSysId;
}

const std::string& AsterOrder::orderLocalId() const noexcept
{
    return m_orderLocalId;
}

const std::string& AsterOrder::source() const noexcept
{
    return m_source;
}

const std::string& AsterOrder::reference() const noexcept
{
    return m_reference;
}

const std::string& AsterOrder::direction() const noexcept
{
    return m_direction;
}

const std::string& AsterOrder::offsetFlags() const noexcept
{
    return m_offsetFlags;
}

const std::string& AsterOrder::hedgeFlags() const noexcept
{
    return m_hedgeFlags;
}

const std::string& AsterOrder::priceType() const noexcept
{
    return m_priceType;
}

double AsterOrder::limitPrice() const noexcept
{
    return m_limitPrice;
}

int AsterOrder::volume() const noexcept
{
    return m_volume;
}

const std::string& AsterOrder::timeCondition() const noexcept
{
    return m_timeCondition;
}

const std::string& AsterOrder::volumeCondition() const noexcept
{
    return m_volumeCondition;
}

int AsterOrder::minVolume() const noexcept
{
    return m_minVolume;
}

const std::string& AsterOrder::forceCloseReason() const noexcept
{
    return m_forceCloseReason;
}

const std::string& AsterOrder::status() const noexcept
{
    return m_status;
}

const std::string& AsterOrder::submitStatus() const noexcept
{
    return m_submitStatus;
}

const std::string& AsterOrder::statusMsg() const noexcept
{
    return m_statusMsg;
}

int AsterOrder::tradedVolume() const noexcept
{
    return m_tradedVolume;
}

int AsterOrder::remainingVolume() const noexcept
{
    return m_remainingVolume;
}

const AsterDate& AsterOrder::insertDate() const noexcept
{
    return m_insertDate;
}

const AsterTime& AsterOrder::insertTime() const noexcept
{
    return m_insertTime;
}

const AsterTime& AsterOrder::updateTime() const noexcept
{
    return m_updateTime;
}

const AsterTime& AsterOrder::cancelTime() const noexcept
{
    return m_cancelTime;
}

const AsterDateTime& AsterOrder::receivedAt() const noexcept
{
    return m_receivedAt;
}

void AsterOrder::setId(std::int64_t id) noexcept
{
    m_id = id;
}

void AsterOrder::setTradingDay(const AsterDate& tradingDay)
{
    m_tradingDay = tradingDay;
}

void AsterOrder::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

void AsterOrder::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

void AsterOrder::setOrderRef(const std::string& orderRef)
{
    m_orderRef = orderRef;
}

void AsterOrder::setOrderSysId(const std::string& orderSysId)
{
    m_orderSysId = orderSysId;
}

void AsterOrder::setOrderLocalId(const std::string& orderLocalId)
{
    m_orderLocalId = orderLocalId;
}

void AsterOrder::setSource(const std::string& source)
{
    m_source = source;
}

void AsterOrder::setReference(const std::string& reference)
{
    m_reference = reference;
}

void AsterOrder::setDirection(const std::string& direction)
{
    m_direction = direction;
}

void AsterOrder::setOffsetFlags(const std::string& offsetFlags)
{
    m_offsetFlags = offsetFlags;
}

void AsterOrder::setHedgeFlags(const std::string& hedgeFlags)
{
    m_hedgeFlags = hedgeFlags;
}

void AsterOrder::setPriceType(const std::string& priceType)
{
    m_priceType = priceType;
}

void AsterOrder::setLimitPrice(double price) noexcept
{
    m_limitPrice = price;
}

void AsterOrder::setVolume(int volume) noexcept
{
    m_volume = volume;
}

void AsterOrder::setTimeCondition(const std::string& timeCondition)
{
    m_timeCondition = timeCondition;
}

void AsterOrder::setVolumeCondition(const std::string& volumeCondition)
{
    m_volumeCondition = volumeCondition;
}

void AsterOrder::setMinVolume(int volume) noexcept
{
    m_minVolume = volume;
}

void AsterOrder::setForceCloseReason(const std::string& forceCloseReason)
{
    m_forceCloseReason = forceCloseReason;
}

void AsterOrder::setStatus(const std::string& status)
{
    m_status = status;
}

void AsterOrder::setSubmitStatus(const std::string& submitStatus)
{
    m_submitStatus = submitStatus;
}

void AsterOrder::setStatusMsg(const std::string& statusMsg)
{
    m_statusMsg = statusMsg;
}

void AsterOrder::setTradedVolume(int volume) noexcept
{
    m_tradedVolume = volume;
}

void AsterOrder::setRemainingVolume(int volume) noexcept
{
    m_remainingVolume = volume;
}

void AsterOrder::setInsertDate(const AsterDate& date)
{
    m_insertDate = date;
}

void AsterOrder::setInsertTime(const AsterTime& time)
{
    m_insertTime = time;
}

void AsterOrder::setUpdateTime(const AsterTime& time)
{
    m_updateTime = time;
}

void AsterOrder::setCancelTime(const AsterTime& time)
{
    m_cancelTime = time;
}

void AsterOrder::setReceivedAt(const AsterDateTime& receivedAt)
{
    m_receivedAt = receivedAt;
}
