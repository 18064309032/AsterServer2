#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterspbmparameter.h"

AsterSpbmParameter::AsterSpbmParameter()
    : m_kind(Kind::Unknown)
    , m_tradingDate()
    , m_exchangeCode()
    , m_nativeInstrumentCode()
    , m_productFamilyCode()
    , m_contractFactor(0)
    , m_timeRange(TimeRange::Unknown)
    , m_marginRate(std::numeric_limits<double>::quiet_NaN())
    , m_lockRate(std::numeric_limits<double>::quiet_NaN())
    , m_addOnRate(std::numeric_limits<double>::quiet_NaN())
    , m_previousSettlementPrice(std::numeric_limits<double>::quiet_NaN())
    , m_additionalLockRate(std::numeric_limits<double>::quiet_NaN())
    , m_optionOffsetPrice(std::numeric_limits<double>::quiet_NaN())
    , m_delta(std::numeric_limits<double>::quiet_NaN())
    , m_minimumSellerDelta(std::numeric_limits<double>::quiet_NaN())
    , m_intraRate(std::numeric_limits<double>::quiet_NaN())
    , m_additionalIntraRate(std::numeric_limits<double>::quiet_NaN())
    , m_spreadId(-1)
    , m_interRate(std::numeric_limits<double>::quiet_NaN())
    , m_firstProductFamilyCode()
    , m_secondProductFamilyCode()
    , m_additionalInterRate(std::numeric_limits<double>::quiet_NaN())
{
}

AsterSpbmParameter::Kind AsterSpbmParameter::kind() const noexcept
{
    return m_kind;
}

void AsterSpbmParameter::setKind(Kind kind) noexcept
{
    m_kind = kind;
}

const AsterDate& AsterSpbmParameter::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterSpbmParameter::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

const std::string& AsterSpbmParameter::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterSpbmParameter::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterSpbmParameter::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterSpbmParameter::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterSpbmParameter::productFamilyCode() const noexcept
{
    return m_productFamilyCode;
}

void AsterSpbmParameter::setProductFamilyCode(const std::string& productFamilyCode)
{
    m_productFamilyCode = productFamilyCode;
}

int AsterSpbmParameter::contractFactor() const noexcept
{
    return m_contractFactor;
}

void AsterSpbmParameter::setContractFactor(int contractFactor) noexcept
{
    m_contractFactor = contractFactor;
}

AsterSpbmParameter::TimeRange AsterSpbmParameter::timeRange() const noexcept
{
    return m_timeRange;
}

void AsterSpbmParameter::setTimeRange(TimeRange timeRange) noexcept
{
    m_timeRange = timeRange;
}

double AsterSpbmParameter::marginRate() const noexcept
{
    return m_marginRate;
}

void AsterSpbmParameter::setMarginRate(double marginRate) noexcept
{
    m_marginRate = marginRate;
}

double AsterSpbmParameter::lockRate() const noexcept
{
    return m_lockRate;
}

void AsterSpbmParameter::setLockRate(double lockRate) noexcept
{
    m_lockRate = lockRate;
}

double AsterSpbmParameter::addOnRate() const noexcept
{
    return m_addOnRate;
}

void AsterSpbmParameter::setAddOnRate(double addOnRate) noexcept
{
    m_addOnRate = addOnRate;
}

double AsterSpbmParameter::previousSettlementPrice() const noexcept
{
    return m_previousSettlementPrice;
}

void AsterSpbmParameter::setPreviousSettlementPrice(double previousSettlementPrice) noexcept
{
    m_previousSettlementPrice = previousSettlementPrice;
}

double AsterSpbmParameter::additionalLockRate() const noexcept
{
    return m_additionalLockRate;
}

void AsterSpbmParameter::setAdditionalLockRate(double additionalLockRate) noexcept
{
    m_additionalLockRate = additionalLockRate;
}

double AsterSpbmParameter::optionOffsetPrice() const noexcept
{
    return m_optionOffsetPrice;
}

void AsterSpbmParameter::setOptionOffsetPrice(double optionOffsetPrice) noexcept
{
    m_optionOffsetPrice = optionOffsetPrice;
}

double AsterSpbmParameter::delta() const noexcept
{
    return m_delta;
}

void AsterSpbmParameter::setDelta(double delta) noexcept
{
    m_delta = delta;
}

double AsterSpbmParameter::minimumSellerDelta() const noexcept
{
    return m_minimumSellerDelta;
}

