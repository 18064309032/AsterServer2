#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "astermarginrateadjustment.h"

AsterMarginRateAdjustment::AsterMarginRateAdjustment()
    : m_brokerId()
    , m_instrumentCode()
    , m_nativeInstrumentCode()
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_longMarginRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_longMarginRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_shortMarginRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_shortMarginRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeLongMarginRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeLongMarginRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeShortMarginRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeShortMarginRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_independentLongMarginRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_independentLongMarginRatioByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_independentShortMarginRatioByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_independentShortMarginRatioByVolume(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterMarginRateAdjustment::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterMarginRateAdjustment::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterMarginRateAdjustment::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterMarginRateAdjustment::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterMarginRateAdjustment::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterMarginRateAdjustment::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

Aster::HedgeFlag AsterMarginRateAdjustment::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterMarginRateAdjustment::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

double AsterMarginRateAdjustment::longMarginRatioByMoney() const noexcept
{
    return m_longMarginRatioByMoney;
}

void AsterMarginRateAdjustment::setLongMarginRatioByMoney(double longMarginRatioByMoney) noexcept
{
    m_longMarginRatioByMoney = longMarginRatioByMoney;
}

double AsterMarginRateAdjustment::longMarginRatioByVolume() const noexcept
{
    return m_longMarginRatioByVolume;
}

void AsterMarginRateAdjustment::setLongMarginRatioByVolume(double longMarginRatioByVolume) noexcept
{
    m_longMarginRatioByVolume = longMarginRatioByVolume;
}

double AsterMarginRateAdjustment::shortMarginRatioByMoney() const noexcept
{
    return m_shortMarginRatioByMoney;
}

void AsterMarginRateAdjustment::setShortMarginRatioByMoney(double shortMarginRatioByMoney) noexcept
{
    m_shortMarginRatioByMoney = shortMarginRatioByMoney;
}

double AsterMarginRateAdjustment::shortMarginRatioByVolume() const noexcept
{
    return m_shortMarginRatioByVolume;
}

void AsterMarginRateAdjustment::setShortMarginRatioByVolume(double shortMarginRatioByVolume) noexcept
{
    m_shortMarginRatioByVolume = shortMarginRatioByVolume;
}

double AsterMarginRateAdjustment::exchangeLongMarginRatioByMoney() const noexcept
{
    return m_exchangeLongMarginRatioByMoney;
}

void AsterMarginRateAdjustment::setExchangeLongMarginRatioByMoney(double exchangeLongMarginRatioByMoney) noexcept
{
    m_exchangeLongMarginRatioByMoney = exchangeLongMarginRatioByMoney;
}

double AsterMarginRateAdjustment::exchangeLongMarginRatioByVolume() const noexcept
{
    return m_exchangeLongMarginRatioByVolume;
}

void AsterMarginRateAdjustment::setExchangeLongMarginRatioByVolume(double exchangeLongMarginRatioByVolume) noexcept
{
    m_exchangeLongMarginRatioByVolume = exchangeLongMarginRatioByVolume;
}

double AsterMarginRateAdjustment::exchangeShortMarginRatioByMoney() const noexcept
{
    return m_exchangeShortMarginRatioByMoney;
}

void AsterMarginRateAdjustment::setExchangeShortMarginRatioByMoney(double exchangeShortMarginRatioByMoney) noexcept
{
    m_exchangeShortMarginRatioByMoney = exchangeShortMarginRatioByMoney;
}

double AsterMarginRateAdjustment::exchangeShortMarginRatioByVolume() const noexcept
{
    return m_exchangeShortMarginRatioByVolume;
}

void AsterMarginRateAdjustment::setExchangeShortMarginRatioByVolume(double exchangeShortMarginRatioByVolume) noexcept
{
    m_exchangeShortMarginRatioByVolume = exchangeShortMarginRatioByVolume;
}

double AsterMarginRateAdjustment::independentLongMarginRatioByMoney() const noexcept
{
    return m_independentLongMarginRatioByMoney;
}

void AsterMarginRateAdjustment::setIndependentLongMarginRatioByMoney(double independentLongMarginRatioByMoney) noexcept
{
    m_independentLongMarginRatioByMoney = independentLongMarginRatioByMoney;
}

double AsterMarginRateAdjustment::independentLongMarginRatioByVolume() const noexcept
{
    return m_independentLongMarginRatioByVolume;
}

void AsterMarginRateAdjustment::setIndependentLongMarginRatioByVolume(double independentLongMarginRatioByVolume) noexcept
{
    m_independentLongMarginRatioByVolume = independentLongMarginRatioByVolume;
}

double AsterMarginRateAdjustment::independentShortMarginRatioByMoney() const noexcept
{
    return m_independentShortMarginRatioByMoney;
}

void AsterMarginRateAdjustment::setIndependentShortMarginRatioByMoney(double independentShortMarginRatioByMoney) noexcept
{
    m_independentShortMarginRatioByMoney = independentShortMarginRatioByMoney;
}

double AsterMarginRateAdjustment::independentShortMarginRatioByVolume() const noexcept
{
    return m_independentShortMarginRatioByVolume;
}

void AsterMarginRateAdjustment::setIndependentShortMarginRatioByVolume(double independentShortMarginRatioByVolume) noexcept
{
    m_independentShortMarginRatioByVolume = independentShortMarginRatioByVolume;
}

bool AsterMarginRateAdjustment::isValid() const noexcept
{
    return m_hedgeFlag > Aster::HedgeFlag::Unknown &&
           m_hedgeFlag <= Aster::HedgeFlag::HedgeSpec &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           (!m_nativeInstrumentCode.empty() || !m_instrumentCode.empty()) &&
           std::isfinite(m_longMarginRatioByMoney) &&
           std::isfinite(m_longMarginRatioByVolume) &&
           std::isfinite(m_shortMarginRatioByMoney) &&
           std::isfinite(m_shortMarginRatioByVolume) &&
           std::isfinite(m_exchangeLongMarginRatioByMoney) &&
           std::isfinite(m_exchangeLongMarginRatioByVolume) &&
           std::isfinite(m_exchangeShortMarginRatioByMoney) &&
           std::isfinite(m_exchangeShortMarginRatioByVolume) &&
           std::isfinite(m_independentLongMarginRatioByMoney) &&
           std::isfinite(m_independentLongMarginRatioByVolume) &&
           std::isfinite(m_independentShortMarginRatioByMoney) &&
           std::isfinite(m_independentShortMarginRatioByVolume);
}

bool AsterMarginRateAdjustment::isEmpty() const noexcept
{
    return m_brokerId.empty() &&
           m_instrumentCode.empty() &&
           m_nativeInstrumentCode.empty() &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           std::isnan(m_longMarginRatioByMoney) &&
           std::isnan(m_longMarginRatioByVolume) &&
           std::isnan(m_shortMarginRatioByMoney) &&
           std::isnan(m_shortMarginRatioByVolume) &&
           std::isnan(m_exchangeLongMarginRatioByMoney) &&
           std::isnan(m_exchangeLongMarginRatioByVolume) &&
           std::isnan(m_exchangeShortMarginRatioByMoney) &&
           std::isnan(m_exchangeShortMarginRatioByVolume) &&
           std::isnan(m_independentLongMarginRatioByMoney) &&
           std::isnan(m_independentLongMarginRatioByVolume) &&
           std::isnan(m_independentShortMarginRatioByMoney) &&
           std::isnan(m_independentShortMarginRatioByVolume);
}

void AsterMarginRateAdjustment::clear()
{
    *this = AsterMarginRateAdjustment();
}
