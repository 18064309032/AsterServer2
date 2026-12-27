#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterrcamsparameter.h"

AsterRcamsParameter::AsterRcamsParameter()
    : m_kind(Kind::Unknown)
    , m_tradingDate()
    , m_exchangeCode()
    , m_productCode()
    , m_hedgeRate(std::numeric_limits<double>::quiet_NaN())
    , m_combinationProductCode()
    , m_productGroupId()
    , m_priority(-1)
    , m_creditRate(std::numeric_limits<double>::quiet_NaN())
    , m_firstCombinationProductCode()
    , m_secondCombinationProductCode()
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_adjustment(std::numeric_limits<double>::quiet_NaN())
{
}

AsterRcamsParameter::Kind AsterRcamsParameter::kind() const noexcept
{
    return m_kind;
}

void AsterRcamsParameter::setKind(Kind kind) noexcept
{
    m_kind = kind;
}

const AsterDate& AsterRcamsParameter::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterRcamsParameter::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

const std::string& AsterRcamsParameter::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterRcamsParameter::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterRcamsParameter::productCode() const noexcept
{
    return m_productCode;
}

void AsterRcamsParameter::setProductCode(const std::string& productCode)
{
    m_productCode = productCode;
}

double AsterRcamsParameter::hedgeRate() const noexcept
{
    return m_hedgeRate;
}

void AsterRcamsParameter::setHedgeRate(double hedgeRate) noexcept
{
    m_hedgeRate = hedgeRate;
}

const std::string& AsterRcamsParameter::combinationProductCode() const noexcept
{
    return m_combinationProductCode;
}

void AsterRcamsParameter::setCombinationProductCode(const std::string& combinationProductCode)
{
    m_combinationProductCode = combinationProductCode;
}

const std::string& AsterRcamsParameter::productGroupId() const noexcept
{
    return m_productGroupId;
}

void AsterRcamsParameter::setProductGroupId(const std::string& productGroupId)
{
    m_productGroupId = productGroupId;
}

int AsterRcamsParameter::priority() const noexcept
{
    return m_priority;
}

void AsterRcamsParameter::setPriority(int priority) noexcept
{
    m_priority = priority;
}

double AsterRcamsParameter::creditRate() const noexcept
{
    return m_creditRate;
}

void AsterRcamsParameter::setCreditRate(double creditRate) noexcept
{
    m_creditRate = creditRate;
}

const std::string& AsterRcamsParameter::firstCombinationProductCode() const noexcept
{
    return m_firstCombinationProductCode;
}

void AsterRcamsParameter::setFirstCombinationProductCode(const std::string& firstCombinationProductCode)
{
    m_firstCombinationProductCode = firstCombinationProductCode;
}

const std::string& AsterRcamsParameter::secondCombinationProductCode() const noexcept
{
    return m_secondCombinationProductCode;
}

void AsterRcamsParameter::setSecondCombinationProductCode(const std::string& secondCombinationProductCode)
{
    m_secondCombinationProductCode = secondCombinationProductCode;
}

Aster::HedgeFlag AsterRcamsParameter::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterRcamsParameter::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

double AsterRcamsParameter::adjustment() const noexcept
{
    return m_adjustment;
}

void AsterRcamsParameter::setAdjustment(double adjustment) noexcept
{
    m_adjustment = adjustment;
}

bool AsterRcamsParameter::isValid() const noexcept
{
    if (!m_tradingDate.isValid() || !Aster::isValidCtpCode(m_exchangeCode, 8))
    {
        return false;
    }
    switch (m_kind)
    {
    case Kind::Instrument:
        return Aster::isValidCtpCode(m_productCode, 40) &&
               std::isfinite(m_hedgeRate) && m_hedgeRate >= 0.0 &&
               m_combinationProductCode.empty() &&
               m_productGroupId.empty() &&
               m_priority == -1 &&
               std::isnan(m_creditRate) &&
               m_firstCombinationProductCode.empty() &&
               m_secondCombinationProductCode.empty() &&
               m_hedgeFlag == Aster::HedgeFlag::Unknown &&
               std::isnan(m_adjustment);
    case Kind::Intra:
        return std::isfinite(m_hedgeRate) && m_hedgeRate >= 0.0 &&
               Aster::isValidCtpCode(m_combinationProductCode, 40) &&
               m_productCode.empty() &&
               m_productGroupId.empty() &&
               m_priority == -1 &&
               std::isnan(m_creditRate) &&
               m_firstCombinationProductCode.empty() &&
               m_secondCombinationProductCode.empty() &&
               m_hedgeFlag == Aster::HedgeFlag::Unknown &&
               std::isnan(m_adjustment);
    case Kind::Inter:
        return Aster::isValidCtpCode(m_productGroupId, 40) &&
               m_priority >= 0 &&
               std::isfinite(m_creditRate) && m_creditRate >= 0.0 &&
               Aster::isValidCtpCode(m_firstCombinationProductCode, 40) &&
               Aster::isValidCtpCode(m_secondCombinationProductCode, 40) &&
               m_productCode.empty() &&
               std::isnan(m_hedgeRate) &&
               m_combinationProductCode.empty() &&
               m_hedgeFlag == Aster::HedgeFlag::Unknown &&
               std::isnan(m_adjustment);
    case Kind::ShortOptionAdjustment:
        return Aster::isValidCtpCode(m_combinationProductCode, 40) &&
               m_hedgeFlag > Aster::HedgeFlag::Unknown &&
               m_hedgeFlag <= Aster::HedgeFlag::HedgeSpec &&
               std::isfinite(m_adjustment) &&
               m_productCode.empty() &&
               std::isnan(m_hedgeRate) &&
               m_productGroupId.empty() &&
               m_priority == -1 &&
               std::isnan(m_creditRate) &&
               m_firstCombinationProductCode.empty() &&
               m_secondCombinationProductCode.empty();
    default:
        return false;
    }
}

bool AsterRcamsParameter::isEmpty() const noexcept
{
    return m_kind == Kind::Unknown &&
           m_tradingDate.isNull() &&
           m_exchangeCode.empty() &&
           m_productCode.empty() &&
           std::isnan(m_hedgeRate) &&
           m_combinationProductCode.empty() &&
           m_productGroupId.empty() &&
           m_priority == -1 &&
           std::isnan(m_creditRate) &&
           m_firstCombinationProductCode.empty() &&
           m_secondCombinationProductCode.empty() &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           std::isnan(m_adjustment);
}

void AsterRcamsParameter::clear()
{
    *this = AsterRcamsParameter();
}
