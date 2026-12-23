#include <algorithm>
#include <cmath>
#include <limits>

#include "asterbar.h"

AsterBar::AsterBar()
    : m_instrumentCode()
    , m_interval()
    , m_tradingDate()
    , m_startTime()
    , m_endTime()
    , m_openPrice(std::numeric_limits<double>::quiet_NaN())
    , m_highPrice(std::numeric_limits<double>::quiet_NaN())
    , m_lowPrice(std::numeric_limits<double>::quiet_NaN())
    , m_closePrice(std::numeric_limits<double>::quiet_NaN())
    , m_previousClosePrice(std::numeric_limits<double>::quiet_NaN())
    , m_settlementPrice(std::numeric_limits<double>::quiet_NaN())
    , m_previousSettlementPrice(std::numeric_limits<double>::quiet_NaN())
    , m_volume(0)
    , m_turnover(std::numeric_limits<double>::quiet_NaN())
    , m_openInterest(std::numeric_limits<double>::quiet_NaN())
    , m_previousOpenInterest(std::numeric_limits<double>::quiet_NaN())
    , m_completed(false)
{
}

const std::string& AsterBar::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterBar::setInstrumentCode(const std::string& code)
{
    m_instrumentCode = code;
}

AsterInterval AsterBar::interval() const noexcept
{
    return m_interval;
}

void AsterBar::setInterval(const AsterInterval& interval) noexcept
{
    m_interval = interval;
}

AsterDate AsterBar::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterBar::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

AsterDateTime AsterBar::startTime() const
{
    return m_startTime;
}

void AsterBar::setStartTime(const AsterDateTime& startTime)
{
    m_startTime = startTime;
}

AsterDateTime AsterBar::endTime() const
{
    return m_endTime;
}

void AsterBar::setEndTime(const AsterDateTime& endTime)
{
    m_endTime = endTime;
}

double AsterBar::openPrice() const noexcept
{
    return m_openPrice;
}

void AsterBar::setOpenPrice(double openPrice) noexcept
{
    m_openPrice = openPrice;
}

double AsterBar::highPrice() const noexcept
{
    return m_highPrice;
}

void AsterBar::setHighPrice(double highPrice) noexcept
{
    m_highPrice = highPrice;
}

double AsterBar::lowPrice() const noexcept
{
    return m_lowPrice;
}

void AsterBar::setLowPrice(double lowPrice) noexcept
{
    m_lowPrice = lowPrice;
}

double AsterBar::closePrice() const noexcept
{
    return m_closePrice;
}

void AsterBar::setClosePrice(double closePrice) noexcept
{
    m_closePrice = closePrice;
}

double AsterBar::previousClosePrice() const noexcept
{
    return m_previousClosePrice;
}

void AsterBar::setPreviousClosePrice(double previousClosePrice) noexcept
{
    m_previousClosePrice = previousClosePrice;
}

double AsterBar::settlementPrice() const noexcept
{
    return m_settlementPrice;
}

void AsterBar::setSettlementPrice(double settlementPrice) noexcept
{
    m_settlementPrice = settlementPrice;
}

double AsterBar::previousSettlementPrice() const noexcept
{
    return m_previousSettlementPrice;
}

void AsterBar::setPreviousSettlementPrice(double previousSettlementPrice) noexcept
{
    m_previousSettlementPrice = previousSettlementPrice;
}

std::int64_t AsterBar::volume() const noexcept
{
    return m_volume;
}

void AsterBar::setVolume(std::int64_t volume) noexcept
{
    m_volume = volume;
}

double AsterBar::turnover() const noexcept
{
    return m_turnover;
}

void AsterBar::setTurnover(double turnover) noexcept
{
    m_turnover = turnover;
}

double AsterBar::openInterest() const noexcept
{
    return m_openInterest;
}

void AsterBar::setOpenInterest(double openInterest) noexcept
{
    m_openInterest = openInterest;
}

double AsterBar::previousOpenInterest() const noexcept
{
    return m_previousOpenInterest;
}

void AsterBar::setPreviousOpenInterest(double previousOpenInterest) noexcept
{
    m_previousOpenInterest = previousOpenInterest;
}

bool AsterBar::isCompleted() const noexcept
{
    return m_completed;
}

void AsterBar::setCompleted(bool completed) noexcept
{
    m_completed = completed;
}

