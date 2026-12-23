#include <cmath>
#include <limits>

#include "asteraccount.h"

AsterAccount::AsterAccount()
    : m_brokerId()
    , m_accountId()
    , m_currency()
    , m_businessType(Aster::BusinessType::Unknown)
    , m_previousMortgage(std::numeric_limits<double>::quiet_NaN())
    , m_previousCredit(std::numeric_limits<double>::quiet_NaN())
    , m_previousDeposit(std::numeric_limits<double>::quiet_NaN())
    , m_previousBalance(std::numeric_limits<double>::quiet_NaN())
    , m_previousMargin(std::numeric_limits<double>::quiet_NaN())
    , m_balance(std::numeric_limits<double>::quiet_NaN())
    , m_available(std::numeric_limits<double>::quiet_NaN())
    , m_withdrawQuota(std::numeric_limits<double>::quiet_NaN())
    , m_reserve(std::numeric_limits<double>::quiet_NaN())
    , m_reserveBalance(std::numeric_limits<double>::quiet_NaN())
    , m_credit(std::numeric_limits<double>::quiet_NaN())
    , m_mortgage(std::numeric_limits<double>::quiet_NaN())
    , m_deposit(std::numeric_limits<double>::quiet_NaN())
    , m_withdraw(std::numeric_limits<double>::quiet_NaN())
    , m_interestBase(std::numeric_limits<double>::quiet_NaN())
    , m_interest(std::numeric_limits<double>::quiet_NaN())
    , m_cashIn(std::numeric_limits<double>::quiet_NaN())
    , m_margin(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_deliveryMargin(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeDeliveryMargin(std::numeric_limits<double>::quiet_NaN())
    , m_frozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCash(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCommission(std::numeric_limits<double>::quiet_NaN())
    , m_commission(std::numeric_limits<double>::quiet_NaN())
    , m_closeProfit(std::numeric_limits<double>::quiet_NaN())
    , m_positionProfit(std::numeric_limits<double>::quiet_NaN())
    , m_previousFundMortgageIn(std::numeric_limits<double>::quiet_NaN())
    , m_previousFundMortgageOut(std::numeric_limits<double>::quiet_NaN())
    , m_fundMortgageIn(std::numeric_limits<double>::quiet_NaN())
    , m_fundMortgageOut(std::numeric_limits<double>::quiet_NaN())
    , m_fundMortgageAvailable(std::numeric_limits<double>::quiet_NaN())
    , m_mortgageableFund(std::numeric_limits<double>::quiet_NaN())
    , m_specialProductMargin(std::numeric_limits<double>::quiet_NaN())
    , m_specialProductFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_specialProductCommission(std::numeric_limits<double>::quiet_NaN())
    , m_specialProductFrozenCommission(std::numeric_limits<double>::quiet_NaN())
    , m_specialProductPositionProfit(std::numeric_limits<double>::quiet_NaN())
    , m_specialProductCloseProfit(std::numeric_limits<double>::quiet_NaN())
    , m_specialProductPositionProfitByAlgorithm(std::numeric_limits<double>::quiet_NaN())
    , m_specialProductExchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_frozenSwap(std::numeric_limits<double>::quiet_NaN())
    , m_remainingSwap(std::numeric_limits<double>::quiet_NaN())
    , m_tradingDate()
    , m_settlementId(0)
{
}

const std::string& AsterAccount::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterAccount::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterAccount::accountId() const noexcept
{
    return m_accountId;
}

void AsterAccount::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterAccount::currency() const noexcept
{
    return m_currency;
}

void AsterAccount::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

Aster::BusinessType AsterAccount::businessType() const noexcept
{
    return m_businessType;
}

void AsterAccount::setBusinessType(Aster::BusinessType businessType) noexcept
{
    m_businessType = businessType;
}

double AsterAccount::previousMortgage() const noexcept
{
    return m_previousMortgage;
}

void AsterAccount::setPreviousMortgage(double previousMortgage) noexcept
{
    m_previousMortgage = previousMortgage;
}

double AsterAccount::previousCredit() const noexcept
{
    return m_previousCredit;
}

void AsterAccount::setPreviousCredit(double previousCredit) noexcept
{
    m_previousCredit = previousCredit;
}

double AsterAccount::previousDeposit() const noexcept
{
    return m_previousDeposit;
}

void AsterAccount::setPreviousDeposit(double previousDeposit) noexcept
{
    m_previousDeposit = previousDeposit;
}

double AsterAccount::previousBalance() const noexcept
{
    return m_previousBalance;
}

void AsterAccount::setPreviousBalance(double previousBalance) noexcept
{
    m_previousBalance = previousBalance;
}

double AsterAccount::previousMargin() const noexcept
{
    return m_previousMargin;
}

void AsterAccount::setPreviousMargin(double previousMargin) noexcept
{
    m_previousMargin = previousMargin;
}

double AsterAccount::balance() const noexcept
{
    return m_balance;
}

void AsterAccount::setBalance(double balance) noexcept
{
    m_balance = balance;
}

double AsterAccount::available() const noexcept
{
    return m_available;
}

void AsterAccount::setAvailable(double available) noexcept
{
    m_available = available;
}

double AsterAccount::withdrawQuota() const noexcept
{
    return m_withdrawQuota;
}

void AsterAccount::setWithdrawQuota(double withdrawQuota) noexcept
{
    m_withdrawQuota = withdrawQuota;
}

double AsterAccount::reserve() const noexcept
{
    return m_reserve;
}

void AsterAccount::setReserve(double reserve) noexcept
{
    m_reserve = reserve;
}

double AsterAccount::reserveBalance() const noexcept
{
    return m_reserveBalance;
}

void AsterAccount::setReserveBalance(double reserveBalance) noexcept
{
    m_reserveBalance = reserveBalance;
}

double AsterAccount::credit() const noexcept
{
    return m_credit;
}

void AsterAccount::setCredit(double credit) noexcept
{
    m_credit = credit;
}

double AsterAccount::mortgage() const noexcept
{
    return m_mortgage;
}

void AsterAccount::setMortgage(double mortgage) noexcept
{
    m_mortgage = mortgage;
}

double AsterAccount::deposit() const noexcept
{
    return m_deposit;
}

void AsterAccount::setDeposit(double deposit) noexcept
{
    m_deposit = deposit;
}

double AsterAccount::withdraw() const noexcept
{
    return m_withdraw;
}

void AsterAccount::setWithdraw(double withdraw) noexcept
{
    m_withdraw = withdraw;
}

double AsterAccount::interestBase() const noexcept
{
    return m_interestBase;
}

void AsterAccount::setInterestBase(double interestBase) noexcept
{
    m_interestBase = interestBase;
}

double AsterAccount::interest() const noexcept
{
    return m_interest;
}

void AsterAccount::setInterest(double interest) noexcept
{
    m_interest = interest;
}

double AsterAccount::cashIn() const noexcept
{
    return m_cashIn;
}

void AsterAccount::setCashIn(double cashIn) noexcept
{
    m_cashIn = cashIn;
}

double AsterAccount::margin() const noexcept
{
    return m_margin;
}

void AsterAccount::setMargin(double margin) noexcept
{
    m_margin = margin;
}

double AsterAccount::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterAccount::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

double AsterAccount::deliveryMargin() const noexcept
{
    return m_deliveryMargin;
}

void AsterAccount::setDeliveryMargin(double deliveryMargin) noexcept
{
    m_deliveryMargin = deliveryMargin;
}

double AsterAccount::exchangeDeliveryMargin() const noexcept
{
    return m_exchangeDeliveryMargin;
}

void AsterAccount::setExchangeDeliveryMargin(double exchangeDeliveryMargin) noexcept
{
    m_exchangeDeliveryMargin = exchangeDeliveryMargin;
}

double AsterAccount::frozenMargin() const noexcept
{
    return m_frozenMargin;
}

void AsterAccount::setFrozenMargin(double frozenMargin) noexcept
{
    m_frozenMargin = frozenMargin;
}

double AsterAccount::frozenCash() const noexcept
{
    return m_frozenCash;
}

void AsterAccount::setFrozenCash(double frozenCash) noexcept
{
    m_frozenCash = frozenCash;
}

double AsterAccount::frozenCommission() const noexcept
{
    return m_frozenCommission;
}

void AsterAccount::setFrozenCommission(double frozenCommission) noexcept
{
    m_frozenCommission = frozenCommission;
}

double AsterAccount::commission() const noexcept
{
    return m_commission;
}

void AsterAccount::setCommission(double commission) noexcept
{
    m_commission = commission;
}

double AsterAccount::closeProfit() const noexcept
{
    return m_closeProfit;
}

void AsterAccount::setCloseProfit(double closeProfit) noexcept
{
    m_closeProfit = closeProfit;
}

double AsterAccount::positionProfit() const noexcept
{
    return m_positionProfit;
}

void AsterAccount::setPositionProfit(double positionProfit) noexcept
{
    m_positionProfit = positionProfit;
}

double AsterAccount::previousFundMortgageIn() const noexcept
{
    return m_previousFundMortgageIn;
}

void AsterAccount::setPreviousFundMortgageIn(double previousFundMortgageIn) noexcept
{
    m_previousFundMortgageIn = previousFundMortgageIn;
}

double AsterAccount::previousFundMortgageOut() const noexcept
{
    return m_previousFundMortgageOut;
}

void AsterAccount::setPreviousFundMortgageOut(double previousFundMortgageOut) noexcept
{
    m_previousFundMortgageOut = previousFundMortgageOut;
}

double AsterAccount::fundMortgageIn() const noexcept
{
    return m_fundMortgageIn;
}

void AsterAccount::setFundMortgageIn(double fundMortgageIn) noexcept
{
    m_fundMortgageIn = fundMortgageIn;
}

double AsterAccount::fundMortgageOut() const noexcept
{
    return m_fundMortgageOut;
}

void AsterAccount::setFundMortgageOut(double fundMortgageOut) noexcept
{
    m_fundMortgageOut = fundMortgageOut;
}

double AsterAccount::fundMortgageAvailable() const noexcept
{
    return m_fundMortgageAvailable;
}

void AsterAccount::setFundMortgageAvailable(double fundMortgageAvailable) noexcept
{
    m_fundMortgageAvailable = fundMortgageAvailable;
}

double AsterAccount::mortgageableFund() const noexcept
{
    return m_mortgageableFund;
}

void AsterAccount::setMortgageableFund(double mortgageableFund) noexcept
{
    m_mortgageableFund = mortgageableFund;
}

double AsterAccount::specialProductMargin() const noexcept
{
    return m_specialProductMargin;
}

void AsterAccount::setSpecialProductMargin(double specialProductMargin) noexcept
{
    m_specialProductMargin = specialProductMargin;
}

double AsterAccount::specialProductFrozenMargin() const noexcept
{
    return m_specialProductFrozenMargin;
}

void AsterAccount::setSpecialProductFrozenMargin(double specialProductFrozenMargin) noexcept
{
    m_specialProductFrozenMargin = specialProductFrozenMargin;
}

double AsterAccount::specialProductCommission() const noexcept
{
    return m_specialProductCommission;
}

void AsterAccount::setSpecialProductCommission(double specialProductCommission) noexcept
{
    m_specialProductCommission = specialProductCommission;
}

double AsterAccount::specialProductFrozenCommission() const noexcept
{
    return m_specialProductFrozenCommission;
}

void AsterAccount::setSpecialProductFrozenCommission(double specialProductFrozenCommission) noexcept
{
    m_specialProductFrozenCommission = specialProductFrozenCommission;
}

double AsterAccount::specialProductPositionProfit() const noexcept
{
    return m_specialProductPositionProfit;
}

void AsterAccount::setSpecialProductPositionProfit(double specialProductPositionProfit) noexcept
{
    m_specialProductPositionProfit = specialProductPositionProfit;
}

double AsterAccount::specialProductCloseProfit() const noexcept
{
    return m_specialProductCloseProfit;
}

void AsterAccount::setSpecialProductCloseProfit(double specialProductCloseProfit) noexcept
{
    m_specialProductCloseProfit = specialProductCloseProfit;
}

double AsterAccount::specialProductPositionProfitByAlgorithm() const noexcept
{
    return m_specialProductPositionProfitByAlgorithm;
}

void AsterAccount::setSpecialProductPositionProfitByAlgorithm(double specialProductPositionProfitByAlgorithm) noexcept
{
    m_specialProductPositionProfitByAlgorithm = specialProductPositionProfitByAlgorithm;
}

double AsterAccount::specialProductExchangeMargin() const noexcept
{
    return m_specialProductExchangeMargin;
}

void AsterAccount::setSpecialProductExchangeMargin(double specialProductExchangeMargin) noexcept
{
    m_specialProductExchangeMargin = specialProductExchangeMargin;
}

double AsterAccount::frozenSwap() const noexcept
{
    return m_frozenSwap;
}

void AsterAccount::setFrozenSwap(double frozenSwap) noexcept
{
    m_frozenSwap = frozenSwap;
}

double AsterAccount::remainingSwap() const noexcept
{
    return m_remainingSwap;
}

void AsterAccount::setRemainingSwap(double remainingSwap) noexcept
{
    m_remainingSwap = remainingSwap;
}

AsterDate AsterAccount::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterAccount::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

int AsterAccount::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterAccount::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

bool AsterAccount::isValid() const noexcept
{
    if (!isValidCode(m_brokerId) || !isValidCode(m_accountId) || !isValidCode(m_currency) ||
        m_businessType <= Aster::BusinessType::Unknown || m_businessType > Aster::BusinessType::Stock ||
        !m_tradingDate.isValid() || m_settlementId < 0 || !std::isfinite(m_balance) || !std::isfinite(m_available))
    {
        return false;
    }
    return isNonNegativeOrMissing(m_previousMortgage) && isNonNegativeOrMissing(m_previousCredit) &&
           isNonNegativeOrMissing(m_previousDeposit) && !std::isinf(m_previousBalance) &&
           isNonNegativeOrMissing(m_previousMargin) && !std::isinf(m_withdrawQuota) &&
           isNonNegativeOrMissing(m_reserve) && isNonNegativeOrMissing(m_reserveBalance) &&
           isNonNegativeOrMissing(m_credit) && isNonNegativeOrMissing(m_mortgage) &&
           isNonNegativeOrMissing(m_deposit) && isNonNegativeOrMissing(m_withdraw) &&
           !std::isinf(m_interestBase) && !std::isinf(m_interest) && !std::isinf(m_cashIn) &&
           isNonNegativeOrMissing(m_margin) && isNonNegativeOrMissing(m_exchangeMargin) &&
           isNonNegativeOrMissing(m_deliveryMargin) && isNonNegativeOrMissing(m_exchangeDeliveryMargin) &&
           isNonNegativeOrMissing(m_frozenMargin) && isNonNegativeOrMissing(m_frozenCash) &&
           isNonNegativeOrMissing(m_frozenCommission) && isNonNegativeOrMissing(m_commission) &&
           !std::isinf(m_closeProfit) && !std::isinf(m_positionProfit) &&
           isNonNegativeOrMissing(m_previousFundMortgageIn) &&
           isNonNegativeOrMissing(m_previousFundMortgageOut) && isNonNegativeOrMissing(m_fundMortgageIn) &&
           isNonNegativeOrMissing(m_fundMortgageOut) && !std::isinf(m_fundMortgageAvailable) &&
           isNonNegativeOrMissing(m_mortgageableFund) && isNonNegativeOrMissing(m_specialProductMargin) &&
           isNonNegativeOrMissing(m_specialProductFrozenMargin) &&
           isNonNegativeOrMissing(m_specialProductCommission) &&
           isNonNegativeOrMissing(m_specialProductFrozenCommission) &&
           !std::isinf(m_specialProductPositionProfit) && !std::isinf(m_specialProductCloseProfit) &&
           !std::isinf(m_specialProductPositionProfitByAlgorithm) &&
           isNonNegativeOrMissing(m_specialProductExchangeMargin) && isNonNegativeOrMissing(m_frozenSwap) &&
           !std::isinf(m_remainingSwap);
}

bool AsterAccount::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_accountId.empty() && m_currency.empty() &&
           m_businessType == Aster::BusinessType::Unknown && m_tradingDate.isNull() && m_settlementId == 0 &&
           std::isnan(m_previousMortgage) && std::isnan(m_previousCredit) && std::isnan(m_previousDeposit) &&
           std::isnan(m_previousBalance) && std::isnan(m_previousMargin) && std::isnan(m_balance) &&
           std::isnan(m_available) && std::isnan(m_withdrawQuota) && std::isnan(m_reserve) &&
           std::isnan(m_reserveBalance) && std::isnan(m_credit) && std::isnan(m_mortgage) &&
           std::isnan(m_deposit) && std::isnan(m_withdraw) && std::isnan(m_interestBase) &&
           std::isnan(m_interest) && std::isnan(m_cashIn) && std::isnan(m_margin) &&
           std::isnan(m_exchangeMargin) && std::isnan(m_deliveryMargin) &&
           std::isnan(m_exchangeDeliveryMargin) && std::isnan(m_frozenMargin) && std::isnan(m_frozenCash) &&
           std::isnan(m_frozenCommission) && std::isnan(m_commission) && std::isnan(m_closeProfit) &&
           std::isnan(m_positionProfit) && std::isnan(m_previousFundMortgageIn) &&
           std::isnan(m_previousFundMortgageOut) && std::isnan(m_fundMortgageIn) &&
           std::isnan(m_fundMortgageOut) && std::isnan(m_fundMortgageAvailable) &&
           std::isnan(m_mortgageableFund) && std::isnan(m_specialProductMargin) &&
           std::isnan(m_specialProductFrozenMargin) && std::isnan(m_specialProductCommission) &&
           std::isnan(m_specialProductFrozenCommission) && std::isnan(m_specialProductPositionProfit) &&
           std::isnan(m_specialProductCloseProfit) && std::isnan(m_specialProductPositionProfitByAlgorithm) &&
           std::isnan(m_specialProductExchangeMargin) && std::isnan(m_frozenSwap) &&
           std::isnan(m_remainingSwap);
}

bool AsterAccount::hasMargin() const noexcept
{
    return isPositive(m_margin);
}

bool AsterAccount::hasFrozen() const noexcept
{
    return isPositive(m_frozenMargin) || isPositive(m_frozenCash) || isPositive(m_frozenCommission);
}

bool AsterAccount::hasAvailable() const noexcept
{
    return isPositive(m_available);
}

double AsterAccount::totalProfit() const noexcept
{
    const double result = m_closeProfit + m_positionProfit;
    return std::isfinite(result) ? result : std::numeric_limits<double>::quiet_NaN();
}

double AsterAccount::netProfit() const noexcept
{
    if (m_commission < 0.0)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double result = totalProfit() - m_commission;
    return std::isfinite(result) ? result : std::numeric_limits<double>::quiet_NaN();
}

double AsterAccount::netDeposit() const noexcept
{
    if (m_deposit < 0.0 || m_withdraw < 0.0)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double result = m_deposit - m_withdraw;
    return std::isfinite(result) ? result : std::numeric_limits<double>::quiet_NaN();
}

double AsterAccount::totalFrozen() const noexcept
{
    if (m_frozenMargin < 0.0 || m_frozenCash < 0.0 || m_frozenCommission < 0.0)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double result = m_frozenMargin + m_frozenCash + m_frozenCommission;
    return std::isfinite(result) ? result : std::numeric_limits<double>::quiet_NaN();
}

double AsterAccount::marginRatio() const noexcept
{
    if (!isPositive(m_balance) || m_margin < 0.0)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double result = m_margin / m_balance;
    return std::isfinite(result) ? result : std::numeric_limits<double>::quiet_NaN();
}

double AsterAccount::availableRatio() const noexcept
{
    if (!isPositive(m_balance))
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double result = m_available / m_balance;
    return std::isfinite(result) ? result : std::numeric_limits<double>::quiet_NaN();
}

void AsterAccount::clear()
{
    *this = AsterAccount();
}

bool AsterAccount::isValidCode(const std::string& code) noexcept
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

bool AsterAccount::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}

bool AsterAccount::isPositive(double value) noexcept
{
    return std::isfinite(value) && value > 0.0;
}
