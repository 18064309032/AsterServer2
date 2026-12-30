#include <limits>

#include "astertick.h"

AsterTick::AsterTick(const std::string& exchangeCode, const std::string& instrumentCode)
    : m_exchangeCode(exchangeCode),
      m_instrumentCode(instrumentCode),
      m_tradingDay(),
      m_actionDay(),
      m_time(),
      m_receivedAt(),
      m_lastPrice(std::numeric_limits<double>::quiet_NaN()),
      m_preSettlementPrice(std::numeric_limits<double>::quiet_NaN()),
      m_preClosePrice(std::numeric_limits<double>::quiet_NaN()),
      m_preOpenInterest(std::numeric_limits<double>::quiet_NaN()),
      m_openPrice(std::numeric_limits<double>::quiet_NaN()),
      m_highestPrice(std::numeric_limits<double>::quiet_NaN()),
      m_lowestPrice(std::numeric_limits<double>::quiet_NaN()),
      m_volume(-1),
      m_turnover(std::numeric_limits<double>::quiet_NaN()),
      m_openInterest(std::numeric_limits<double>::quiet_NaN()),
      m_closePrice(std::numeric_limits<double>::quiet_NaN()),
      m_settlementPrice(std::numeric_limits<double>::quiet_NaN()),
      m_upperLimitPrice(std::numeric_limits<double>::quiet_NaN()),
      m_lowerLimitPrice(std::numeric_limits<double>::quiet_NaN()),
      m_preDelta(std::numeric_limits<double>::quiet_NaN()),
      m_delta(std::numeric_limits<double>::quiet_NaN()),
      m_averagePrice(std::numeric_limits<double>::quiet_NaN()),
      m_bandingUpperPrice(std::numeric_limits<double>::quiet_NaN()),
      m_bandingLowerPrice(std::numeric_limits<double>::quiet_NaN()),
      m_orderBook()
{
}

void AsterTick::setInstrument(const std::string& exchangeCode, const std::string& instrumentCode)
{
    m_exchangeCode = exchangeCode;
    m_instrumentCode = instrumentCode;
}

const std::string& AsterTick::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterTick::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterDate& AsterTick::tradingDay() const noexcept
{
    return m_tradingDay;
}

const AsterDate& AsterTick::actionDay() const noexcept
{
    return m_actionDay;
}

const AsterDateTime& AsterTick::time() const noexcept
{
    return m_time;
}

const AsterDateTime& AsterTick::receivedAt() const noexcept
{
    return m_receivedAt;
}

double AsterTick::lastPrice() const noexcept
{
    return m_lastPrice;
}

double AsterTick::preSettlementPrice() const noexcept
{
    return m_preSettlementPrice;
}

double AsterTick::preClosePrice() const noexcept
{
    return m_preClosePrice;
}

double AsterTick::preOpenInterest() const noexcept
{
    return m_preOpenInterest;
}

double AsterTick::openPrice() const noexcept
{
    return m_openPrice;
}

double AsterTick::highestPrice() const noexcept
{
    return m_highestPrice;
}

double AsterTick::lowestPrice() const noexcept
{
    return m_lowestPrice;
}

int AsterTick::volume() const noexcept
{
    return m_volume;
}

double AsterTick::turnover() const noexcept
{
    return m_turnover;
}

double AsterTick::openInterest() const noexcept
{
    return m_openInterest;
}

double AsterTick::closePrice() const noexcept
{
    return m_closePrice;
}

double AsterTick::settlementPrice() const noexcept
{
    return m_settlementPrice;
}

double AsterTick::upperLimitPrice() const noexcept
{
    return m_upperLimitPrice;
}

double AsterTick::lowerLimitPrice() const noexcept
{
    return m_lowerLimitPrice;
}

double AsterTick::preDelta() const noexcept
{
    return m_preDelta;
}

double AsterTick::delta() const noexcept
{
    return m_delta;
}

double AsterTick::averagePrice() const noexcept
{
    return m_averagePrice;
}

double AsterTick::bandingUpperPrice() const noexcept
{
    return m_bandingUpperPrice;
}

double AsterTick::bandingLowerPrice() const noexcept
{
    return m_bandingLowerPrice;
}

const AsterOrderBook& AsterTick::orderBook() const noexcept
{
    return m_orderBook;
}

void AsterTick::setTradingDay(const AsterDate& tradingDay)
{
    m_tradingDay = tradingDay;
}

void AsterTick::setActionDay(const AsterDate& actionDay)
{
    m_actionDay = actionDay;
}

void AsterTick::setTime(const AsterDateTime& time)
{
    m_time = time;
}

void AsterTick::setReceivedAt(const AsterDateTime& receivedAt)
{
    m_receivedAt = receivedAt;
}

void AsterTick::setLastPrice(double lastPrice) noexcept
{
    m_lastPrice = lastPrice;
}

void AsterTick::setPreSettlementPrice(double preSettlementPrice) noexcept
{
    m_preSettlementPrice = preSettlementPrice;
}

void AsterTick::setPreClosePrice(double preClosePrice) noexcept
{
    m_preClosePrice = preClosePrice;
}

void AsterTick::setPreOpenInterest(double preOpenInterest) noexcept
{
    m_preOpenInterest = preOpenInterest;
}

void AsterTick::setOpenPrice(double openPrice) noexcept
{
    m_openPrice = openPrice;
}

void AsterTick::setHighestPrice(double highestPrice) noexcept
{
    m_highestPrice = highestPrice;
}

void AsterTick::setLowestPrice(double lowestPrice) noexcept
{
    m_lowestPrice = lowestPrice;
}

void AsterTick::setVolume(int volume) noexcept
{
    m_volume = volume;
}

void AsterTick::setTurnover(double turnover) noexcept
{
    m_turnover = turnover;
}

void AsterTick::setOpenInterest(double openInterest) noexcept
{
    m_openInterest = openInterest;
}

void AsterTick::setClosePrice(double closePrice) noexcept
{
    m_closePrice = closePrice;
}

void AsterTick::setSettlementPrice(double settlementPrice) noexcept
{
    m_settlementPrice = settlementPrice;
}

void AsterTick::setUpperLimitPrice(double upperLimitPrice) noexcept
{
    m_upperLimitPrice = upperLimitPrice;
}

void AsterTick::setLowerLimitPrice(double lowerLimitPrice) noexcept
{
    m_lowerLimitPrice = lowerLimitPrice;
}

void AsterTick::setPreDelta(double preDelta) noexcept
{
    m_preDelta = preDelta;
}

void AsterTick::setDelta(double delta) noexcept
{
    m_delta = delta;
}

void AsterTick::setAveragePrice(double averagePrice) noexcept
{
    m_averagePrice = averagePrice;
}

void AsterTick::setBandingUpperPrice(double bandingUpperPrice) noexcept
{
    m_bandingUpperPrice = bandingUpperPrice;
}

void AsterTick::setBandingLowerPrice(double bandingLowerPrice) noexcept
{
    m_bandingLowerPrice = bandingLowerPrice;
}

void AsterTick::setOrderBook(const AsterOrderBook& orderBook)
{
    m_orderBook = orderBook;
}