bool AsterBar::isValid() const noexcept
{
    if (m_instrumentCode.empty() || !m_interval.isValid() || !m_tradingDate.isValid() ||
        !m_startTime.isValid() || !m_endTime.isValid() || m_startTime >= m_endTime)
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
    return isPrice(m_openPrice) && isPrice(m_closePrice) && isPrice(m_highPrice) && isPrice(m_lowPrice) &&
           m_lowPrice <= std::min(m_openPrice, m_closePrice) && m_highPrice >= std::max(m_openPrice, m_closePrice) &&
           (std::isnan(m_previousClosePrice) || isPrice(m_previousClosePrice)) &&
           (std::isnan(m_settlementPrice) || isPrice(m_settlementPrice)) &&
           (std::isnan(m_previousSettlementPrice) || isPrice(m_previousSettlementPrice)) &&
           m_volume >= 0 && (std::isnan(m_turnover) || isAmount(m_turnover)) &&
           (std::isnan(m_openInterest) || isAmount(m_openInterest)) &&
           (std::isnan(m_previousOpenInterest) || isAmount(m_previousOpenInterest));
}

bool AsterBar::isEmpty() const noexcept
{
    return m_instrumentCode.empty() && !m_interval.isValid() && !m_tradingDate.isValid() &&
           m_startTime.isNull() && m_endTime.isNull() && m_volume == 0 && !m_completed &&
           std::isnan(m_openPrice) &&
           std::isnan(m_highPrice) &&
           std::isnan(m_lowPrice) &&
           std::isnan(m_closePrice) &&
           std::isnan(m_previousClosePrice) &&
           std::isnan(m_settlementPrice) &&
           std::isnan(m_previousSettlementPrice) &&
           std::isnan(m_turnover) &&
           std::isnan(m_openInterest) &&
           std::isnan(m_previousOpenInterest);
}

bool AsterBar::contains(const AsterDateTime& dateTime) const noexcept
{
    return dateTime.isValid() && m_startTime.isValid() && m_endTime.isValid() &&
           m_startTime <= dateTime && dateTime < m_endTime;
}

double AsterBar::priceChange() const noexcept
{
    if (isPrice(m_closePrice) && isPrice(m_previousClosePrice))
    {
        return m_closePrice - m_previousClosePrice;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterBar::changeRate() const noexcept
{
    if (isPrice(m_previousClosePrice))
    {
        return priceChange() / m_previousClosePrice;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterBar::amplitude() const noexcept
{
    if (isPrice(m_previousClosePrice))
    {
        return range() / m_previousClosePrice;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterBar::range() const noexcept
{
    if (isPrice(m_highPrice) && isPrice(m_lowPrice) && m_highPrice >= m_lowPrice)
    {
        return m_highPrice - m_lowPrice;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterBar::bodySize() const noexcept
{
    if (isPrice(m_openPrice) && isPrice(m_closePrice))
    {
        return std::abs(m_closePrice - m_openPrice);
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterBar::upperShadow() const noexcept
{
    if (isPrice(m_openPrice) && isPrice(m_closePrice) && isPrice(m_highPrice) &&
        m_highPrice >= std::max(m_openPrice, m_closePrice))
    {
        return m_highPrice - std::max(m_openPrice, m_closePrice);
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterBar::lowerShadow() const noexcept
{
    if (isPrice(m_openPrice) && isPrice(m_closePrice) && isPrice(m_lowPrice) &&
        m_lowPrice <= std::min(m_openPrice, m_closePrice))
    {
        return std::min(m_openPrice, m_closePrice) - m_lowPrice;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

double AsterBar::openInterestChange() const noexcept
{
    if (isAmount(m_openInterest) && isAmount(m_previousOpenInterest))
    {
        return m_openInterest - m_previousOpenInterest;
    }
    return std::numeric_limits<double>::quiet_NaN();
}

bool AsterBar::isBullish() const noexcept
{
    return isPrice(m_openPrice) && isPrice(m_closePrice) && m_closePrice > m_openPrice;
}

bool AsterBar::isBearish() const noexcept
{
    return isPrice(m_openPrice) && isPrice(m_closePrice) && m_closePrice < m_openPrice;
}

bool AsterBar::isDoji() const noexcept
{
    return isPrice(m_openPrice) && isPrice(m_closePrice) && m_closePrice == m_openPrice;
}

void AsterBar::clear()
{
    *this = AsterBar();
}

bool AsterBar::isPrice(double value) noexcept
{
    return std::isfinite(value) && value > 0.0;
}

bool AsterBar::isAmount(double value) noexcept
{
    return std::isfinite(value) && value >= 0.0;
}
