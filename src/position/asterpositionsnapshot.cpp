#include <limits>

#include "asterpositionsnapshot.h"

AsterPositionSnapshot::AsterPositionSnapshot(std::int64_t accountId, const std::string& exchangeCode, const std::string& instrumentCode)
    : m_accountId(accountId),
      m_exchangeCode(exchangeCode),
      m_instrumentCode(instrumentCode),
      m_tradingDay(),
      m_snapshotAt(),
      m_direction(),
      m_hedge(),
      m_positionDate(),
      m_position(-1),
      m_todayPosition(-1),
      m_ydPosition(-1),
      m_longFrozen(-1),
      m_shortFrozen(-1),
      m_openVolume(-1),
      m_closeVolume(-1),
      m_positionCost(std::numeric_limits<double>::quiet_NaN()),
      m_openCost(std::numeric_limits<double>::quiet_NaN()),
      m_margin(std::numeric_limits<double>::quiet_NaN()),
      m_frozenMargin(std::numeric_limits<double>::quiet_NaN()),
      m_commission(std::numeric_limits<double>::quiet_NaN()),
      m_closeProfit(std::numeric_limits<double>::quiet_NaN()),
      m_positionProfit(std::numeric_limits<double>::quiet_NaN()),
      m_preSettlementPrice(std::numeric_limits<double>::quiet_NaN()),
      m_settlementPrice(std::numeric_limits<double>::quiet_NaN())
{
}

std::int64_t AsterPositionSnapshot::accountId() const noexcept
{
    return m_accountId;
}

const std::string& AsterPositionSnapshot::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterPositionSnapshot::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterDate& AsterPositionSnapshot::tradingDay() const noexcept
{
    return m_tradingDay;
}

const AsterDateTime& AsterPositionSnapshot::snapshotAt() const noexcept
{
    return m_snapshotAt;
}

const std::string& AsterPositionSnapshot::direction() const noexcept
{
    return m_direction;
}

const std::string& AsterPositionSnapshot::hedge() const noexcept
{
    return m_hedge;
}

const std::string& AsterPositionSnapshot::positionDate() const noexcept
{
    return m_positionDate;
}

int AsterPositionSnapshot::position() const noexcept
{
    return m_position;
}

int AsterPositionSnapshot::todayPosition() const noexcept
{
    return m_todayPosition;
}

int AsterPositionSnapshot::ydPosition() const noexcept
{
    return m_ydPosition;
}

int AsterPositionSnapshot::longFrozen() const noexcept
{
    return m_longFrozen;
}

int AsterPositionSnapshot::shortFrozen() const noexcept
{
    return m_shortFrozen;
}

int AsterPositionSnapshot::openVolume() const noexcept
{
    return m_openVolume;
}

int AsterPositionSnapshot::closeVolume() const noexcept
{
    return m_closeVolume;
}

double AsterPositionSnapshot::positionCost() const noexcept
{
    return m_positionCost;
}

double AsterPositionSnapshot::openCost() const noexcept
{
    return m_openCost;
}

double AsterPositionSnapshot::margin() const noexcept
{
    return m_margin;
}

double AsterPositionSnapshot::frozenMargin() const noexcept
{
    return m_frozenMargin;
}

double AsterPositionSnapshot::commission() const noexcept
{
    return m_commission;
}

double AsterPositionSnapshot::closeProfit() const noexcept
{
    return m_closeProfit;
}

double AsterPositionSnapshot::positionProfit() const noexcept
{
    return m_positionProfit;
}

double AsterPositionSnapshot::preSettlementPrice() const noexcept
{
    return m_preSettlementPrice;
}

double AsterPositionSnapshot::settlementPrice() const noexcept
{
    return m_settlementPrice;
}

void AsterPositionSnapshot::setTradingDay(const AsterDate& tradingDay)
{
    m_tradingDay = tradingDay;
}

void AsterPositionSnapshot::setSnapshotAt(const AsterDateTime& snapshotAt)
{
    m_snapshotAt = snapshotAt;
}

void AsterPositionSnapshot::setDirection(const std::string& direction)
{
    m_direction = direction;
}

void AsterPositionSnapshot::setHedge(const std::string& hedge)
{
    m_hedge = hedge;
}

void AsterPositionSnapshot::setPositionDate(const std::string& positionDate)
{
    m_positionDate = positionDate;
}

void AsterPositionSnapshot::setPosition(int position) noexcept
{
    m_position = position;
}

void AsterPositionSnapshot::setTodayPosition(int position) noexcept
{
    m_todayPosition = position;
}

void AsterPositionSnapshot::setYdPosition(int position) noexcept
{
    m_ydPosition = position;
}

void AsterPositionSnapshot::setLongFrozen(int volume) noexcept
{
    m_longFrozen = volume;
}

void AsterPositionSnapshot::setShortFrozen(int volume) noexcept
{
    m_shortFrozen = volume;
}

void AsterPositionSnapshot::setOpenVolume(int volume) noexcept
{
    m_openVolume = volume;
}

void AsterPositionSnapshot::setCloseVolume(int volume) noexcept
{
    m_closeVolume = volume;
}

void AsterPositionSnapshot::setPositionCost(double amount) noexcept
{
    m_positionCost = amount;
}

void AsterPositionSnapshot::setOpenCost(double amount) noexcept
{
    m_openCost = amount;
}

void AsterPositionSnapshot::setMargin(double amount) noexcept
{
    m_margin = amount;
}

void AsterPositionSnapshot::setFrozenMargin(double amount) noexcept
{
    m_frozenMargin = amount;
}

void AsterPositionSnapshot::setCommission(double amount) noexcept
{
    m_commission = amount;
}

void AsterPositionSnapshot::setCloseProfit(double amount) noexcept
{
    m_closeProfit = amount;
}

void AsterPositionSnapshot::setPositionProfit(double amount) noexcept
{
    m_positionProfit = amount;
}

void AsterPositionSnapshot::setPreSettlementPrice(double price) noexcept
{
    m_preSettlementPrice = price;
}

void AsterPositionSnapshot::setSettlementPrice(double price) noexcept
{
    m_settlementPrice = price;
}
