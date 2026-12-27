#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterinvestorproductgroupmargin.h"

AsterInvestorProductGroupMargin::AsterInvestorProductGroupMargin()
    : m_brokerId()
    , m_investorId()
    , m_exchangeCode()
    , m_investUnitId()
    , m_productGroupId()
    , m_tradingDate()
    , m_settlementId(0)
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_frozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_longFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_shortFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_margin(std::numeric_limits<double>::quiet_NaN())
    , m_longMargin(std::numeric_limits<double>::quiet_NaN())
    , m_shortMargin(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_longExchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_shortExchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_closeProfit(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCommission(std::numeric_limits<double>::quiet_NaN())
    , m_commission(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCash(std::numeric_limits<double>::quiet_NaN())
    , m_cashIn(std::numeric_limits<double>::quiet_NaN())
    , m_positionProfit(std::numeric_limits<double>::quiet_NaN())
    , m_offsetAmount(std::numeric_limits<double>::quiet_NaN())
    , m_longOffsetAmount(std::numeric_limits<double>::quiet_NaN())
    , m_shortOffsetAmount(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeOffsetAmount(std::numeric_limits<double>::quiet_NaN())
    , m_longExchangeOffsetAmount(std::numeric_limits<double>::quiet_NaN())
    , m_shortExchangeOffsetAmount(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterInvestorProductGroupMargin::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterInvestorProductGroupMargin::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterInvestorProductGroupMargin::investorId() const noexcept
{
    return m_investorId;
}

void AsterInvestorProductGroupMargin::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterInvestorProductGroupMargin::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterInvestorProductGroupMargin::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterInvestorProductGroupMargin::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterInvestorProductGroupMargin::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterInvestorProductGroupMargin::productGroupId() const noexcept
{
    return m_productGroupId;
}

void AsterInvestorProductGroupMargin::setProductGroupId(const std::string& productGroupId)
{
    m_productGroupId = productGroupId;
}

const AsterDate& AsterInvestorProductGroupMargin::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterInvestorProductGroupMargin::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

int AsterInvestorProductGroupMargin::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterInvestorProductGroupMargin::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

Aster::HedgeFlag AsterInvestorProductGroupMargin::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterInvestorProductGroupMargin::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

double AsterInvestorProductGroupMargin::frozenMargin() const noexcept
{
    return m_frozenMargin;
}

void AsterInvestorProductGroupMargin::setFrozenMargin(double frozenMargin) noexcept
{
    m_frozenMargin = frozenMargin;
}

double AsterInvestorProductGroupMargin::longFrozenMargin() const noexcept
{
    return m_longFrozenMargin;
}

void AsterInvestorProductGroupMargin::setLongFrozenMargin(double longFrozenMargin) noexcept
{
    m_longFrozenMargin = longFrozenMargin;
}

double AsterInvestorProductGroupMargin::shortFrozenMargin() const noexcept
{
    return m_shortFrozenMargin;
}

void AsterInvestorProductGroupMargin::setShortFrozenMargin(double shortFrozenMargin) noexcept
{
    m_shortFrozenMargin = shortFrozenMargin;
}

double AsterInvestorProductGroupMargin::margin() const noexcept
{
    return m_margin;
}

void AsterInvestorProductGroupMargin::setMargin(double margin) noexcept
{
    m_margin = margin;
}

double AsterInvestorProductGroupMargin::longMargin() const noexcept
{
    return m_longMargin;
}

void AsterInvestorProductGroupMargin::setLongMargin(double longMargin) noexcept
{
    m_longMargin = longMargin;
}

double AsterInvestorProductGroupMargin::shortMargin() const noexcept
{
    return m_shortMargin;
}

void AsterInvestorProductGroupMargin::setShortMargin(double shortMargin) noexcept
{
    m_shortMargin = shortMargin;
}

double AsterInvestorProductGroupMargin::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterInvestorProductGroupMargin::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

double AsterInvestorProductGroupMargin::longExchangeMargin() const noexcept
{
    return m_longExchangeMargin;
}

void AsterInvestorProductGroupMargin::setLongExchangeMargin(double longExchangeMargin) noexcept
{
    m_longExchangeMargin = longExchangeMargin;
}

double AsterInvestorProductGroupMargin::shortExchangeMargin() const noexcept
{
    return m_shortExchangeMargin;
}

void AsterInvestorProductGroupMargin::setShortExchangeMargin(double shortExchangeMargin) noexcept
{
    m_shortExchangeMargin = shortExchangeMargin;
}

double AsterInvestorProductGroupMargin::closeProfit() const noexcept
{
    return m_closeProfit;
}

void AsterInvestorProductGroupMargin::setCloseProfit(double closeProfit) noexcept
{
    m_closeProfit = closeProfit;
}

double AsterInvestorProductGroupMargin::frozenCommission() const noexcept
{
    return m_frozenCommission;
}

void AsterInvestorProductGroupMargin::setFrozenCommission(double frozenCommission) noexcept
{
    m_frozenCommission = frozenCommission;
}

double AsterInvestorProductGroupMargin::commission() const noexcept
{
    return m_commission;
}

void AsterInvestorProductGroupMargin::setCommission(double commission) noexcept
{
    m_commission = commission;
}

double AsterInvestorProductGroupMargin::frozenCash() const noexcept
{
    return m_frozenCash;
}

void AsterInvestorProductGroupMargin::setFrozenCash(double frozenCash) noexcept
{
    m_frozenCash = frozenCash;
}

double AsterInvestorProductGroupMargin::cashIn() const noexcept
{
    return m_cashIn;
}

void AsterInvestorProductGroupMargin::setCashIn(double cashIn) noexcept
{
    m_cashIn = cashIn;
}

double AsterInvestorProductGroupMargin::positionProfit() const noexcept
{
    return m_positionProfit;
}

void AsterInvestorProductGroupMargin::setPositionProfit(double positionProfit) noexcept
{
    m_positionProfit = positionProfit;
}

double AsterInvestorProductGroupMargin::offsetAmount() const noexcept
{
    return m_offsetAmount;
}

void AsterInvestorProductGroupMargin::setOffsetAmount(double offsetAmount) noexcept
{
    m_offsetAmount = offsetAmount;
}

double AsterInvestorProductGroupMargin::longOffsetAmount() const noexcept
{
    return m_longOffsetAmount;
}

void AsterInvestorProductGroupMargin::setLongOffsetAmount(double longOffsetAmount) noexcept
{
    m_longOffsetAmount = longOffsetAmount;
}

double AsterInvestorProductGroupMargin::shortOffsetAmount() const noexcept
{
    return m_shortOffsetAmount;
}

void AsterInvestorProductGroupMargin::setShortOffsetAmount(double shortOffsetAmount) noexcept
{
    m_shortOffsetAmount = shortOffsetAmount;
}

double AsterInvestorProductGroupMargin::exchangeOffsetAmount() const noexcept
{
    return m_exchangeOffsetAmount;
}

void AsterInvestorProductGroupMargin::setExchangeOffsetAmount(double exchangeOffsetAmount) noexcept
{
    m_exchangeOffsetAmount = exchangeOffsetAmount;
}

double AsterInvestorProductGroupMargin::longExchangeOffsetAmount() const noexcept
{
    return m_longExchangeOffsetAmount;
}

void AsterInvestorProductGroupMargin::setLongExchangeOffsetAmount(double longExchangeOffsetAmount) noexcept
{
    m_longExchangeOffsetAmount = longExchangeOffsetAmount;
}

double AsterInvestorProductGroupMargin::shortExchangeOffsetAmount() const noexcept
{
    return m_shortExchangeOffsetAmount;
}

void AsterInvestorProductGroupMargin::setShortExchangeOffsetAmount(double shortExchangeOffsetAmount) noexcept
{
    m_shortExchangeOffsetAmount = shortExchangeOffsetAmount;
}

bool AsterInvestorProductGroupMargin::isValid() const noexcept
{
    return m_settlementId >= 0 &&
           m_hedgeFlag > Aster::HedgeFlag::Unknown &&
           m_hedgeFlag <= Aster::HedgeFlag::HedgeSpec &&
           isNonNegativeOrMissing(m_frozenMargin) &&
           isNonNegativeOrMissing(m_longFrozenMargin) &&
           isNonNegativeOrMissing(m_shortFrozenMargin) &&
           std::isfinite(m_margin) &&
           isNonNegativeOrMissing(m_longMargin) &&
           isNonNegativeOrMissing(m_shortMargin) &&
           isNonNegativeOrMissing(m_exchangeMargin) &&
           isNonNegativeOrMissing(m_longExchangeMargin) &&
           isNonNegativeOrMissing(m_shortExchangeMargin) &&
           !std::isinf(m_closeProfit) &&
           isNonNegativeOrMissing(m_frozenCommission) &&
           isNonNegativeOrMissing(m_commission) &&
           isNonNegativeOrMissing(m_frozenCash) &&
           !std::isinf(m_cashIn) &&
           !std::isinf(m_positionProfit) &&
           isNonNegativeOrMissing(m_offsetAmount) &&
           isNonNegativeOrMissing(m_longOffsetAmount) &&
           isNonNegativeOrMissing(m_shortOffsetAmount) &&
           isNonNegativeOrMissing(m_exchangeOffsetAmount) &&
           isNonNegativeOrMissing(m_longExchangeOffsetAmount) &&
           isNonNegativeOrMissing(m_shortExchangeOffsetAmount) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_exchangeCode, 8) &&
           m_productGroupId.find_first_not_of(" \t\r\n\f\v") != std::string::npos &&
           m_tradingDate.isValid() &&
           m_margin >= 0.0;
}

bool AsterInvestorProductGroupMargin::isEmpty() const noexcept
{
    return m_brokerId.empty() &&
           m_investorId.empty() &&
           m_exchangeCode.empty() &&
           m_investUnitId.empty() &&
           m_productGroupId.empty() &&
           m_tradingDate.isNull() &&
           m_settlementId == 0 &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           std::isnan(m_frozenMargin) &&
           std::isnan(m_longFrozenMargin) &&
           std::isnan(m_shortFrozenMargin) &&
           std::isnan(m_margin) &&
           std::isnan(m_longMargin) &&
           std::isnan(m_shortMargin) &&
           std::isnan(m_exchangeMargin) &&
           std::isnan(m_longExchangeMargin) &&
           std::isnan(m_shortExchangeMargin) &&
           std::isnan(m_closeProfit) &&
           std::isnan(m_frozenCommission) &&
           std::isnan(m_commission) &&
           std::isnan(m_frozenCash) &&
           std::isnan(m_cashIn) &&
           std::isnan(m_positionProfit) &&
           std::isnan(m_offsetAmount) &&
           std::isnan(m_longOffsetAmount) &&
           std::isnan(m_shortOffsetAmount) &&
           std::isnan(m_exchangeOffsetAmount) &&
           std::isnan(m_longExchangeOffsetAmount) &&
           std::isnan(m_shortExchangeOffsetAmount);
}

void AsterInvestorProductGroupMargin::clear()
{
    *this = AsterInvestorProductGroupMargin();
}

bool AsterInvestorProductGroupMargin::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
