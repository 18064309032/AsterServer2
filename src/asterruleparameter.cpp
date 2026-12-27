#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterruleparameter.h"

AsterRuleParameter::AsterRuleParameter()
    : m_kind(Kind::Unknown)
    , m_tradingDate()
    , m_exchangeCode()
    , m_nativeInstrumentCode()
    , m_instrumentClass(InstrumentClass::Unknown)
    , m_standardInstrumentCode()
    , m_buySpeculationRatio(std::numeric_limits<double>::quiet_NaN())
    , m_sellSpeculationRatio(std::numeric_limits<double>::quiet_NaN())
    , m_buyHedgeRatio(std::numeric_limits<double>::quiet_NaN())
    , m_sellHedgeRatio(std::numeric_limits<double>::quiet_NaN())
    , m_buyAddOnMargin(std::numeric_limits<double>::quiet_NaN())
    , m_sellAddOnMargin(std::numeric_limits<double>::quiet_NaN())
    , m_commodityGroupId(-1)
    , m_productFamilyCode()
    , m_standardInstrumentMargin(std::numeric_limits<double>::quiet_NaN())
    , m_usualIntraRate(std::numeric_limits<double>::quiet_NaN())
    , m_deliveryIntraRate(std::numeric_limits<double>::quiet_NaN())
    , m_spreadId(-1)
    , m_interRate(std::numeric_limits<double>::quiet_NaN())
    , m_firstProductFamilyCode()
    , m_secondProductFamilyCode()
    , m_firstLegFactor(0)
    , m_secondLegFactor(0)
    , m_commodityGroupName()
{
}

AsterRuleParameter::Kind AsterRuleParameter::kind() const noexcept
{
    return m_kind;
}

void AsterRuleParameter::setKind(Kind kind) noexcept
{
    m_kind = kind;
}

const AsterDate& AsterRuleParameter::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterRuleParameter::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

const std::string& AsterRuleParameter::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterRuleParameter::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterRuleParameter::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterRuleParameter::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

AsterRuleParameter::InstrumentClass AsterRuleParameter::instrumentClass() const noexcept
{
    return m_instrumentClass;
}

void AsterRuleParameter::setInstrumentClass(InstrumentClass instrumentClass) noexcept
{
    m_instrumentClass = instrumentClass;
}

const std::string& AsterRuleParameter::standardInstrumentCode() const noexcept
{
    return m_standardInstrumentCode;
}

void AsterRuleParameter::setStandardInstrumentCode(const std::string& standardInstrumentCode)
{
    m_standardInstrumentCode = standardInstrumentCode;
}

double AsterRuleParameter::buySpeculationRatio() const noexcept
{
    return m_buySpeculationRatio;
}

void AsterRuleParameter::setBuySpeculationRatio(double buySpeculationRatio) noexcept
{
    m_buySpeculationRatio = buySpeculationRatio;
}

double AsterRuleParameter::sellSpeculationRatio() const noexcept
{
    return m_sellSpeculationRatio;
}

void AsterRuleParameter::setSellSpeculationRatio(double sellSpeculationRatio) noexcept
{
    m_sellSpeculationRatio = sellSpeculationRatio;
}

double AsterRuleParameter::buyHedgeRatio() const noexcept
{
    return m_buyHedgeRatio;
}

void AsterRuleParameter::setBuyHedgeRatio(double buyHedgeRatio) noexcept
{
    m_buyHedgeRatio = buyHedgeRatio;
}

double AsterRuleParameter::sellHedgeRatio() const noexcept
{
    return m_sellHedgeRatio;
}

void AsterRuleParameter::setSellHedgeRatio(double sellHedgeRatio) noexcept
{
    m_sellHedgeRatio = sellHedgeRatio;
}

double AsterRuleParameter::buyAddOnMargin() const noexcept
{
    return m_buyAddOnMargin;
}

void AsterRuleParameter::setBuyAddOnMargin(double buyAddOnMargin) noexcept
{
    m_buyAddOnMargin = buyAddOnMargin;
}

double AsterRuleParameter::sellAddOnMargin() const noexcept
{
    return m_sellAddOnMargin;
}

void AsterRuleParameter::setSellAddOnMargin(double sellAddOnMargin) noexcept
{
    m_sellAddOnMargin = sellAddOnMargin;
}

int AsterRuleParameter::commodityGroupId() const noexcept
{
    return m_commodityGroupId;
}

