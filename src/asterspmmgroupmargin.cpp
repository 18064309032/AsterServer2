#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterspmmgroupmargin.h"

AsterSpmmGroupMargin::AsterSpmmGroupMargin()
    : m_exchangeCode()
    , m_brokerId()
    , m_investorId()
    , m_commodityGroupId()
    , m_marginBeforeDiscount(std::numeric_limits<double>::quiet_NaN())
    , m_marginNoDiscount(std::numeric_limits<double>::quiet_NaN())
    , m_longRisk(std::numeric_limits<double>::quiet_NaN())
    , m_shortRisk(std::numeric_limits<double>::quiet_NaN())
    , m_closeFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_interCommodityRate(std::numeric_limits<double>::quiet_NaN())
    , m_minimumMarginRatio(std::numeric_limits<double>::quiet_NaN())
    , m_adjustRatio(std::numeric_limits<double>::quiet_NaN())
    , m_intraCommodityDiscount(std::numeric_limits<double>::quiet_NaN())
    , m_interCommodityDiscount(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_investorMargin(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCommission(std::numeric_limits<double>::quiet_NaN())
    , m_commission(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCash(std::numeric_limits<double>::quiet_NaN())
    , m_cashIn(std::numeric_limits<double>::quiet_NaN())
    , m_strikeFrozenMargin(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterSpmmGroupMargin::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterSpmmGroupMargin::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterSpmmGroupMargin::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterSpmmGroupMargin::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterSpmmGroupMargin::investorId() const noexcept
{
    return m_investorId;
}

void AsterSpmmGroupMargin::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterSpmmGroupMargin::commodityGroupId() const noexcept
{
    return m_commodityGroupId;
}

void AsterSpmmGroupMargin::setCommodityGroupId(const std::string& commodityGroupId)
{
    m_commodityGroupId = commodityGroupId;
}

double AsterSpmmGroupMargin::marginBeforeDiscount() const noexcept
{
    return m_marginBeforeDiscount;
}

void AsterSpmmGroupMargin::setMarginBeforeDiscount(double marginBeforeDiscount) noexcept
{
    m_marginBeforeDiscount = marginBeforeDiscount;
}

double AsterSpmmGroupMargin::marginNoDiscount() const noexcept
{
    return m_marginNoDiscount;
}

void AsterSpmmGroupMargin::setMarginNoDiscount(double marginNoDiscount) noexcept
{
    m_marginNoDiscount = marginNoDiscount;
}

double AsterSpmmGroupMargin::longRisk() const noexcept
{
    return m_longRisk;
}

void AsterSpmmGroupMargin::setLongRisk(double longRisk) noexcept
{
    m_longRisk = longRisk;
}

double AsterSpmmGroupMargin::shortRisk() const noexcept
{
    return m_shortRisk;
}

void AsterSpmmGroupMargin::setShortRisk(double shortRisk) noexcept
{
    m_shortRisk = shortRisk;
}

double AsterSpmmGroupMargin::closeFrozenMargin() const noexcept
{
    return m_closeFrozenMargin;
}

void AsterSpmmGroupMargin::setCloseFrozenMargin(double closeFrozenMargin) noexcept
{
    m_closeFrozenMargin = closeFrozenMargin;
}

double AsterSpmmGroupMargin::interCommodityRate() const noexcept
{
    return m_interCommodityRate;
}

void AsterSpmmGroupMargin::setInterCommodityRate(double interCommodityRate) noexcept
{
    m_interCommodityRate = interCommodityRate;
}

double AsterSpmmGroupMargin::minimumMarginRatio() const noexcept
{
    return m_minimumMarginRatio;
}

void AsterSpmmGroupMargin::setMinimumMarginRatio(double minimumMarginRatio) noexcept
{
    m_minimumMarginRatio = minimumMarginRatio;
}

double AsterSpmmGroupMargin::adjustRatio() const noexcept
{
    return m_adjustRatio;
}

void AsterSpmmGroupMargin::setAdjustRatio(double adjustRatio) noexcept
{
    m_adjustRatio = adjustRatio;
}

double AsterSpmmGroupMargin::intraCommodityDiscount() const noexcept
{
    return m_intraCommodityDiscount;
}

void AsterSpmmGroupMargin::setIntraCommodityDiscount(double intraCommodityDiscount) noexcept
{
    m_intraCommodityDiscount = intraCommodityDiscount;
}

double AsterSpmmGroupMargin::interCommodityDiscount() const noexcept
{
    return m_interCommodityDiscount;
}

void AsterSpmmGroupMargin::setInterCommodityDiscount(double interCommodityDiscount) noexcept
{
    m_interCommodityDiscount = interCommodityDiscount;
}

double AsterSpmmGroupMargin::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterSpmmGroupMargin::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

double AsterSpmmGroupMargin::investorMargin() const noexcept
{
    return m_investorMargin;
}

void AsterSpmmGroupMargin::setInvestorMargin(double investorMargin) noexcept
{
    m_investorMargin = investorMargin;
}

double AsterSpmmGroupMargin::frozenCommission() const noexcept
{
    return m_frozenCommission;
}

void AsterSpmmGroupMargin::setFrozenCommission(double frozenCommission) noexcept
{
    m_frozenCommission = frozenCommission;
}

double AsterSpmmGroupMargin::commission() const noexcept
{
    return m_commission;
}

void AsterSpmmGroupMargin::setCommission(double commission) noexcept
{
    m_commission = commission;
}

double AsterSpmmGroupMargin::frozenCash() const noexcept
{
    return m_frozenCash;
}

void AsterSpmmGroupMargin::setFrozenCash(double frozenCash) noexcept
{
    m_frozenCash = frozenCash;
}

double AsterSpmmGroupMargin::cashIn() const noexcept
{
    return m_cashIn;
}

void AsterSpmmGroupMargin::setCashIn(double cashIn) noexcept
{
    m_cashIn = cashIn;
}

double AsterSpmmGroupMargin::strikeFrozenMargin() const noexcept
{
    return m_strikeFrozenMargin;
}

void AsterSpmmGroupMargin::setStrikeFrozenMargin(double strikeFrozenMargin) noexcept
{
    m_strikeFrozenMargin = strikeFrozenMargin;
}

bool AsterSpmmGroupMargin::isValid() const noexcept
{
    return Aster::isValidCtpCode(m_exchangeCode, 8) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_commodityGroupId, 40) &&
           isNonNegativeOrMissing(m_marginBeforeDiscount) &&
           isNonNegativeOrMissing(m_marginNoDiscount) &&
           isNonNegativeOrMissing(m_longRisk) &&
           isNonNegativeOrMissing(m_shortRisk) &&
           isNonNegativeOrMissing(m_closeFrozenMargin) &&
           isNonNegativeOrMissing(m_interCommodityRate) &&
           isNonNegativeOrMissing(m_minimumMarginRatio) &&
           isNonNegativeOrMissing(m_adjustRatio) &&
           isNonNegativeOrMissing(m_intraCommodityDiscount) &&
           isNonNegativeOrMissing(m_interCommodityDiscount) &&
           isNonNegativeOrMissing(m_exchangeMargin) &&
           std::isfinite(m_investorMargin) && m_investorMargin >= 0.0 &&
           isNonNegativeOrMissing(m_frozenCommission) &&
           isNonNegativeOrMissing(m_commission) &&
           isNonNegativeOrMissing(m_frozenCash) &&
           !std::isinf(m_cashIn) &&
           isNonNegativeOrMissing(m_strikeFrozenMargin);
}

bool AsterSpmmGroupMargin::isEmpty() const noexcept
{
    return m_exchangeCode.empty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_commodityGroupId.empty() &&
           std::isnan(m_marginBeforeDiscount) &&
           std::isnan(m_marginNoDiscount) &&
           std::isnan(m_longRisk) &&
           std::isnan(m_shortRisk) &&
           std::isnan(m_closeFrozenMargin) &&
           std::isnan(m_interCommodityRate) &&
           std::isnan(m_minimumMarginRatio) &&
           std::isnan(m_adjustRatio) &&
           std::isnan(m_intraCommodityDiscount) &&
           std::isnan(m_interCommodityDiscount) &&
           std::isnan(m_exchangeMargin) &&
           std::isnan(m_investorMargin) &&
           std::isnan(m_frozenCommission) &&
           std::isnan(m_commission) &&
           std::isnan(m_frozenCash) &&
           std::isnan(m_cashIn) &&
           std::isnan(m_strikeFrozenMargin);
}

void AsterSpmmGroupMargin::clear()
{
    *this = AsterSpmmGroupMargin();
}

bool AsterSpmmGroupMargin::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
