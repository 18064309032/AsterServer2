#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterorderfeerate.h"

AsterOrderFeeRate::AsterOrderFeeRate()
    : m_brokerId()
    , m_investorId()
    , m_investUnitId()
    , m_exchangeCode()
    , m_instrumentCode()
    , m_nativeInstrumentCode()
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_investorRange(Aster::InvestorRange::Unknown)
    , m_orderByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_cancelByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_orderByTrade(std::numeric_limits<double>::quiet_NaN())
    , m_cancelByTrade(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterOrderFeeRate::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterOrderFeeRate::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterOrderFeeRate::investorId() const noexcept
{
    return m_investorId;
}

void AsterOrderFeeRate::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterOrderFeeRate::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterOrderFeeRate::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterOrderFeeRate::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterOrderFeeRate::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterOrderFeeRate::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterOrderFeeRate::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterOrderFeeRate::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterOrderFeeRate::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

Aster::HedgeFlag AsterOrderFeeRate::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterOrderFeeRate::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

Aster::InvestorRange AsterOrderFeeRate::investorRange() const noexcept
{
    return m_investorRange;
}

void AsterOrderFeeRate::setInvestorRange(Aster::InvestorRange investorRange) noexcept
{
    m_investorRange = investorRange;
}

double AsterOrderFeeRate::orderByVolume() const noexcept
{
    return m_orderByVolume;
}

void AsterOrderFeeRate::setOrderByVolume(double orderByVolume) noexcept
{
    m_orderByVolume = orderByVolume;
}

double AsterOrderFeeRate::cancelByVolume() const noexcept
{
    return m_cancelByVolume;
}

void AsterOrderFeeRate::setCancelByVolume(double cancelByVolume) noexcept
{
    m_cancelByVolume = cancelByVolume;
}

double AsterOrderFeeRate::orderByTrade() const noexcept
{
    return m_orderByTrade;
}

void AsterOrderFeeRate::setOrderByTrade(double orderByTrade) noexcept
{
    m_orderByTrade = orderByTrade;
}

double AsterOrderFeeRate::cancelByTrade() const noexcept
{
    return m_cancelByTrade;
}

void AsterOrderFeeRate::setCancelByTrade(double cancelByTrade) noexcept
{
    m_cancelByTrade = cancelByTrade;
}

bool AsterOrderFeeRate::isValid() const noexcept
{
    return m_hedgeFlag > Aster::HedgeFlag::Unknown &&
           m_hedgeFlag <= Aster::HedgeFlag::HedgeSpec &&
           m_investorRange > Aster::InvestorRange::Unknown &&
           m_investorRange <= Aster::InvestorRange::Single &&
           std::isfinite(m_orderByVolume) &&
           std::isfinite(m_cancelByVolume) &&
           std::isfinite(m_orderByTrade) &&
           std::isfinite(m_cancelByTrade) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           (!m_nativeInstrumentCode.empty() || !m_instrumentCode.empty()) &&
           (m_investorRange == Aster::InvestorRange::All || Aster::isValidCtpCode(m_investorId, 12)) &&
           m_orderByVolume >= 0.0 &&
           m_cancelByVolume >= 0.0 &&
           m_orderByTrade >= 0.0 &&
           m_cancelByTrade >= 0.0;
}

bool AsterOrderFeeRate::isEmpty() const noexcept
{
    return m_brokerId.empty() &&
           m_investorId.empty() &&
           m_investUnitId.empty() &&
           m_exchangeCode.empty() &&
           m_instrumentCode.empty() &&
           m_nativeInstrumentCode.empty() &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           m_investorRange == Aster::InvestorRange::Unknown &&
           std::isnan(m_orderByVolume) &&
           std::isnan(m_cancelByVolume) &&
           std::isnan(m_orderByTrade) &&
           std::isnan(m_cancelByTrade);
}

void AsterOrderFeeRate::clear()
{
    *this = AsterOrderFeeRate();
}
