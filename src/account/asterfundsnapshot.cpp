#include <limits>

#include "asterfundsnapshot.h"

AsterFundSnapshot::AsterFundSnapshot(std::int64_t accountId, const std::string& currency, const std::string& bizType)
    : m_accountId(accountId),
      m_currency(currency),
      m_bizType(bizType),
      m_tradingDay(),
      m_settlementId(-1),
      m_snapshotAt(),
      m_preBalance(std::numeric_limits<double>::quiet_NaN()),
      m_preMargin(std::numeric_limits<double>::quiet_NaN()),
      m_balance(std::numeric_limits<double>::quiet_NaN()),
      m_available(std::numeric_limits<double>::quiet_NaN()),
      m_withdrawQuota(std::numeric_limits<double>::quiet_NaN()),
      m_margin(std::numeric_limits<double>::quiet_NaN()),
      m_exchangeMargin(std::numeric_limits<double>::quiet_NaN()),
      m_deliveryMargin(std::numeric_limits<double>::quiet_NaN()),
      m_frozenMargin(std::numeric_limits<double>::quiet_NaN()),
      m_frozenCash(std::numeric_limits<double>::quiet_NaN()),
      m_frozenCommission(std::numeric_limits<double>::quiet_NaN()),
      m_commission(std::numeric_limits<double>::quiet_NaN()),
      m_closeProfit(std::numeric_limits<double>::quiet_NaN()),
      m_positionProfit(std::numeric_limits<double>::quiet_NaN()),
      m_deposit(std::numeric_limits<double>::quiet_NaN()),
      m_withdraw(std::numeric_limits<double>::quiet_NaN()),
      m_cashIn(std::numeric_limits<double>::quiet_NaN()),
      m_interest(std::numeric_limits<double>::quiet_NaN()),
      m_reserve(std::numeric_limits<double>::quiet_NaN())
{
}

std::int64_t AsterFundSnapshot::accountId() const noexcept
{
    return m_accountId;
}

const std::string& AsterFundSnapshot::currency() const noexcept
{
    return m_currency;
}

const std::string& AsterFundSnapshot::bizType() const noexcept
{
    return m_bizType;
}

const AsterDate& AsterFundSnapshot::tradingDay() const noexcept
{
    return m_tradingDay;
}

int AsterFundSnapshot::settlementId() const noexcept
{
    return m_settlementId;
}

const AsterDateTime& AsterFundSnapshot::snapshotAt() const noexcept
{
    return m_snapshotAt;
}

double AsterFundSnapshot::preBalance() const noexcept
{
    return m_preBalance;
}

double AsterFundSnapshot::preMargin() const noexcept
{
    return m_preMargin;
}

double AsterFundSnapshot::balance() const noexcept
{
    return m_balance;
}

double AsterFundSnapshot::available() const noexcept
{
    return m_available;
}

double AsterFundSnapshot::withdrawQuota() const noexcept
{
    return m_withdrawQuota;
}

double AsterFundSnapshot::margin() const noexcept
{
    return m_margin;
}

double AsterFundSnapshot::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

double AsterFundSnapshot::deliveryMargin() const noexcept
{
    return m_deliveryMargin;
}

double AsterFundSnapshot::frozenMargin() const noexcept
{
    return m_frozenMargin;
}

double AsterFundSnapshot::frozenCash() const noexcept
{
    return m_frozenCash;
}

double AsterFundSnapshot::frozenCommission() const noexcept
{
    return m_frozenCommission;
}

double AsterFundSnapshot::commission() const noexcept
{
    return m_commission;
}

double AsterFundSnapshot::closeProfit() const noexcept
{
    return m_closeProfit;
}

double AsterFundSnapshot::positionProfit() const noexcept
{
    return m_positionProfit;
}

double AsterFundSnapshot::deposit() const noexcept
{
    return m_deposit;
}

double AsterFundSnapshot::withdraw() const noexcept
{
    return m_withdraw;
}

double AsterFundSnapshot::cashIn() const noexcept
{
    return m_cashIn;
}

double AsterFundSnapshot::interest() const noexcept
{
    return m_interest;
}

double AsterFundSnapshot::reserve() const noexcept
{
    return m_reserve;
}

void AsterFundSnapshot::setTradingDay(const AsterDate& tradingDay)
{
    m_tradingDay = tradingDay;
}

void AsterFundSnapshot::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

void AsterFundSnapshot::setSnapshotAt(const AsterDateTime& snapshotAt)
{
    m_snapshotAt = snapshotAt;
}

void AsterFundSnapshot::setPreBalance(double amount) noexcept
{
    m_preBalance = amount;
}

void AsterFundSnapshot::setPreMargin(double amount) noexcept
{
    m_preMargin = amount;
}

void AsterFundSnapshot::setBalance(double amount) noexcept
{
    m_balance = amount;
}

void AsterFundSnapshot::setAvailable(double amount) noexcept
{
    m_available = amount;
}

void AsterFundSnapshot::setWithdrawQuota(double amount) noexcept
{
    m_withdrawQuota = amount;
}

void AsterFundSnapshot::setMargin(double amount) noexcept
{
    m_margin = amount;
}

void AsterFundSnapshot::setExchangeMargin(double amount) noexcept
{
    m_exchangeMargin = amount;
}

void AsterFundSnapshot::setDeliveryMargin(double amount) noexcept
{
    m_deliveryMargin = amount;
}

void AsterFundSnapshot::setFrozenMargin(double amount) noexcept
{
    m_frozenMargin = amount;
}

void AsterFundSnapshot::setFrozenCash(double amount) noexcept
{
    m_frozenCash = amount;
}

void AsterFundSnapshot::setFrozenCommission(double amount) noexcept
{
    m_frozenCommission = amount;
}

void AsterFundSnapshot::setCommission(double amount) noexcept
{
    m_commission = amount;
}

void AsterFundSnapshot::setCloseProfit(double amount) noexcept
{
    m_closeProfit = amount;
}

void AsterFundSnapshot::setPositionProfit(double amount) noexcept
{
    m_positionProfit = amount;
}

void AsterFundSnapshot::setDeposit(double amount) noexcept
{
    m_deposit = amount;
}

void AsterFundSnapshot::setWithdraw(double amount) noexcept
{
    m_withdraw = amount;
}

void AsterFundSnapshot::setCashIn(double amount) noexcept
{
    m_cashIn = amount;
}

void AsterFundSnapshot::setInterest(double amount) noexcept
{
    m_interest = amount;
}

void AsterFundSnapshot::setReserve(double amount) noexcept
{
    m_reserve = amount;
}
