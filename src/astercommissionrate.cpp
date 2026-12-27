#include <cmath>
#include <limits>

#include "astercommissionrate.h"

AsterCommissionRate::AsterCommissionRate()
    : m_brokerId()
    , m_investorId()
    , m_investUnitId()
    , m_exchangeCode()
    , m_instrumentCode()
    , m_investorRange(Aster::InvestorRange::Unknown)
    , m_businessType(Aster::BusinessType::Unknown)
    , m_openRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_openRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_closeRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_closeRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_closeTodayRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_closeTodayRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_nativeInstrumentCode()
    , m_strikeRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_strikeRatioByVolume(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterCommissionRate::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterCommissionRate::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterCommissionRate::investorId() const noexcept
{
    return m_investorId;
}

void AsterCommissionRate::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterCommissionRate::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterCommissionRate::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterCommissionRate::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterCommissionRate::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterCommissionRate::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterCommissionRate::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

Aster::InvestorRange AsterCommissionRate::investorRange() const noexcept
{
    return m_investorRange;
}

void AsterCommissionRate::setInvestorRange(Aster::InvestorRange investorRange) noexcept
{
    m_investorRange = investorRange;
}

Aster::BusinessType AsterCommissionRate::businessType() const noexcept
{
    return m_businessType;
}

void AsterCommissionRate::setBusinessType(Aster::BusinessType businessType) noexcept
{
    m_businessType = businessType;
}

double AsterCommissionRate::openRatioByMoney() const noexcept
{
    return m_openRatioByMoney;
}

void AsterCommissionRate::setOpenRatioByMoney(double openRatioByMoney) noexcept
{
    m_openRatioByMoney = openRatioByMoney;
}

double AsterCommissionRate::openRatioByVolume() const noexcept
{
    return m_openRatioByVolume;
}

void AsterCommissionRate::setOpenRatioByVolume(double openRatioByVolume) noexcept
{
    m_openRatioByVolume = openRatioByVolume;
}

double AsterCommissionRate::closeRatioByMoney() const noexcept
{
    return m_closeRatioByMoney;
}

void AsterCommissionRate::setCloseRatioByMoney(double closeRatioByMoney) noexcept
{
    m_closeRatioByMoney = closeRatioByMoney;
}

double AsterCommissionRate::closeRatioByVolume() const noexcept
{
    return m_closeRatioByVolume;
}

void AsterCommissionRate::setCloseRatioByVolume(double closeRatioByVolume) noexcept
{
    m_closeRatioByVolume = closeRatioByVolume;
}

double AsterCommissionRate::closeTodayRatioByMoney() const noexcept
{
    return m_closeTodayRatioByMoney;
}

void AsterCommissionRate::setCloseTodayRatioByMoney(double closeTodayRatioByMoney) noexcept
{
    m_closeTodayRatioByMoney = closeTodayRatioByMoney;
}

double AsterCommissionRate::closeTodayRatioByVolume() const noexcept
{
    return m_closeTodayRatioByVolume;
}

void AsterCommissionRate::setCloseTodayRatioByVolume(double closeTodayRatioByVolume) noexcept
{
    m_closeTodayRatioByVolume = closeTodayRatioByVolume;
}

const std::string& AsterCommissionRate::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterCommissionRate::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

double AsterCommissionRate::strikeRatioByMoney() const noexcept
{
    return m_strikeRatioByMoney;
}

void AsterCommissionRate::setStrikeRatioByMoney(double strikeRatioByMoney) noexcept
{
    m_strikeRatioByMoney = strikeRatioByMoney;
}

double AsterCommissionRate::strikeRatioByVolume() const noexcept
{
    return m_strikeRatioByVolume;
}

void AsterCommissionRate::setStrikeRatioByVolume(double strikeRatioByVolume) noexcept
{
    m_strikeRatioByVolume = strikeRatioByVolume;
}

bool AsterCommissionRate::isValid() const noexcept
{
    if ((!m_nativeInstrumentCode.empty() && !isValidCode(m_nativeInstrumentCode)) ||
        (!std::isnan(m_strikeRatioByMoney) && !isValidRate(m_strikeRatioByMoney)) ||
        (!std::isnan(m_strikeRatioByVolume) && !isValidRate(m_strikeRatioByVolume)))
    {
        return false;
    }
    if (!isValidCode(m_brokerId) || (m_instrumentCode.empty() && m_nativeInstrumentCode.empty()) ||
        (!m_instrumentCode.empty() && !isValidCode(m_instrumentCode)) ||
        (!m_exchangeCode.empty() && !isValidCode(m_exchangeCode)) ||
        (!m_investUnitId.empty() && !isValidCode(m_investUnitId)) ||
        m_investorRange <= Aster::InvestorRange::Unknown || m_investorRange > Aster::InvestorRange::Single ||
        ((m_investorRange != Aster::InvestorRange::All || !m_investorId.empty()) && !isValidCode(m_investorId)))
    {
        return false;
    }
    return m_businessType > Aster::BusinessType::Unknown && m_businessType <= Aster::BusinessType::Stock &&
           isValidRate(m_openRatioByMoney) && isValidRate(m_openRatioByVolume) &&
           isValidRate(m_closeRatioByMoney) && isValidRate(m_closeRatioByVolume) &&
           isValidRate(m_closeTodayRatioByMoney) && isValidRate(m_closeTodayRatioByVolume);
}

bool AsterCommissionRate::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_investorId.empty() && m_investUnitId.empty() && m_exchangeCode.empty() &&
           m_instrumentCode.empty() && m_investorRange == Aster::InvestorRange::Unknown &&
           m_businessType == Aster::BusinessType::Unknown && std::isnan(m_openRatioByMoney) &&
           std::isnan(m_openRatioByVolume) && std::isnan(m_closeRatioByMoney) &&
           std::isnan(m_closeRatioByVolume) && std::isnan(m_closeTodayRatioByMoney) &&
           std::isnan(m_closeTodayRatioByVolume) &&
           m_nativeInstrumentCode.empty() &&
           std::isnan(m_strikeRatioByMoney) &&
           std::isnan(m_strikeRatioByVolume);
}

void AsterCommissionRate::clear()
{
    *this = AsterCommissionRate();
}

bool AsterCommissionRate::isValidRate(double rate) noexcept
{
    return std::isfinite(rate) && rate >= 0.0;
}

bool AsterCommissionRate::isValidCode(const std::string& code) noexcept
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
