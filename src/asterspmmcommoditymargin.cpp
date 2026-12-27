#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterspmmcommoditymargin.h"

AsterSpmmCommodityMargin::AsterSpmmCommodityMargin()
    : m_exchangeCode()
    , m_brokerId()
    , m_investorId()
    , m_commodityId()
    , m_marginBeforeDiscount(std::numeric_limits<double>::quiet_NaN())
    , m_marginNoDiscount(std::numeric_limits<double>::quiet_NaN())
    , m_longPositionRisk(std::numeric_limits<double>::quiet_NaN())
    , m_longOpenFrozenRisk(std::numeric_limits<double>::quiet_NaN())
    , m_longCloseFrozenRisk(std::numeric_limits<double>::quiet_NaN())
    , m_shortPositionRisk(std::numeric_limits<double>::quiet_NaN())
    , m_shortOpenFrozenRisk(std::numeric_limits<double>::quiet_NaN())
    , m_shortCloseFrozenRisk(std::numeric_limits<double>::quiet_NaN())
    , m_intraCommodityRate(std::numeric_limits<double>::quiet_NaN())
    , m_optionDiscountRate(std::numeric_limits<double>::quiet_NaN())
    , m_positionDiscount(std::numeric_limits<double>::quiet_NaN())
    , m_openFrozenDiscount(std::numeric_limits<double>::quiet_NaN())
    , m_netRisk(std::numeric_limits<double>::quiet_NaN())
    , m_closeFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCommission(std::numeric_limits<double>::quiet_NaN())
    , m_commission(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCash(std::numeric_limits<double>::quiet_NaN())
    , m_cashIn(std::numeric_limits<double>::quiet_NaN())
    , m_strikeFrozenMargin(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterSpmmCommodityMargin::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterSpmmCommodityMargin::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterSpmmCommodityMargin::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterSpmmCommodityMargin::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterSpmmCommodityMargin::investorId() const noexcept
{
    return m_investorId;
}

void AsterSpmmCommodityMargin::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterSpmmCommodityMargin::commodityId() const noexcept
{
    return m_commodityId;
}

void AsterSpmmCommodityMargin::setCommodityId(const std::string& commodityId)
{
    m_commodityId = commodityId;
}

double AsterSpmmCommodityMargin::marginBeforeDiscount() const noexcept
{
    return m_marginBeforeDiscount;
}

void AsterSpmmCommodityMargin::setMarginBeforeDiscount(double marginBeforeDiscount) noexcept
{
    m_marginBeforeDiscount = marginBeforeDiscount;
}

double AsterSpmmCommodityMargin::marginNoDiscount() const noexcept
{
    return m_marginNoDiscount;
}

void AsterSpmmCommodityMargin::setMarginNoDiscount(double marginNoDiscount) noexcept
{
    m_marginNoDiscount = marginNoDiscount;
}

double AsterSpmmCommodityMargin::longPositionRisk() const noexcept
{
    return m_longPositionRisk;
}

void AsterSpmmCommodityMargin::setLongPositionRisk(double longPositionRisk) noexcept
{
    m_longPositionRisk = longPositionRisk;
}

double AsterSpmmCommodityMargin::longOpenFrozenRisk() const noexcept
{
    return m_longOpenFrozenRisk;
}

void AsterSpmmCommodityMargin::setLongOpenFrozenRisk(double longOpenFrozenRisk) noexcept
{
    m_longOpenFrozenRisk = longOpenFrozenRisk;
}

double AsterSpmmCommodityMargin::longCloseFrozenRisk() const noexcept
{
    return m_longCloseFrozenRisk;
}

void AsterSpmmCommodityMargin::setLongCloseFrozenRisk(double longCloseFrozenRisk) noexcept
{
    m_longCloseFrozenRisk = longCloseFrozenRisk;
}

double AsterSpmmCommodityMargin::shortPositionRisk() const noexcept
{
    return m_shortPositionRisk;
}

void AsterSpmmCommodityMargin::setShortPositionRisk(double shortPositionRisk) noexcept
{
    m_shortPositionRisk = shortPositionRisk;
}

double AsterSpmmCommodityMargin::shortOpenFrozenRisk() const noexcept
{
    return m_shortOpenFrozenRisk;
}

void AsterSpmmCommodityMargin::setShortOpenFrozenRisk(double shortOpenFrozenRisk) noexcept
{
    m_shortOpenFrozenRisk = shortOpenFrozenRisk;
}

double AsterSpmmCommodityMargin::shortCloseFrozenRisk() const noexcept
{
    return m_shortCloseFrozenRisk;
}

void AsterSpmmCommodityMargin::setShortCloseFrozenRisk(double shortCloseFrozenRisk) noexcept
{
    m_shortCloseFrozenRisk = shortCloseFrozenRisk;
}

double AsterSpmmCommodityMargin::intraCommodityRate() const noexcept
{
    return m_intraCommodityRate;
}

void AsterSpmmCommodityMargin::setIntraCommodityRate(double intraCommodityRate) noexcept
{
    m_intraCommodityRate = intraCommodityRate;
}

double AsterSpmmCommodityMargin::optionDiscountRate() const noexcept
{
    return m_optionDiscountRate;
}

void AsterSpmmCommodityMargin::setOptionDiscountRate(double optionDiscountRate) noexcept
{
    m_optionDiscountRate = optionDiscountRate;
}

double AsterSpmmCommodityMargin::positionDiscount() const noexcept
{
    return m_positionDiscount;
}

void AsterSpmmCommodityMargin::setPositionDiscount(double positionDiscount) noexcept
{
    m_positionDiscount = positionDiscount;
}

double AsterSpmmCommodityMargin::openFrozenDiscount() const noexcept
{
    return m_openFrozenDiscount;
}

void AsterSpmmCommodityMargin::setOpenFrozenDiscount(double openFrozenDiscount) noexcept
{
    m_openFrozenDiscount = openFrozenDiscount;
}

double AsterSpmmCommodityMargin::netRisk() const noexcept
{
    return m_netRisk;
}

void AsterSpmmCommodityMargin::setNetRisk(double netRisk) noexcept
{
    m_netRisk = netRisk;
}

double AsterSpmmCommodityMargin::closeFrozenMargin() const noexcept
{
    return m_closeFrozenMargin;
}

void AsterSpmmCommodityMargin::setCloseFrozenMargin(double closeFrozenMargin) noexcept
{
    m_closeFrozenMargin = closeFrozenMargin;
}

double AsterSpmmCommodityMargin::frozenCommission() const noexcept
{
    return m_frozenCommission;
}

void AsterSpmmCommodityMargin::setFrozenCommission(double frozenCommission) noexcept
{
    m_frozenCommission = frozenCommission;
}

double AsterSpmmCommodityMargin::commission() const noexcept
{
    return m_commission;
}

void AsterSpmmCommodityMargin::setCommission(double commission) noexcept
{
    m_commission = commission;
}

double AsterSpmmCommodityMargin::frozenCash() const noexcept
{
    return m_frozenCash;
}

void AsterSpmmCommodityMargin::setFrozenCash(double frozenCash) noexcept
{
    m_frozenCash = frozenCash;
}

double AsterSpmmCommodityMargin::cashIn() const noexcept
{
    return m_cashIn;
}

void AsterSpmmCommodityMargin::setCashIn(double cashIn) noexcept
{
    m_cashIn = cashIn;
}

double AsterSpmmCommodityMargin::strikeFrozenMargin() const noexcept
{
    return m_strikeFrozenMargin;
}

void AsterSpmmCommodityMargin::setStrikeFrozenMargin(double strikeFrozenMargin) noexcept
{
    m_strikeFrozenMargin = strikeFrozenMargin;
}

bool AsterSpmmCommodityMargin::isValid() const noexcept
{
    return Aster::isValidCtpCode(m_exchangeCode, 8) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_commodityId, 40) &&
           isNonNegativeOrMissing(m_marginBeforeDiscount) &&
           isNonNegativeOrMissing(m_marginNoDiscount) &&
           isNonNegativeOrMissing(m_longPositionRisk) &&
           isNonNegativeOrMissing(m_longOpenFrozenRisk) &&
           isNonNegativeOrMissing(m_longCloseFrozenRisk) &&
           isNonNegativeOrMissing(m_shortPositionRisk) &&
           isNonNegativeOrMissing(m_shortOpenFrozenRisk) &&
           isNonNegativeOrMissing(m_shortCloseFrozenRisk) &&
           isNonNegativeOrMissing(m_intraCommodityRate) &&
           isNonNegativeOrMissing(m_optionDiscountRate) &&
           isNonNegativeOrMissing(m_positionDiscount) &&
           isNonNegativeOrMissing(m_openFrozenDiscount) &&
           std::isfinite(m_netRisk) &&
           isNonNegativeOrMissing(m_closeFrozenMargin) &&
           isNonNegativeOrMissing(m_frozenCommission) &&
           isNonNegativeOrMissing(m_commission) &&
           isNonNegativeOrMissing(m_frozenCash) &&
           !std::isinf(m_cashIn) &&
           isNonNegativeOrMissing(m_strikeFrozenMargin);
}

bool AsterSpmmCommodityMargin::isEmpty() const noexcept
{
    return m_exchangeCode.empty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_commodityId.empty() &&
           std::isnan(m_marginBeforeDiscount) &&
           std::isnan(m_marginNoDiscount) &&
           std::isnan(m_longPositionRisk) &&
           std::isnan(m_longOpenFrozenRisk) &&
           std::isnan(m_longCloseFrozenRisk) &&
           std::isnan(m_shortPositionRisk) &&
           std::isnan(m_shortOpenFrozenRisk) &&
           std::isnan(m_shortCloseFrozenRisk) &&
           std::isnan(m_intraCommodityRate) &&
           std::isnan(m_optionDiscountRate) &&
           std::isnan(m_positionDiscount) &&
           std::isnan(m_openFrozenDiscount) &&
           std::isnan(m_netRisk) &&
           std::isnan(m_closeFrozenMargin) &&
           std::isnan(m_frozenCommission) &&
           std::isnan(m_commission) &&
           std::isnan(m_frozenCash) &&
           std::isnan(m_cashIn) &&
           std::isnan(m_strikeFrozenMargin);
}

void AsterSpmmCommodityMargin::clear()
{
    *this = AsterSpmmCommodityMargin();
}

bool AsterSpmmCommodityMargin::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
