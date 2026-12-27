#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterruleproductmargin.h"

AsterRuleProductMargin::AsterRuleProductMargin()
    : m_exchangeCode()
    , m_brokerId()
    , m_investorId()
    , m_productFamilyCode()
    , m_instrumentClass(AsterRuleParameter::InstrumentClass::Unknown)
    , m_commodityGroupId(-1)
    , m_buyStandardPosition(std::numeric_limits<double>::quiet_NaN())
    , m_sellStandardPosition(std::numeric_limits<double>::quiet_NaN())
    , m_buyStandardOpenFrozen(std::numeric_limits<double>::quiet_NaN())
    , m_sellStandardOpenFrozen(std::numeric_limits<double>::quiet_NaN())
    , m_buyStandardCloseFrozen(std::numeric_limits<double>::quiet_NaN())
    , m_sellStandardCloseFrozen(std::numeric_limits<double>::quiet_NaN())
    , m_intraProductStandardPosition(std::numeric_limits<double>::quiet_NaN())
    , m_netStandardPosition(std::numeric_limits<double>::quiet_NaN())
    , m_interProductStandardPosition(std::numeric_limits<double>::quiet_NaN())
    , m_singleStandardPosition(std::numeric_limits<double>::quiet_NaN())
    , m_intraProductMargin(std::numeric_limits<double>::quiet_NaN())
    , m_interProductMargin(std::numeric_limits<double>::quiet_NaN())
    , m_singleMargin(std::numeric_limits<double>::quiet_NaN())
    , m_nonCombinationMargin(std::numeric_limits<double>::quiet_NaN())
    , m_addOnMargin(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_addOnFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_openFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_closeFrozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_margin(std::numeric_limits<double>::quiet_NaN())
    , m_frozenMargin(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterRuleProductMargin::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterRuleProductMargin::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterRuleProductMargin::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterRuleProductMargin::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterRuleProductMargin::investorId() const noexcept
{
    return m_investorId;
}

void AsterRuleProductMargin::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterRuleProductMargin::productFamilyCode() const noexcept
{
    return m_productFamilyCode;
}

void AsterRuleProductMargin::setProductFamilyCode(const std::string& productFamilyCode)
{
    m_productFamilyCode = productFamilyCode;
}

AsterRuleParameter::InstrumentClass AsterRuleProductMargin::instrumentClass() const noexcept
{
    return m_instrumentClass;
}

void AsterRuleProductMargin::setInstrumentClass(AsterRuleParameter::InstrumentClass instrumentClass) noexcept
{
    m_instrumentClass = instrumentClass;
}

int AsterRuleProductMargin::commodityGroupId() const noexcept
{
    return m_commodityGroupId;
}

void AsterRuleProductMargin::setCommodityGroupId(int commodityGroupId) noexcept
{
    m_commodityGroupId = commodityGroupId;
}

double AsterRuleProductMargin::buyStandardPosition() const noexcept
{
    return m_buyStandardPosition;
}

void AsterRuleProductMargin::setBuyStandardPosition(double buyStandardPosition) noexcept
{
    m_buyStandardPosition = buyStandardPosition;
}

double AsterRuleProductMargin::sellStandardPosition() const noexcept
{
    return m_sellStandardPosition;
}

void AsterRuleProductMargin::setSellStandardPosition(double sellStandardPosition) noexcept
{
    m_sellStandardPosition = sellStandardPosition;
}

double AsterRuleProductMargin::buyStandardOpenFrozen() const noexcept
{
    return m_buyStandardOpenFrozen;
}

void AsterRuleProductMargin::setBuyStandardOpenFrozen(double buyStandardOpenFrozen) noexcept
{
    m_buyStandardOpenFrozen = buyStandardOpenFrozen;
}

double AsterRuleProductMargin::sellStandardOpenFrozen() const noexcept
{
    return m_sellStandardOpenFrozen;
}

void AsterRuleProductMargin::setSellStandardOpenFrozen(double sellStandardOpenFrozen) noexcept
{
    m_sellStandardOpenFrozen = sellStandardOpenFrozen;
}

double AsterRuleProductMargin::buyStandardCloseFrozen() const noexcept
{
    return m_buyStandardCloseFrozen;
}

void AsterRuleProductMargin::setBuyStandardCloseFrozen(double buyStandardCloseFrozen) noexcept
{
    m_buyStandardCloseFrozen = buyStandardCloseFrozen;
}

double AsterRuleProductMargin::sellStandardCloseFrozen() const noexcept
{
    return m_sellStandardCloseFrozen;
}

void AsterRuleProductMargin::setSellStandardCloseFrozen(double sellStandardCloseFrozen) noexcept
{
    m_sellStandardCloseFrozen = sellStandardCloseFrozen;
}

double AsterRuleProductMargin::intraProductStandardPosition() const noexcept
{
    return m_intraProductStandardPosition;
}

void AsterRuleProductMargin::setIntraProductStandardPosition(double intraProductStandardPosition) noexcept
{
    m_intraProductStandardPosition = intraProductStandardPosition;
}

double AsterRuleProductMargin::netStandardPosition() const noexcept
{
    return m_netStandardPosition;
}

void AsterRuleProductMargin::setNetStandardPosition(double netStandardPosition) noexcept
{
    m_netStandardPosition = netStandardPosition;
}

double AsterRuleProductMargin::interProductStandardPosition() const noexcept
{
    return m_interProductStandardPosition;
}

void AsterRuleProductMargin::setInterProductStandardPosition(double interProductStandardPosition) noexcept
{
    m_interProductStandardPosition = interProductStandardPosition;
}

double AsterRuleProductMargin::singleStandardPosition() const noexcept
{
    return m_singleStandardPosition;
}

void AsterRuleProductMargin::setSingleStandardPosition(double singleStandardPosition) noexcept
{
    m_singleStandardPosition = singleStandardPosition;
}

double AsterRuleProductMargin::intraProductMargin() const noexcept
{
    return m_intraProductMargin;
}

void AsterRuleProductMargin::setIntraProductMargin(double intraProductMargin) noexcept
{
    m_intraProductMargin = intraProductMargin;
}

double AsterRuleProductMargin::interProductMargin() const noexcept
{
    return m_interProductMargin;
}

void AsterRuleProductMargin::setInterProductMargin(double interProductMargin) noexcept
{
    m_interProductMargin = interProductMargin;
}

double AsterRuleProductMargin::singleMargin() const noexcept
{
    return m_singleMargin;
}

void AsterRuleProductMargin::setSingleMargin(double singleMargin) noexcept
{
    m_singleMargin = singleMargin;
}

double AsterRuleProductMargin::nonCombinationMargin() const noexcept
{
    return m_nonCombinationMargin;
}

void AsterRuleProductMargin::setNonCombinationMargin(double nonCombinationMargin) noexcept
{
    m_nonCombinationMargin = nonCombinationMargin;
}

double AsterRuleProductMargin::addOnMargin() const noexcept
{
    return m_addOnMargin;
}

void AsterRuleProductMargin::setAddOnMargin(double addOnMargin) noexcept
{
    m_addOnMargin = addOnMargin;
}

double AsterRuleProductMargin::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterRuleProductMargin::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

double AsterRuleProductMargin::addOnFrozenMargin() const noexcept
{
    return m_addOnFrozenMargin;
}

void AsterRuleProductMargin::setAddOnFrozenMargin(double addOnFrozenMargin) noexcept
{
    m_addOnFrozenMargin = addOnFrozenMargin;
}

double AsterRuleProductMargin::openFrozenMargin() const noexcept
{
    return m_openFrozenMargin;
}

void AsterRuleProductMargin::setOpenFrozenMargin(double openFrozenMargin) noexcept
{
    m_openFrozenMargin = openFrozenMargin;
}

double AsterRuleProductMargin::closeFrozenMargin() const noexcept
{
    return m_closeFrozenMargin;
}

void AsterRuleProductMargin::setCloseFrozenMargin(double closeFrozenMargin) noexcept
{
    m_closeFrozenMargin = closeFrozenMargin;
}

double AsterRuleProductMargin::margin() const noexcept
{
    return m_margin;
}

void AsterRuleProductMargin::setMargin(double margin) noexcept
{
    m_margin = margin;
}

double AsterRuleProductMargin::frozenMargin() const noexcept
{
    return m_frozenMargin;
}

void AsterRuleProductMargin::setFrozenMargin(double frozenMargin) noexcept
{
    m_frozenMargin = frozenMargin;
}

bool AsterRuleProductMargin::isValid() const noexcept
{
    return Aster::isValidCtpCode(m_exchangeCode, 8) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_productFamilyCode, 80) &&
           m_instrumentClass > AsterRuleParameter::InstrumentClass::Unknown &&
               m_instrumentClass <= AsterRuleParameter::InstrumentClass::NonCombination &&
           m_commodityGroupId >= 0 &&
           isNonNegativeOrMissing(m_buyStandardPosition) &&
           isNonNegativeOrMissing(m_sellStandardPosition) &&
           isNonNegativeOrMissing(m_buyStandardOpenFrozen) &&
           isNonNegativeOrMissing(m_sellStandardOpenFrozen) &&
           isNonNegativeOrMissing(m_buyStandardCloseFrozen) &&
           isNonNegativeOrMissing(m_sellStandardCloseFrozen) &&
           isNonNegativeOrMissing(m_intraProductStandardPosition) &&
           !std::isinf(m_netStandardPosition) &&
           isNonNegativeOrMissing(m_interProductStandardPosition) &&
           isNonNegativeOrMissing(m_singleStandardPosition) &&
           isNonNegativeOrMissing(m_intraProductMargin) &&
           isNonNegativeOrMissing(m_interProductMargin) &&
           isNonNegativeOrMissing(m_singleMargin) &&
           isNonNegativeOrMissing(m_nonCombinationMargin) &&
           isNonNegativeOrMissing(m_addOnMargin) &&
           isNonNegativeOrMissing(m_exchangeMargin) &&
           isNonNegativeOrMissing(m_addOnFrozenMargin) &&
           isNonNegativeOrMissing(m_openFrozenMargin) &&
           isNonNegativeOrMissing(m_closeFrozenMargin) &&
           std::isfinite(m_margin) && m_margin >= 0.0 &&
           isNonNegativeOrMissing(m_frozenMargin);
}

bool AsterRuleProductMargin::isEmpty() const noexcept
{
    return m_exchangeCode.empty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_productFamilyCode.empty() &&
           m_instrumentClass == AsterRuleParameter::InstrumentClass::Unknown &&
           m_commodityGroupId == -1 &&
           std::isnan(m_buyStandardPosition) &&
           std::isnan(m_sellStandardPosition) &&
           std::isnan(m_buyStandardOpenFrozen) &&
           std::isnan(m_sellStandardOpenFrozen) &&
           std::isnan(m_buyStandardCloseFrozen) &&
           std::isnan(m_sellStandardCloseFrozen) &&
           std::isnan(m_intraProductStandardPosition) &&
           std::isnan(m_netStandardPosition) &&
           std::isnan(m_interProductStandardPosition) &&
           std::isnan(m_singleStandardPosition) &&
           std::isnan(m_intraProductMargin) &&
           std::isnan(m_interProductMargin) &&
           std::isnan(m_singleMargin) &&
           std::isnan(m_nonCombinationMargin) &&
           std::isnan(m_addOnMargin) &&
           std::isnan(m_exchangeMargin) &&
           std::isnan(m_addOnFrozenMargin) &&
           std::isnan(m_openFrozenMargin) &&
           std::isnan(m_closeFrozenMargin) &&
           std::isnan(m_margin) &&
           std::isnan(m_frozenMargin);
}

void AsterRuleProductMargin::clear()
{
    *this = AsterRuleProductMargin();
}

bool AsterRuleProductMargin::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
