#include "astertradingday.h"

AsterTradingDay::AsterTradingDay()
    : m_exchangeCode(),
      m_productCode(),
      m_calendarDate(),
      m_tradingDay(false),
      m_nightAuctionStart(),
      m_nightAuctionMatch(),
      m_nightOpen(),
      m_nightClose(),
      m_dayAuctionStart(),
      m_dayAuctionMatch(),
      m_morningOpen(),
      m_morningBreakStart(),
      m_morningBreakEnd(),
      m_lunchStart(),
      m_afternoonOpen(),
      m_dayClose()
{
}

AsterTradingDay::AsterTradingDay(const std::string& exchangeCode, const std::string& productCode, const AsterDate& calendarDate, bool tradingDay)
    : m_exchangeCode(exchangeCode),
      m_productCode(productCode),
      m_calendarDate(calendarDate),
      m_tradingDay(tradingDay),
      m_nightAuctionStart(),
      m_nightAuctionMatch(),
      m_nightOpen(),
      m_nightClose(),
      m_dayAuctionStart(),
      m_dayAuctionMatch(),
      m_morningOpen(),
      m_morningBreakStart(),
      m_morningBreakEnd(),
      m_lunchStart(),
      m_afternoonOpen(),
      m_dayClose()
{
}

bool AsterTradingDay::isValid() const noexcept
{
    return !m_exchangeCode.empty() && !m_productCode.empty() && m_calendarDate.isValid();
}

const std::string& AsterTradingDay::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterTradingDay::productCode() const noexcept
{
    return m_productCode;
}

const AsterDate& AsterTradingDay::calendarDate() const noexcept
{
    return m_calendarDate;
}

bool AsterTradingDay::isTradingDay() const noexcept
{
    return m_tradingDay;
}

const AsterDateTime& AsterTradingDay::nightAuctionStart() const noexcept
{
    return m_nightAuctionStart;
}

const AsterDateTime& AsterTradingDay::nightAuctionMatch() const noexcept
{
    return m_nightAuctionMatch;
}

const AsterDateTime& AsterTradingDay::nightOpen() const noexcept
{
    return m_nightOpen;
}

const AsterDateTime& AsterTradingDay::nightClose() const noexcept
{
    return m_nightClose;
}

const AsterDateTime& AsterTradingDay::dayAuctionStart() const noexcept
{
    return m_dayAuctionStart;
}

const AsterDateTime& AsterTradingDay::dayAuctionMatch() const noexcept
{
    return m_dayAuctionMatch;
}

const AsterDateTime& AsterTradingDay::morningOpen() const noexcept
{
    return m_morningOpen;
}

const AsterDateTime& AsterTradingDay::morningBreakStart() const noexcept
{
    return m_morningBreakStart;
}

const AsterDateTime& AsterTradingDay::morningBreakEnd() const noexcept
{
    return m_morningBreakEnd;
}

const AsterDateTime& AsterTradingDay::lunchStart() const noexcept
{
    return m_lunchStart;
}

const AsterDateTime& AsterTradingDay::afternoonOpen() const noexcept
{
    return m_afternoonOpen;
}

const AsterDateTime& AsterTradingDay::dayClose() const noexcept
{
    return m_dayClose;
}

void AsterTradingDay::setTradingDay(bool tradingDay) noexcept
{
    m_tradingDay = tradingDay;
}

void AsterTradingDay::setNightAuctionStart(const AsterDateTime& time)
{
    m_nightAuctionStart = time;
}

void AsterTradingDay::setNightAuctionMatch(const AsterDateTime& time)
{
    m_nightAuctionMatch = time;
}

void AsterTradingDay::setNightOpen(const AsterDateTime& time)
{
    m_nightOpen = time;
}

void AsterTradingDay::setNightClose(const AsterDateTime& time)
{
    m_nightClose = time;
}

void AsterTradingDay::setDayAuctionStart(const AsterDateTime& time)
{
    m_dayAuctionStart = time;
}

void AsterTradingDay::setDayAuctionMatch(const AsterDateTime& time)
{
    m_dayAuctionMatch = time;
}

void AsterTradingDay::setMorningOpen(const AsterDateTime& time)
{
    m_morningOpen = time;
}

void AsterTradingDay::setMorningBreakStart(const AsterDateTime& time)
{
    m_morningBreakStart = time;
}

void AsterTradingDay::setMorningBreakEnd(const AsterDateTime& time)
{
    m_morningBreakEnd = time;
}

void AsterTradingDay::setLunchStart(const AsterDateTime& time)
{
    m_lunchStart = time;
}

void AsterTradingDay::setAfternoonOpen(const AsterDateTime& time)
{
    m_afternoonOpen = time;
}

void AsterTradingDay::setDayClose(const AsterDateTime& time)
{
    m_dayClose = time;
}
