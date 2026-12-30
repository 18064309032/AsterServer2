#include <limits>

#include "astertrade.h"

AsterTrade::AsterTrade(std::int64_t accountId, const std::string& exchangeCode, const std::string& instrumentCode)
    : m_id(0),
      m_accountId(accountId),
      m_orderId(0),
      m_exchangeCode(exchangeCode),
      m_instrumentCode(instrumentCode),
      m_tradingDay(),
      m_tradeId(),
      m_orderSysId(),
      m_orderRef(),
      m_orderLocalId(),
      m_direction(),
      m_offset(),
      m_hedge(),
      m_price(std::numeric_limits<double>::quiet_NaN()),
      m_volume(-1),
      m_tradeDate(),
      m_tradeTime(),
      m_tradeType(),
      m_priceSource(),
      m_receivedAt()
{
}

std::int64_t AsterTrade::id() const noexcept
{
    return m_id;
}

std::int64_t AsterTrade::accountId() const noexcept
{
    return m_accountId;
}

std::int64_t AsterTrade::orderId() const noexcept
{
    return m_orderId;
}

const std::string& AsterTrade::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterTrade::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterDate& AsterTrade::tradingDay() const noexcept
{
    return m_tradingDay;
}

const std::string& AsterTrade::tradeId() const noexcept
{
    return m_tradeId;
}

const std::string& AsterTrade::orderSysId() const noexcept
{
    return m_orderSysId;
}

const std::string& AsterTrade::orderRef() const noexcept
{
    return m_orderRef;
}

const std::string& AsterTrade::orderLocalId() const noexcept
{
    return m_orderLocalId;
}

const std::string& AsterTrade::direction() const noexcept
{
    return m_direction;
}

const std::string& AsterTrade::offset() const noexcept
{
    return m_offset;
}

const std::string& AsterTrade::hedge() const noexcept
{
    return m_hedge;
}

double AsterTrade::price() const noexcept
{
    return m_price;
}

int AsterTrade::volume() const noexcept
{
    return m_volume;
}

const AsterDate& AsterTrade::tradeDate() const noexcept
{
    return m_tradeDate;
}

const AsterTime& AsterTrade::tradeTime() const noexcept
{
    return m_tradeTime;
}

const std::string& AsterTrade::tradeType() const noexcept
{
    return m_tradeType;
}

const std::string& AsterTrade::priceSource() const noexcept
{
    return m_priceSource;
}

const AsterDateTime& AsterTrade::receivedAt() const noexcept
{
    return m_receivedAt;
}

void AsterTrade::setId(std::int64_t id) noexcept
{
    m_id = id;
}

void AsterTrade::setOrderId(std::int64_t orderId) noexcept
{
    m_orderId = orderId;
}

void AsterTrade::setTradingDay(const AsterDate& tradingDay)
{
    m_tradingDay = tradingDay;
}

void AsterTrade::setTradeId(const std::string& tradeId)
{
    m_tradeId = tradeId;
}

void AsterTrade::setOrderSysId(const std::string& orderSysId)
{
    m_orderSysId = orderSysId;
}

void AsterTrade::setOrderRef(const std::string& orderRef)
{
    m_orderRef = orderRef;
}

void AsterTrade::setOrderLocalId(const std::string& orderLocalId)
{
    m_orderLocalId = orderLocalId;
}

void AsterTrade::setDirection(const std::string& direction)
{
    m_direction = direction;
}

void AsterTrade::setOffset(const std::string& offset)
{
    m_offset = offset;
}

void AsterTrade::setHedge(const std::string& hedge)
{
    m_hedge = hedge;
}

void AsterTrade::setPrice(double price) noexcept
{
    m_price = price;
}

void AsterTrade::setVolume(int volume) noexcept
{
    m_volume = volume;
}

void AsterTrade::setTradeDate(const AsterDate& date)
{
    m_tradeDate = date;
}

void AsterTrade::setTradeTime(const AsterTime& time)
{
    m_tradeTime = time;
}

void AsterTrade::setTradeType(const std::string& tradeType)
{
    m_tradeType = tradeType;
}

void AsterTrade::setPriceSource(const std::string& priceSource)
{
    m_priceSource = priceSource;
}

void AsterTrade::setReceivedAt(const AsterDateTime& receivedAt)
{
    m_receivedAt = receivedAt;
}
