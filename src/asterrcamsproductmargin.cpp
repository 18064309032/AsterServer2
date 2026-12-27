#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterrcamsproductmargin.h"

AsterRcamsProductMargin::AsterRcamsProductMargin()
    : m_exchangeCode()
    , m_brokerId()
    , m_investorId()
    , m_combinationProductCode()
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_productGroupId()
    , m_riskBeforeDiscount(std::numeric_limits<double>::quiet_NaN())
    , m_intraInstrumentRisk(std::numeric_limits<double>::quiet_NaN())
    , m_buyPositionRisk(std::numeric_limits<double>::quiet_NaN())
    , m_sellPositionRisk(std::numeric_limits<double>::quiet_NaN())
    , m_intraProductRisk(std::numeric_limits<double>::quiet_NaN())
    , m_netRisk(std::numeric_limits<double>::quiet_NaN())
    , m_interProductRisk(std::numeric_limits<double>::quiet_NaN())
    , m_shortOptionRiskAdjustment(std::numeric_limits<double>::quiet_NaN())
    , m_optionRoyalty(std::numeric_limits<double>::quiet_NaN())
    , m_largeSideCloseFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_combinationCloseFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_closeFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_largeSideOpenFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_deliveryOpenFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_openFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_frozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_largeSideExchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_deliveryExchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_combinationExchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_margin(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterRcamsProductMargin::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterRcamsProductMargin::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterRcamsProductMargin::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterRcamsProductMargin::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterRcamsProductMargin::investorId() const noexcept
{
    return m_investorId;
}

void AsterRcamsProductMargin::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterRcamsProductMargin::combinationProductCode() const noexcept
{
    return m_combinationProductCode;
}

void AsterRcamsProductMargin::setCombinationProductCode(const std::string& combinationProductCode)
{
    m_combinationProductCode = combinationProductCode;
}

Aster::HedgeFlag AsterRcamsProductMargin::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterRcamsProductMargin::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

const std::string& AsterRcamsProductMargin::productGroupId() const noexcept
{
    return m_productGroupId;
}

void AsterRcamsProductMargin::setProductGroupId(const std::string& productGroupId)
{
    m_productGroupId = productGroupId;
}

double AsterRcamsProductMargin::riskBeforeDiscount() const noexcept
{
    return m_riskBeforeDiscount;
}

void AsterRcamsProductMargin::setRiskBeforeDiscount(double riskBeforeDiscount) noexcept
{
    m_riskBeforeDiscount = riskBeforeDiscount;
}

double AsterRcamsProductMargin::intraInstrumentRisk() const noexcept
{
    return m_intraInstrumentRisk;
}

void AsterRcamsProductMargin::setIntraInstrumentRisk(double intraInstrumentRisk) noexcept
{
    m_intraInstrumentRisk = intraInstrumentRisk;
}

double AsterRcamsProductMargin::buyPositionRisk() const noexcept
{
    return m_buyPositionRisk;
}

void AsterRcamsProductMargin::setBuyPositionRisk(double buyPositionRisk) noexcept
{
    m_buyPositionRisk = buyPositionRisk;
}

double AsterRcamsProductMargin::sellPositionRisk() const noexcept
{
    return m_sellPositionRisk;
}

void AsterRcamsProductMargin::setSellPositionRisk(double sellPositionRisk) noexcept
{
    m_sellPositionRisk = sellPositionRisk;
}

double AsterRcamsProductMargin::intraProductRisk() const noexcept
{
    return m_intraProductRisk;
}

void AsterRcamsProductMargin::setIntraProductRisk(double intraProductRisk) noexcept
{
    m_intraProductRisk = intraProductRisk;
}

double AsterRcamsProductMargin::netRisk() const noexcept
{
    return m_netRisk;
}

void AsterRcamsProductMargin::setNetRisk(double netRisk) noexcept
{
    m_netRisk = netRisk;
}

double AsterRcamsProductMargin::interProductRisk() const noexcept
{
    return m_interProductRisk;
}

void AsterRcamsProductMargin::setInterProductRisk(double interProductRisk) noexcept
{
    m_interProductRisk = interProductRisk;
}

double AsterRcamsProductMargin::shortOptionRiskAdjustment() const noexcept
{
    return m_shortOptionRiskAdjustment;
}

void AsterRcamsProductMargin::setShortOptionRiskAdjustment(double shortOptionRiskAdjustment) noexcept
{
    m_shortOptionRiskAdjustment = shortOptionRiskAdjustment;
}

double AsterRcamsProductMargin::optionRoyalty() const noexcept
{
    return m_optionRoyalty;
}

void AsterRcamsProductMargin::setOptionRoyalty(double optionRoyalty) noexcept
{
    m_optionRoyalty = optionRoyalty;
}

double AsterRcamsProductMargin::largeSideCloseFrozenMargin() const noexcept
{
    return m_largeSideCloseFrozenMargin;
}

void AsterRcamsProductMargin::setLargeSideCloseFrozenMargin(double largeSideCloseFrozenMargin) noexcept
{
    m_largeSideCloseFrozenMargin = largeSideCloseFrozenMargin;
}

double AsterRcamsProductMargin::combinationCloseFrozenMargin() const noexcept
{
    return m_combinationCloseFrozenMargin;
}

void AsterRcamsProductMargin::setCombinationCloseFrozenMargin(double combinationCloseFrozenMargin) noexcept
{
    m_combinationCloseFrozenMargin = combinationCloseFrozenMargin;
}

double AsterRcamsProductMargin::closeFrozenMargin() const noexcept
{
    return m_closeFrozenMargin;
}

void AsterRcamsProductMargin::setCloseFrozenMargin(double closeFrozenMargin) noexcept
{
    m_closeFrozenMargin = closeFrozenMargin;
}

double AsterRcamsProductMargin::largeSideOpenFrozenMargin() const noexcept
{
    return m_largeSideOpenFrozenMargin;
}

void AsterRcamsProductMargin::setLargeSideOpenFrozenMargin(double largeSideOpenFrozenMargin) noexcept
{
    m_largeSideOpenFrozenMargin = largeSideOpenFrozenMargin;
}

double AsterRcamsProductMargin::deliveryOpenFrozenMargin() const noexcept
{
    return m_deliveryOpenFrozenMargin;
}

void AsterRcamsProductMargin::setDeliveryOpenFrozenMargin(double deliveryOpenFrozenMargin) noexcept
{
    m_deliveryOpenFrozenMargin = deliveryOpenFrozenMargin;
}

double AsterRcamsProductMargin::openFrozenMargin() const noexcept
{
    return m_openFrozenMargin;
}

void AsterRcamsProductMargin::setOpenFrozenMargin(double openFrozenMargin) noexcept
{
    m_openFrozenMargin = openFrozenMargin;
}

double AsterRcamsProductMargin::frozenMargin() const noexcept
{
    return m_frozenMargin;
}

void AsterRcamsProductMargin::setFrozenMargin(double frozenMargin) noexcept
{
    m_frozenMargin = frozenMargin;
}

double AsterRcamsProductMargin::largeSideExchangeMargin() const noexcept
{
    return m_largeSideExchangeMargin;
}

void AsterRcamsProductMargin::setLargeSideExchangeMargin(double largeSideExchangeMargin) noexcept
{
    m_largeSideExchangeMargin = largeSideExchangeMargin;
}

double AsterRcamsProductMargin::deliveryExchangeMargin() const noexcept
{
    return m_deliveryExchangeMargin;
}

void AsterRcamsProductMargin::setDeliveryExchangeMargin(double deliveryExchangeMargin) noexcept
{
    m_deliveryExchangeMargin = deliveryExchangeMargin;
}

double AsterRcamsProductMargin::combinationExchangeMargin() const noexcept
{
    return m_combinationExchangeMargin;
}

void AsterRcamsProductMargin::setCombinationExchangeMargin(double combinationExchangeMargin) noexcept
{
    m_combinationExchangeMargin = combinationExchangeMargin;
}

double AsterRcamsProductMargin::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterRcamsProductMargin::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

double AsterRcamsProductMargin::margin() const noexcept
{
    return m_margin;
}

void AsterRcamsProductMargin::setMargin(double margin) noexcept
{
    m_margin = margin;
}

bool AsterRcamsProductMargin::isValid() const noexcept
{
    return Aster::isValidCtpCode(m_exchangeCode, 8) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_combinationProductCode, 40) &&
           m_hedgeFlag > Aster::HedgeFlag::Unknown &&
               m_hedgeFlag <= Aster::HedgeFlag::HedgeSpec &&
           Aster::isValidCtpCode(m_productGroupId, 40) &&
           isNonNegativeOrMissing(m_riskBeforeDiscount) &&
           isNonNegativeOrMissing(m_intraInstrumentRisk) &&
           isNonNegativeOrMissing(m_buyPositionRisk) &&
           isNonNegativeOrMissing(m_sellPositionRisk) &&
           isNonNegativeOrMissing(m_intraProductRisk) &&
           !std::isinf(m_netRisk) &&
           isNonNegativeOrMissing(m_interProductRisk) &&
           !std::isinf(m_shortOptionRiskAdjustment) &&
           isNonNegativeOrMissing(m_optionRoyalty) &&
           isNonNegativeOrMissing(m_largeSideCloseFrozenMargin) &&
           isNonNegativeOrMissing(m_combinationCloseFrozenMargin) &&
           isNonNegativeOrMissing(m_closeFrozenMargin) &&
           isNonNegativeOrMissing(m_largeSideOpenFrozenMargin) &&
           isNonNegativeOrMissing(m_deliveryOpenFrozenMargin) &&
           isNonNegativeOrMissing(m_openFrozenMargin) &&
           isNonNegativeOrMissing(m_frozenMargin) &&
           isNonNegativeOrMissing(m_largeSideExchangeMargin) &&
           isNonNegativeOrMissing(m_deliveryExchangeMargin) &&
           isNonNegativeOrMissing(m_combinationExchangeMargin) &&
           isNonNegativeOrMissing(m_exchangeMargin) &&
           std::isfinite(m_margin) && m_margin >= 0.0;
}