void AsterRuleParameter::setCommodityGroupId(int commodityGroupId) noexcept
{
    m_commodityGroupId = commodityGroupId;
}

const std::string& AsterRuleParameter::productFamilyCode() const noexcept
{
    return m_productFamilyCode;
}

void AsterRuleParameter::setProductFamilyCode(const std::string& productFamilyCode)
{
    m_productFamilyCode = productFamilyCode;
}

double AsterRuleParameter::standardInstrumentMargin() const noexcept
{
    return m_standardInstrumentMargin;
}

void AsterRuleParameter::setStandardInstrumentMargin(double standardInstrumentMargin) noexcept
{
    m_standardInstrumentMargin = standardInstrumentMargin;
}

double AsterRuleParameter::usualIntraRate() const noexcept
{
    return m_usualIntraRate;
}

void AsterRuleParameter::setUsualIntraRate(double usualIntraRate) noexcept
{
    m_usualIntraRate = usualIntraRate;
}

double AsterRuleParameter::deliveryIntraRate() const noexcept
{
    return m_deliveryIntraRate;
}

void AsterRuleParameter::setDeliveryIntraRate(double deliveryIntraRate) noexcept
{
    m_deliveryIntraRate = deliveryIntraRate;
}

int AsterRuleParameter::spreadId() const noexcept
{
    return m_spreadId;
}

void AsterRuleParameter::setSpreadId(int spreadId) noexcept
{
    m_spreadId = spreadId;
}

double AsterRuleParameter::interRate() const noexcept
{
    return m_interRate;
}

void AsterRuleParameter::setInterRate(double interRate) noexcept
{
    m_interRate = interRate;
}

const std::string& AsterRuleParameter::firstProductFamilyCode() const noexcept
{
    return m_firstProductFamilyCode;
}

void AsterRuleParameter::setFirstProductFamilyCode(const std::string& firstProductFamilyCode)
{
    m_firstProductFamilyCode = firstProductFamilyCode;
}

const std::string& AsterRuleParameter::secondProductFamilyCode() const noexcept
{
    return m_secondProductFamilyCode;
}

void AsterRuleParameter::setSecondProductFamilyCode(const std::string& secondProductFamilyCode)
{
    m_secondProductFamilyCode = secondProductFamilyCode;
}

int AsterRuleParameter::firstLegFactor() const noexcept
{
    return m_firstLegFactor;
}

void AsterRuleParameter::setFirstLegFactor(int firstLegFactor) noexcept
{
    m_firstLegFactor = firstLegFactor;
}

int AsterRuleParameter::secondLegFactor() const noexcept
{
    return m_secondLegFactor;
}

void AsterRuleParameter::setSecondLegFactor(int secondLegFactor) noexcept
{
    m_secondLegFactor = secondLegFactor;
}

const std::string& AsterRuleParameter::commodityGroupName() const noexcept
{
    return m_commodityGroupName;
}

void AsterRuleParameter::setCommodityGroupName(const std::string& commodityGroupName)
{
    m_commodityGroupName = commodityGroupName;
}