void AsterSpbmParameter::setMinimumSellerDelta(double minimumSellerDelta) noexcept
{
    m_minimumSellerDelta = minimumSellerDelta;
}

double AsterSpbmParameter::intraRate() const noexcept
{
    return m_intraRate;
}

void AsterSpbmParameter::setIntraRate(double intraRate) noexcept
{
    m_intraRate = intraRate;
}

double AsterSpbmParameter::additionalIntraRate() const noexcept
{
    return m_additionalIntraRate;
}

void AsterSpbmParameter::setAdditionalIntraRate(double additionalIntraRate) noexcept
{
    m_additionalIntraRate = additionalIntraRate;
}

int AsterSpbmParameter::spreadId() const noexcept
{
    return m_spreadId;
}

void AsterSpbmParameter::setSpreadId(int spreadId) noexcept
{
    m_spreadId = spreadId;
}

double AsterSpbmParameter::interRate() const noexcept
{
    return m_interRate;
}

void AsterSpbmParameter::setInterRate(double interRate) noexcept
{
    m_interRate = interRate;
}

const std::string& AsterSpbmParameter::firstProductFamilyCode() const noexcept
{
    return m_firstProductFamilyCode;
}

void AsterSpbmParameter::setFirstProductFamilyCode(const std::string& firstProductFamilyCode)
{
    m_firstProductFamilyCode = firstProductFamilyCode;
}

const std::string& AsterSpbmParameter::secondProductFamilyCode() const noexcept
{
    return m_secondProductFamilyCode;
}

void AsterSpbmParameter::setSecondProductFamilyCode(const std::string& secondProductFamilyCode)
{
    m_secondProductFamilyCode = secondProductFamilyCode;
}

double AsterSpbmParameter::additionalInterRate() const noexcept
{
    return m_additionalInterRate;
}

void AsterSpbmParameter::setAdditionalInterRate(double additionalInterRate) noexcept
{
    m_additionalInterRate = additionalInterRate;
}

