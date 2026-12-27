#include <cmath>
#include <limits>
#include <numeric>

#include "astertick.h"

AsterTick::AsterTick()
    : m_instrumentCode()
    , m_nativeInstrumentCode()
    , m_tradingDate()
    , m_dateTime()
    , m_receiveTime()
    , m_lastPrice(std::numeric_limits<double>::quiet_NaN())
    , m_openPrice(std::numeric_limits<double>::quiet_NaN())
    , m_highPrice(std::numeric_limits<double>::quiet_NaN())
    , m_lowPrice(std::numeric_limits<double>::quiet_NaN())
    , m_closePrice(std::numeric_limits<double>::quiet_NaN())
    , m_settlementPrice(std::numeric_limits<double>::quiet_NaN())
    , m_averagePrice(std::numeric_limits<double>::quiet_NaN())
    , m_upperLimitPrice(std::numeric_limits<double>::quiet_NaN())
    , m_lowerLimitPrice(std::numeric_limits<double>::quiet_NaN())
    , m_previousClosePrice(std::numeric_limits<double>::quiet_NaN())
    , m_previousSettlementPrice(std::numeric_limits<double>::quiet_NaN())
    , m_volume(0)
    , m_turnover(std::numeric_limits<double>::quiet_NaN())
    , m_openInterest(std::numeric_limits<double>::quiet_NaN())
    , m_previousOpenInterest(std::numeric_limits<double>::quiet_NaN())
    , m_bid1()
    , m_bid2()
    , m_bid3()
    , m_bid4()
    , m_bid5()
    , m_ask1()
    , m_ask2()
    , m_ask3()
    , m_ask4()
    , m_ask5()
    , m_exchangeCode()
    , m_exchangeInstrumentCode()
    , m_previousDelta(std::numeric_limits<double>::quiet_NaN())
    , m_currentDelta(std::numeric_limits<double>::quiet_NaN())
    , m_bandingUpperPrice(std::numeric_limits<double>::quiet_NaN())
    , m_bandingLowerPrice(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterTick::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterTick::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterTick::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterTick::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

AsterDate AsterTick::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterTick::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

AsterDateTime AsterTick::dateTime() const
{
    return m_dateTime;
}

void AsterTick::setDateTime(const AsterDateTime& dateTime)
{
    m_dateTime = dateTime;
}

AsterDateTime AsterTick::receiveTime() const
{
    return m_receiveTime;
}

void AsterTick::setReceiveTime(const AsterDateTime& receiveTime)
{
    m_receiveTime = receiveTime;
}

double AsterTick::lastPrice() const noexcept
{
    return m_lastPrice;
}

void AsterTick::setLastPrice(double lastPrice) noexcept
{
    m_lastPrice = lastPrice;
}

double AsterTick::openPrice() const noexcept
{
    return m_openPrice;
}

void AsterTick::setOpenPrice(double openPrice) noexcept
{
    m_openPrice = openPrice;
}

double AsterTick::highPrice() const noexcept
{
    return m_highPrice;
}

void AsterTick::setHighPrice(double highPrice) noexcept
{
    m_highPrice = highPrice;
}

double AsterTick::lowPrice() const noexcept
{
    return m_lowPrice;
}

void AsterTick::setLowPrice(double lowPrice) noexcept
{
    m_lowPrice = lowPrice;
}

double AsterTick::closePrice() const noexcept
{
    return m_closePrice;
}

void AsterTick::setClosePrice(double closePrice) noexcept
{
    m_closePrice = closePrice;
}

double AsterTick::settlementPrice() const noexcept
{
    return m_settlementPrice;
}

void AsterTick::setSettlementPrice(double settlementPrice) noexcept
{
    m_settlementPrice = settlementPrice;
}

double AsterTick::averagePrice() const noexcept
{
    return m_averagePrice;
}

void AsterTick::setAveragePrice(double averagePrice) noexcept
{
    m_averagePrice = averagePrice;
}

double AsterTick::upperLimitPrice() const noexcept
{
    return m_upperLimitPrice;
}

void AsterTick::setUpperLimitPrice(double upperLimitPrice) noexcept
{
    m_upperLimitPrice = upperLimitPrice;
}

double AsterTick::lowerLimitPrice() const noexcept
{
    return m_lowerLimitPrice;
}

void AsterTick::setLowerLimitPrice(double lowerLimitPrice) noexcept
{
    m_lowerLimitPrice = lowerLimitPrice;
}

double AsterTick::previousClosePrice() const noexcept
{
    return m_previousClosePrice;
}

void AsterTick::setPreviousClosePrice(double previousClosePrice) noexcept
{
    m_previousClosePrice = previousClosePrice;
}

double AsterTick::previousSettlementPrice() const noexcept
{
    return m_previousSettlementPrice;
}

void AsterTick::setPreviousSettlementPrice(double previousSettlementPrice) noexcept
{
    m_previousSettlementPrice = previousSettlementPrice;
}

std::int64_t AsterTick::volume() const noexcept
{
    return m_volume;
}

void AsterTick::setVolume(std::int64_t volume) noexcept
{
    m_volume = volume;
}

double AsterTick::turnover() const noexcept
{
    return m_turnover;
}

void AsterTick::setTurnover(double turnover) noexcept
{
    m_turnover = turnover;
}

double AsterTick::openInterest() const noexcept
{
    return m_openInterest;
}

void AsterTick::setOpenInterest(double openInterest) noexcept
{
    m_openInterest = openInterest;
}

double AsterTick::previousOpenInterest() const noexcept
{
    return m_previousOpenInterest;
}

void AsterTick::setPreviousOpenInterest(double previousOpenInterest) noexcept
{
    m_previousOpenInterest = previousOpenInterest;
}

const AsterPriceLevel& AsterTick::bid1() const noexcept
{
    return m_bid1;
}

void AsterTick::setBid1(const AsterPriceLevel& level) noexcept
{
    m_bid1 = level;
}

const AsterPriceLevel& AsterTick::bid2() const noexcept
{
    return m_bid2;
}

void AsterTick::setBid2(const AsterPriceLevel& level) noexcept
{
    m_bid2 = level;
}

const AsterPriceLevel& AsterTick::bid3() const noexcept
{
    return m_bid3;
}

void AsterTick::setBid3(const AsterPriceLevel& level) noexcept
{
    m_bid3 = level;
}

const AsterPriceLevel& AsterTick::bid4() const noexcept
{
    return m_bid4;
}

void AsterTick::setBid4(const AsterPriceLevel& level) noexcept
{
    m_bid4 = level;
}

const AsterPriceLevel& AsterTick::bid5() const noexcept
{
    return m_bid5;
}

void AsterTick::setBid5(const AsterPriceLevel& level) noexcept
{
    m_bid5 = level;
}

const AsterPriceLevel& AsterTick::ask1() const noexcept
{
    return m_ask1;
}

void AsterTick::setAsk1(const AsterPriceLevel& level) noexcept
{
    m_ask1 = level;
}

const AsterPriceLevel& AsterTick::ask2() const noexcept
{
    return m_ask2;
}

void AsterTick::setAsk2(const AsterPriceLevel& level) noexcept
{
    m_ask2 = level;
}

const AsterPriceLevel& AsterTick::ask3() const noexcept
{
    return m_ask3;
}

void AsterTick::setAsk3(const AsterPriceLevel& level) noexcept
{
    m_ask3 = level;
}

const AsterPriceLevel& AsterTick::ask4() const noexcept
{
    return m_ask4;
}

void AsterTick::setAsk4(const AsterPriceLevel& level) noexcept
{
    m_ask4 = level;
}

const AsterPriceLevel& AsterTick::ask5() const noexcept
{
    return m_ask5;
}

void AsterTick::setAsk5(const AsterPriceLevel& level) noexcept
{
    m_ask5 = level;
}

const std::string& AsterTick::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterTick::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterTick::exchangeInstrumentCode() const noexcept
{
    return m_exchangeInstrumentCode;
}

void AsterTick::setExchangeInstrumentCode(const std::string& exchangeInstrumentCode)
{
    m_exchangeInstrumentCode = exchangeInstrumentCode;
}

double AsterTick::previousDelta() const noexcept
{
    return m_previousDelta;
}

void AsterTick::setPreviousDelta(double previousDelta) noexcept
{
    m_previousDelta = previousDelta;
}

double AsterTick::currentDelta() const noexcept
{
    return m_currentDelta;
}

void AsterTick::setCurrentDelta(double currentDelta) noexcept
{
    m_currentDelta = currentDelta;
}

double AsterTick::bandingUpperPrice() const noexcept
{
    return m_bandingUpperPrice;
}

void AsterTick::setBandingUpperPrice(double bandingUpperPrice) noexcept
{
    m_bandingUpperPrice = bandingUpperPrice;
}

double AsterTick::bandingLowerPrice() const noexcept
{
    return m_bandingLowerPrice;
}

void AsterTick::setBandingLowerPrice(double bandingLowerPrice) noexcept
{
    m_bandingLowerPrice = bandingLowerPrice;
}

bool AsterTick::isValid() const noexcept
{
    if (!hasValidCodeCharacters(m_exchangeCode) ||
        !hasValidCodeCharacters(m_exchangeInstrumentCode) ||
        std::isinf(m_previousDelta) ||
        std::isinf(m_currentDelta) ||
        (!std::isnan(m_bandingUpperPrice) && !isPrice(m_bandingUpperPrice)) ||
        (!std::isnan(m_bandingLowerPrice) && !isPrice(m_bandingLowerPrice)))
    {
        return false;
    }
    if ((m_instrumentCode.empty() && m_nativeInstrumentCode.empty()) ||
        !hasValidCodeCharacters(m_instrumentCode) || !hasValidCodeCharacters(m_nativeInstrumentCode))
    {
        return false;
    }
    if (!m_tradingDate.isValid() || !m_dateTime.isValid() ||
        (!m_receiveTime.isNull() && !m_receiveTime.isValid()))
    {
        return false;
    }
    if ((!std::isnan(m_lastPrice) && !isPrice(m_lastPrice)) ||
        (!std::isnan(m_openPrice) && !isPrice(m_openPrice)) ||
        (!std::isnan(m_highPrice) && !isPrice(m_highPrice)) ||
        (!std::isnan(m_lowPrice) && !isPrice(m_lowPrice)) ||
        (!std::isnan(m_closePrice) && !isPrice(m_closePrice)) ||
        (!std::isnan(m_settlementPrice) && !isPrice(m_settlementPrice)) ||
        (!std::isnan(m_averagePrice) && !isPrice(m_averagePrice)) ||
        (!std::isnan(m_upperLimitPrice) && !isPrice(m_upperLimitPrice)) ||
        (!std::isnan(m_lowerLimitPrice) && !isPrice(m_lowerLimitPrice)) ||
        (!std::isnan(m_previousClosePrice) && !isPrice(m_previousClosePrice)) ||
        (!std::isnan(m_previousSettlementPrice) && !isPrice(m_previousSettlementPrice)) ||
        m_volume < 0 ||
        (!std::isnan(m_turnover) && !isAmount(m_turnover)) ||
        (!std::isnan(m_openInterest) && !isAmount(m_openInterest)) ||
        (!std::isnan(m_previousOpenInterest) && !isAmount(m_previousOpenInterest)) ||
        (!m_bid1.isEmpty() && !m_bid1.isValid()) ||
        (!m_bid2.isEmpty() && !m_bid2.isValid()) ||
        (!m_bid3.isEmpty() && !m_bid3.isValid()) ||
        (!m_bid4.isEmpty() && !m_bid4.isValid()) ||
        (!m_bid5.isEmpty() && !m_bid5.isValid()) ||
        (!m_ask1.isEmpty() && !m_ask1.isValid()) ||
        (!m_ask2.isEmpty() && !m_ask2.isValid()) ||
        (!m_ask3.isEmpty() && !m_ask3.isValid()) ||
        (!m_ask4.isEmpty() && !m_ask4.isValid()) ||
        (!m_ask5.isEmpty() && !m_ask5.isValid()))
    {
        return false;
    }
    return isPrice(m_lastPrice) || hasBid() || hasAsk();
}

bool AsterTick::isEmpty() const noexcept
{
    return m_instrumentCode.empty() && m_nativeInstrumentCode.empty() && !m_tradingDate.isValid() &&
           m_dateTime.isNull() && m_receiveTime.isNull() &&
           std::isnan(m_lastPrice) &&
           std::isnan(m_openPrice) &&
           std::isnan(m_highPrice) &&
           std::isnan(m_lowPrice) &&
           std::isnan(m_closePrice) &&
           std::isnan(m_settlementPrice) &&
           std::isnan(m_averagePrice) &&
           std::isnan(m_upperLimitPrice) &&
           std::isnan(m_lowerLimitPrice) &&
           std::isnan(m_previousClosePrice) &&
           std::isnan(m_previousSettlementPrice) &&
           m_volume == 0 &&
           std::isnan(m_turnover) &&
           std::isnan(m_openInterest) &&
           std::isnan(m_previousOpenInterest) &&
           m_bid1.isEmpty() &&
           m_bid2.isEmpty() &&
           m_bid3.isEmpty() &&
           m_bid4.isEmpty() &&
           m_bid5.isEmpty() &&
           m_ask1.isEmpty() &&
           m_ask2.isEmpty() &&
           m_ask3.isEmpty() &&
           m_ask4.isEmpty() &&
           m_ask5.isEmpty() &&
           m_exchangeCode.empty() &&
           m_exchangeInstrumentCode.empty() &&
           std::isnan(m_previousDelta) &&
           std::isnan(m_currentDelta) &&
           std::isnan(m_bandingUpperPrice) &&
           std::isnan(m_bandingLowerPrice);
}

bool AsterTick::hasBid() const noexcept
{
    return m_bid1.isValid();
}

bool AsterTick::hasAsk() const noexcept
{
    return m_ask1.isValid();
}

bool AsterTick::isAtUpperLimit() const noexcept
{
    return isPrice(m_lastPrice) && isPrice(m_upperLimitPrice) && m_lastPrice >= m_upperLimitPrice;
}

bool AsterTick::isAtLowerLimit() const noexcept
{
    return isPrice(m_lastPrice) && isPrice(m_lowerLimitPrice) && m_lastPrice <= m_lowerLimitPrice;
}

double AsterTick::spread() const noexcept
{
    if (hasBid() && hasAsk())
    {
        return m_ask1.price() - m_bid1.price();
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterTick::midPrice() const noexcept
{
    if (hasBid() && hasAsk())
    {
        return std::midpoint(m_bid1.price(), m_ask1.price());
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterTick::priceChange() const noexcept
{
    if (isPrice(m_lastPrice) && isPrice(m_previousSettlementPrice))
    {
        return m_lastPrice - m_previousSettlementPrice;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterTick::changeRate() const noexcept
{
    if (isPrice(m_previousSettlementPrice))
    {
        return priceChange() / m_previousSettlementPrice;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterTick::amplitude() const noexcept
{
    if (isPrice(m_highPrice) && isPrice(m_lowPrice) && m_highPrice >= m_lowPrice &&
        isPrice(m_previousSettlementPrice))
    {
        return (m_highPrice - m_lowPrice) / m_previousSettlementPrice;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterTick::openInterestChange() const noexcept
{
    if (isAmount(m_openInterest) && isAmount(m_previousOpenInterest))
    {
        return m_openInterest - m_previousOpenInterest;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

void AsterTick::clear()
{
    *this = AsterTick();
}

bool AsterTick::hasValidCodeCharacters(const std::string& code) noexcept
{
    for (const unsigned char character : code)
    {
        if (character <= 0x20 || character == 0x7f)
        {
            return false;
        }
    }
    return true;
}

bool AsterTick::isPrice(double value) noexcept
{
    return std::isfinite(value) && value > 0.0;
}

bool AsterTick::isAmount(double value) noexcept
{
    return std::isfinite(value) && value >= 0.0;
}
