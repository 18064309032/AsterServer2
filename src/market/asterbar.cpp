#include <limits>

#include "asterbar.h"

AsterBar::AsterBar(const std::string& exchangeCode, const std::string& instrumentCode, const AsterInterval& interval)
    : m_exchangeCode(exchangeCode),
      m_instrumentCode(instrumentCode),
      m_interval(interval),
      m_beginTime(),
      m_endTime(),
      m_tradingDay(),
      m_open(std::numeric_limits<double>::quiet_NaN()),
      m_high(std::numeric_limits<double>::quiet_NaN()),
      m_low(std::numeric_limits<double>::quiet_NaN()),
      m_close(std::numeric_limits<double>::quiet_NaN()),
      m_volume(-1),
      m_turnover(std::numeric_limits<double>::quiet_NaN()),
      m_openInterest(std::numeric_limits<double>::quiet_NaN()),
      m_closed(false)
{
}

const std::string& AsterBar::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterBar::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterInterval& AsterBar::interval() const noexcept
{
    return m_interval;
}

const AsterDateTime& AsterBar::beginTime() const noexcept
{
    return m_beginTime;
}

const AsterDateTime& AsterBar::endTime() const noexcept
{
    return m_endTime;
}

const AsterDate& AsterBar::tradingDay() const noexcept
{
    return m_tradingDay;
}

double AsterBar::open() const noexcept
{
    return m_open;
}

double AsterBar::high() const noexcept
{
    return m_high;
}

double AsterBar::low() const noexcept
{
    return m_low;
}

double AsterBar::close() const noexcept
{
    return m_close;
}

std::int64_t AsterBar::volume() const noexcept
{
    return m_volume;
}

double AsterBar::turnover() const noexcept
{
    return m_turnover;
}

double AsterBar::openInterest() const noexcept
{
    return m_openInterest;
}

bool AsterBar::isClosed() const noexcept
{
    return m_closed;
}

void AsterBar::setBeginTime(const AsterDateTime& beginTime)
{
    m_beginTime = beginTime;
}

void AsterBar::setEndTime(const AsterDateTime& endTime)
{
    m_endTime = endTime;
}

void AsterBar::setTradingDay(const AsterDate& tradingDay)
{
    m_tradingDay = tradingDay;
}

void AsterBar::setOpen(double open) noexcept
{
    m_open = open;
}

void AsterBar::setHigh(double high) noexcept
{
    m_high = high;
}

void AsterBar::setLow(double low) noexcept
{
    m_low = low;
}

void AsterBar::setClose(double close) noexcept
{
    m_close = close;
}

void AsterBar::setVolume(std::int64_t volume) noexcept
{
    m_volume = volume;
}

void AsterBar::setTurnover(double turnover) noexcept
{
    m_turnover = turnover;
}

void AsterBar::setOpenInterest(double openInterest) noexcept
{
    m_openInterest = openInterest;
}

void AsterBar::setClosed(bool closed) noexcept
{
    m_closed = closed;
}