bool AsterSpbmParameter::isValid() const noexcept
{
    if (!m_tradingDate.isValid() || !Aster::isValidCtpCode(m_exchangeCode, 8))
    {
        return false;
    }
    switch (m_kind)
    {
    case Kind::Future:
        return Aster::isValidCtpCode(m_nativeInstrumentCode, 80) &&
               Aster::isValidCtpCode(m_productFamilyCode, 80) &&
               m_contractFactor > 0 &&
               m_timeRange > TimeRange::Unknown &&
               m_timeRange <= TimeRange::Delivery &&
               std::isfinite(m_marginRate) && m_marginRate >= 0.0 &&
               std::isfinite(m_lockRate) && m_lockRate >= 0.0 &&
               std::isfinite(m_addOnRate) && m_addOnRate >= 0.0 &&
               std::isfinite(m_previousSettlementPrice) &&
               std::isfinite(m_additionalLockRate) && m_additionalLockRate >= 0.0 &&
               std::isnan(m_optionOffsetPrice) &&
               std::isnan(m_delta) &&
               std::isnan(m_minimumSellerDelta) &&
               std::isnan(m_intraRate) &&
               std::isnan(m_additionalIntraRate) &&
               m_spreadId == -1 &&
               std::isnan(m_interRate) &&
               m_firstProductFamilyCode.empty() &&
               m_secondProductFamilyCode.empty() &&
               std::isnan(m_additionalInterRate);
    case Kind::Option:
        return Aster::isValidCtpCode(m_nativeInstrumentCode, 80) &&
               Aster::isValidCtpCode(m_productFamilyCode, 80) &&
               m_contractFactor > 0 &&
               std::isfinite(m_previousSettlementPrice) &&
               std::isfinite(m_optionOffsetPrice) &&
               std::isfinite(m_delta) &&
               std::isfinite(m_minimumSellerDelta) && m_minimumSellerDelta >= 0.0 &&
               m_timeRange == TimeRange::Unknown &&
               std::isnan(m_marginRate) &&
               std::isnan(m_lockRate) &&
               std::isnan(m_addOnRate) &&
               std::isnan(m_additionalLockRate) &&
               std::isnan(m_intraRate) &&
               std::isnan(m_additionalIntraRate) &&
               m_spreadId == -1 &&
               std::isnan(m_interRate) &&
               m_firstProductFamilyCode.empty() &&
               m_secondProductFamilyCode.empty() &&
               std::isnan(m_additionalInterRate);
    case Kind::Intra:
        return Aster::isValidCtpCode(m_productFamilyCode, 80) &&
               std::isfinite(m_intraRate) && m_intraRate >= 0.0 &&
               std::isfinite(m_additionalIntraRate) && m_additionalIntraRate >= 0.0 &&
               m_nativeInstrumentCode.empty() &&
               m_contractFactor == 0 &&
               m_timeRange == TimeRange::Unknown &&
               std::isnan(m_marginRate) &&
               std::isnan(m_lockRate) &&
               std::isnan(m_addOnRate) &&
               std::isnan(m_previousSettlementPrice) &&
               std::isnan(m_additionalLockRate) &&
               std::isnan(m_optionOffsetPrice) &&
               std::isnan(m_delta) &&
               std::isnan(m_minimumSellerDelta) &&
               m_spreadId == -1 &&
               std::isnan(m_interRate) &&
               m_firstProductFamilyCode.empty() &&
               m_secondProductFamilyCode.empty() &&
               std::isnan(m_additionalInterRate);
    case Kind::Inter:
        return m_spreadId >= 0 &&
               std::isfinite(m_interRate) && m_interRate >= 0.0 &&
               Aster::isValidCtpCode(m_firstProductFamilyCode, 80) &&
               Aster::isValidCtpCode(m_secondProductFamilyCode, 80) &&
               m_nativeInstrumentCode.empty() &&
               m_productFamilyCode.empty() &&
               m_contractFactor == 0 &&
               m_timeRange == TimeRange::Unknown &&
               std::isnan(m_marginRate) &&
               std::isnan(m_lockRate) &&
               std::isnan(m_addOnRate) &&
               std::isnan(m_previousSettlementPrice) &&
               std::isnan(m_additionalLockRate) &&
               std::isnan(m_optionOffsetPrice) &&
               std::isnan(m_delta) &&
               std::isnan(m_minimumSellerDelta) &&
               std::isnan(m_intraRate) &&
               std::isnan(m_additionalIntraRate) &&
               std::isnan(m_additionalInterRate);
    case Kind::AdditionalInter:
        return m_spreadId >= 0 &&
               Aster::isValidCtpCode(m_firstProductFamilyCode, 80) &&
               Aster::isValidCtpCode(m_secondProductFamilyCode, 80) &&
               std::isfinite(m_additionalInterRate) && m_additionalInterRate >= 0.0 &&
               m_nativeInstrumentCode.empty() &&
               m_productFamilyCode.empty() &&
               m_contractFactor == 0 &&
               m_timeRange == TimeRange::Unknown &&
               std::isnan(m_marginRate) &&
               std::isnan(m_lockRate) &&
               std::isnan(m_addOnRate) &&
               std::isnan(m_previousSettlementPrice) &&
               std::isnan(m_additionalLockRate) &&
               std::isnan(m_optionOffsetPrice) &&
               std::isnan(m_delta) &&
               std::isnan(m_minimumSellerDelta) &&
               std::isnan(m_intraRate) &&
               std::isnan(m_additionalIntraRate) &&
               std::isnan(m_interRate);
    default:
        return false;
    }
}

bool AsterSpbmParameter::isEmpty() const noexcept
{
    return m_kind == Kind::Unknown &&
           m_tradingDate.isNull() &&
           m_exchangeCode.empty() &&
           m_nativeInstrumentCode.empty() &&
           m_productFamilyCode.empty() &&
           m_contractFactor == 0 &&
           m_timeRange == TimeRange::Unknown &&
           std::isnan(m_marginRate) &&
           std::isnan(m_lockRate) &&
           std::isnan(m_addOnRate) &&
           std::isnan(m_previousSettlementPrice) &&
           std::isnan(m_additionalLockRate) &&
           std::isnan(m_optionOffsetPrice) &&
           std::isnan(m_delta) &&
           std::isnan(m_minimumSellerDelta) &&
           std::isnan(m_intraRate) &&
           std::isnan(m_additionalIntraRate) &&
           m_spreadId == -1 &&
           std::isnan(m_interRate) &&
           m_firstProductFamilyCode.empty() &&
           m_secondProductFamilyCode.empty() &&
           std::isnan(m_additionalInterRate);
}

void AsterSpbmParameter::clear()
{
    *this = AsterSpbmParameter();
}