bool AsterRcamsProductMargin::isEmpty() const noexcept
{
    return m_exchangeCode.empty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_combinationProductCode.empty() &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           m_productGroupId.empty() &&
           std::isnan(m_riskBeforeDiscount) &&
           std::isnan(m_intraInstrumentRisk) &&
           std::isnan(m_buyPositionRisk) &&
           std::isnan(m_sellPositionRisk) &&
           std::isnan(m_intraProductRisk) &&
           std::isnan(m_netRisk) &&
           std::isnan(m_interProductRisk) &&
           std::isnan(m_shortOptionRiskAdjustment) &&
           std::isnan(m_optionRoyalty) &&
           std::isnan(m_largeSideCloseFrozenMargin) &&
           std::isnan(m_combinationCloseFrozenMargin) &&
           std::isnan(m_closeFrozenMargin) &&
           std::isnan(m_largeSideOpenFrozenMargin) &&
           std::isnan(m_deliveryOpenFrozenMargin) &&
           std::isnan(m_openFrozenMargin) &&
           std::isnan(m_frozenMargin) &&
           std::isnan(m_largeSideExchangeMargin) &&
           std::isnan(m_deliveryExchangeMargin) &&
           std::isnan(m_combinationExchangeMargin) &&
           std::isnan(m_exchangeMargin) &&
           std::isnan(m_margin);
}

void AsterRcamsProductMargin::clear()
{
    *this = AsterRcamsProductMargin();
}

bool AsterRcamsProductMargin::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
