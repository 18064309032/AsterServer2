#include <cmath>
#include <limits>

#include "astermarginrate.h"

AsterMarginRate::AsterMarginRate()
    : m_brokerId()
    , m_investorId()
    , m_investUnitId()
    , m_exchangeCode()
    , m_instrumentCode()
    , m_investorRange(Aster::InvestorRange::Unknown)
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_longMarginRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_longMarginRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_shortMarginRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_shortMarginRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_relative(false)
    , m_nativeInstrumentCode()
{
}

const std::string& AsterMarginRate::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterMarginRate::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterMarginRate::investorId() const noexcept
{
    return m_investorId;
}

void AsterMarginRate::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterMarginRate::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterMarginRate::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterMarginRate::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterMarginRate::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterMarginRate::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterMarginRate::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

Aster::InvestorRange AsterMarginRate::investorRange() const noexcept
{
    return m_investorRange;
}

void AsterMarginRate::setInvestorRange(Aster::InvestorRange investorRange) noexcept
{
    m_investorRange = investorRange;
}

Aster::HedgeFlag AsterMarginRate::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterMarginRate::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

double AsterMarginRate::longMarginRatioByMoney() const noexcept
{
    return m_longMarginRatioByMoney;
}

void AsterMarginRate::setLongMarginRatioByMoney(double longMarginRatioByMoney) noexcept
{
    m_longMarginRatioByMoney = longMarginRatioByMoney;
}

double AsterMarginRate::longMarginRatioByVolume() const noexcept
{
    return m_longMarginRatioByVolume;
}

void AsterMarginRate::setLongMarginRatioByVolume(double longMarginRatioByVolume) noexcept
{
    m_longMarginRatioByVolume = longMarginRatioByVolume;
}

double AsterMarginRate::shortMarginRatioByMoney() const noexcept
{
    return m_shortMarginRatioByMoney;
}

void AsterMarginRate::setShortMarginRatioByMoney(double shortMarginRatioByMoney) noexcept
{
    m_shortMarginRatioByMoney = shortMarginRatioByMoney;
}

double AsterMarginRate::shortMarginRatioByVolume() const noexcept
{
    return m_shortMarginRatioByVolume;
}

void AsterMarginRate::setShortMarginRatioByVolume(double shortMarginRatioByVolume) noexcept
{
    m_shortMarginRatioByVolume = shortMarginRatioByVolume;
}

bool AsterMarginRate::isRelative() const noexcept
{
    return m_relative;
}

void AsterMarginRate::setRelative(bool relative) noexcept
{
    m_relative = relative;
}

const std::string& AsterMarginRate::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterMarginRate::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

bool AsterMarginRate::isValid() const noexcept
{
    if ((!m_nativeInstrumentCode.empty() && !isValidCode(m_nativeInstrumentCode)))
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
    return m_hedgeFlag > Aster::HedgeFlag::Unknown && m_hedgeFlag <= Aster::HedgeFlag::HedgeSpec &&
           isValidRate(m_longMarginRatioByMoney) && isValidRate(m_longMarginRatioByVolume) &&
           isValidRate(m_shortMarginRatioByMoney) && isValidRate(m_shortMarginRatioByVolume);
}

bool AsterMarginRate::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_investorId.empty() && m_investUnitId.empty() && m_exchangeCode.empty() &&
           m_instrumentCode.empty() && m_investorRange == Aster::InvestorRange::Unknown &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown && std::isnan(m_longMarginRatioByMoney) &&
           std::isnan(m_longMarginRatioByVolume) && std::isnan(m_shortMarginRatioByMoney) &&
           std::isnan(m_shortMarginRatioByVolume) && !m_relative &&
           m_nativeInstrumentCode.empty();
}

void AsterMarginRate::clear()
{
    *this = AsterMarginRate();
}

bool AsterMarginRate::isValidRate(double rate) const noexcept
{
    return std::isfinite(rate) && (m_relative || rate >= 0.0);
}

bool AsterMarginRate::isValidCode(const std::string& code) noexcept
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