bool AsterRuleParameter::isValid() const noexcept
{
    if (!m_tradingDate.isValid() || !Aster::isValidCtpCode(m_exchangeCode, 8))
    {
        return false;
    }
    switch (m_kind)
    {
    case Kind::Instrument:
        return Aster::isValidCtpCode(m_nativeInstrumentCode, 80) &&
               m_instrumentClass > InstrumentClass::Unknown &&
               m_instrumentClass <= InstrumentClass::NonCombination &&
               Aster::isValidCtpCode(m_standardInstrumentCode, 80) &&
               std::isfinite(m_buySpeculationRatio) && m_buySpeculationRatio >= 0.0 &&
               std::isfinite(m_sellSpeculationRatio) && m_sellSpeculationRatio >= 0.0 &&
               std::isfinite(m_buyHedgeRatio) && m_buyHedgeRatio >= 0.0 &&
               std::isfinite(m_sellHedgeRatio) && m_sellHedgeRatio >= 0.0 &&
               std::isfinite(m_buyAddOnMargin) && m_buyAddOnMargin >= 0.0 &&
               std::isfinite(m_sellAddOnMargin) && m_sellAddOnMargin >= 0.0 &&
               m_commodityGroupId >= 0 &&
               m_productFamilyCode.empty() &&
               std::isnan(m_standardInstrumentMargin) &&
               std::isnan(m_usualIntraRate) &&
               std::isnan(m_deliveryIntraRate) &&
               m_spreadId == -1 &&
               std::isnan(m_interRate) &&
               m_firstProductFamilyCode.empty() &&
               m_secondProductFamilyCode.empty() &&
               m_firstLegFactor == 0 &&
               m_secondLegFactor == 0 &&
               m_commodityGroupName.empty();
    case Kind::Intra:
        return Aster::isValidCtpCode(m_standardInstrumentCode, 80) &&
               Aster::isValidCtpCode(m_productFamilyCode, 80) &&
               std::isfinite(m_standardInstrumentMargin) && m_standardInstrumentMargin >= 0.0 &&
               std::isfinite(m_usualIntraRate) && m_usualIntraRate >= 0.0 &&
               std::isfinite(m_deliveryIntraRate) && m_deliveryIntraRate >= 0.0 &&
               m_nativeInstrumentCode.empty() &&
               m_instrumentClass == InstrumentClass::Unknown &&
               std::isnan(m_buySpeculationRatio) &&
               std::isnan(m_sellSpeculationRatio) &&
               std::isnan(m_buyHedgeRatio) &&
               std::isnan(m_sellHedgeRatio) &&
               std::isnan(m_buyAddOnMargin) &&
               std::isnan(m_sellAddOnMargin) &&
               m_commodityGroupId == -1 &&
               m_spreadId == -1 &&
               std::isnan(m_interRate) &&
               m_firstProductFamilyCode.empty() &&
               m_secondProductFamilyCode.empty() &&
               m_firstLegFactor == 0 &&
               m_secondLegFactor == 0 &&
               m_commodityGroupName.empty();
    case Kind::Inter:
        return m_commodityGroupId >= 0 &&
               m_spreadId >= 0 &&
               std::isfinite(m_interRate) && m_interRate >= 0.0 &&
               Aster::isValidCtpCode(m_firstProductFamilyCode, 80) &&
               Aster::isValidCtpCode(m_secondProductFamilyCode, 80) &&
               m_firstLegFactor > 0 &&
               m_secondLegFactor > 0 &&
               m_commodityGroupName.find('\0') == std::string::npos &&
               m_nativeInstrumentCode.empty() &&
               m_instrumentClass == InstrumentClass::Unknown &&
               m_standardInstrumentCode.empty() &&
               std::isnan(m_buySpeculationRatio) &&
               std::isnan(m_sellSpeculationRatio) &&
               std::isnan(m_buyHedgeRatio) &&
               std::isnan(m_sellHedgeRatio) &&
               std::isnan(m_buyAddOnMargin) &&
               std::isnan(m_sellAddOnMargin) &&
               m_productFamilyCode.empty() &&
               std::isnan(m_standardInstrumentMargin) &&
               std::isnan(m_usualIntraRate) &&
               std::isnan(m_deliveryIntraRate);
    default:
        return false;
    }
}

bool AsterRuleParameter::isEmpty() const noexcept
{
    return m_kind == Kind::Unknown &&
           m_tradingDate.isNull() &&
           m_exchangeCode.empty() &&
           m_nativeInstrumentCode.empty() &&
           m_instrumentClass == InstrumentClass::Unknown &&
           m_standardInstrumentCode.empty() &&
           std::isnan(m_buySpeculationRatio) &&
           std::isnan(m_sellSpeculationRatio) &&
           std::isnan(m_buyHedgeRatio) &&
           std::isnan(m_sellHedgeRatio) &&
           std::isnan(m_buyAddOnMargin) &&
           std::isnan(m_sellAddOnMargin) &&
           m_commodityGroupId == -1 &&
           m_productFamilyCode.empty() &&
           std::isnan(m_standardInstrumentMargin) &&
           std::isnan(m_usualIntraRate) &&
           std::isnan(m_deliveryIntraRate) &&
           m_spreadId == -1 &&
           std::isnan(m_interRate) &&
           m_firstProductFamilyCode.empty() &&
           m_secondProductFamilyCode.empty() &&
           m_firstLegFactor == 0 &&
           m_secondLegFactor == 0 &&
           m_commodityGroupName.empty();
}

void AsterRuleParameter::clear()
{
    *this = AsterRuleParameter();
}
