#include <cmath>

#include "asterproduct.h"

AsterProduct::AsterProduct()
    : m_exchangeCode()
    , m_code()
    , m_name()
    , m_type(AsterProduct::Type::Unknown)
    , m_currency()
    , m_tradingHours()
    , m_exchangeProductCode()
    , m_multiplier(0)
    , m_priceTick(0.0)
    , m_minMarketOrderVolume(0)
    , m_maxMarketOrderVolume(0)
    , m_minLimitOrderVolume(0)
    , m_maxLimitOrderVolume(0)
    , m_positionType(PositionType::Unknown)
    , m_positionDateType(PositionDateType::Unknown)
    , m_closeDealType(CloseDealType::Unknown)
    , m_mortgageFundUseRange(MortgageFundUseRange::Unknown)
    , m_underlyingMultiple(0.0)
    , m_openLimitControlLevel(ControlLevel::Unknown)
    , m_orderFrequencyControlLevel(ControlLevel::Unknown)
{
}

bool AsterProduct::hasValidDefinition() const noexcept
{
    if ((!m_exchangeProductCode.empty() && !isValidCode(m_exchangeProductCode)) ||
        m_multiplier < 0 ||
        !std::isfinite(m_priceTick) || m_priceTick < 0.0 ||
        m_minMarketOrderVolume < 0 ||
        m_maxMarketOrderVolume < 0 ||
        m_minLimitOrderVolume < 0 ||
        m_maxLimitOrderVolume < 0 ||
        m_positionType < PositionType::Unknown || m_positionType > PositionType::Gross ||
        m_positionDateType < PositionDateType::Unknown || m_positionDateType > PositionDateType::NoHistory ||
        m_closeDealType < CloseDealType::Unknown || m_closeDealType > CloseDealType::SpeculationFirst ||
        m_mortgageFundUseRange < MortgageFundUseRange::Unknown || m_mortgageFundUseRange > MortgageFundUseRange::CnyThree ||
        !std::isfinite(m_underlyingMultiple) || m_underlyingMultiple < 0.0 ||
        m_openLimitControlLevel < ControlLevel::Unknown || m_openLimitControlLevel > ControlLevel::Instrument ||
        m_orderFrequencyControlLevel < ControlLevel::Unknown || m_orderFrequencyControlLevel > ControlLevel::Instrument ||
        m_minMarketOrderVolume > m_maxMarketOrderVolume ||
        m_minLimitOrderVolume > m_maxLimitOrderVolume)
    {
        return false;
    }
    if (!isValidCode(m_exchangeCode))
    {
        return false;
    }
    if (m_type <= AsterProduct::Type::Unknown || m_type > AsterProduct::Type::MetalIndex)
    {
        return false;
    }
    if (!isValidCode(m_code) || !isValidCode(m_currency))
    {
        return false;
    }
    return m_name.find_first_not_of(" \t\n\r\f\v") != std::string::npos && m_name.find('\0') == std::string::npos;
}

bool AsterProduct::isValid() const noexcept
{
    return hasValidDefinition() && m_tradingHours.isValid();
}

const std::string& AsterProduct::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterProduct::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterProduct::code() const noexcept
{
    return m_code;
}

void AsterProduct::setCode(const std::string& code)
{
    m_code = code;
}

const std::string& AsterProduct::name() const noexcept
{
    return m_name;
}

void AsterProduct::setName(const std::string& name)
{
    m_name = name;
}

AsterProduct::Type AsterProduct::type() const noexcept
{
    return m_type;
}

void AsterProduct::setType(AsterProduct::Type type) noexcept
{
    m_type = type;
}

const std::string& AsterProduct::currency() const noexcept
{
    return m_currency;
}

void AsterProduct::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

const AsterTradingHours& AsterProduct::tradingHours() const noexcept
{
    return m_tradingHours;
}

void AsterProduct::setTradingHours(const AsterTradingHours& tradingHours)
{
    m_tradingHours = tradingHours;
}

const std::string& AsterProduct::exchangeProductCode() const noexcept
{
    return m_exchangeProductCode;
}

void AsterProduct::setExchangeProductCode(const std::string& exchangeProductCode)
{
    m_exchangeProductCode = exchangeProductCode;
}

int AsterProduct::multiplier() const noexcept
{
    return m_multiplier;
}

void AsterProduct::setMultiplier(int multiplier) noexcept
{
    m_multiplier = multiplier;
}

double AsterProduct::priceTick() const noexcept
{
    return m_priceTick;
}

void AsterProduct::setPriceTick(double priceTick) noexcept
{
    m_priceTick = priceTick;
}

int AsterProduct::minMarketOrderVolume() const noexcept
{
    return m_minMarketOrderVolume;
}

void AsterProduct::setMinMarketOrderVolume(int minMarketOrderVolume) noexcept
{
    m_minMarketOrderVolume = minMarketOrderVolume;
}

int AsterProduct::maxMarketOrderVolume() const noexcept
{
    return m_maxMarketOrderVolume;
}

void AsterProduct::setMaxMarketOrderVolume(int maxMarketOrderVolume) noexcept
{
    m_maxMarketOrderVolume = maxMarketOrderVolume;
}

int AsterProduct::minLimitOrderVolume() const noexcept
{
    return m_minLimitOrderVolume;
}

void AsterProduct::setMinLimitOrderVolume(int minLimitOrderVolume) noexcept
{
    m_minLimitOrderVolume = minLimitOrderVolume;
}

int AsterProduct::maxLimitOrderVolume() const noexcept
{
    return m_maxLimitOrderVolume;
}

void AsterProduct::setMaxLimitOrderVolume(int maxLimitOrderVolume) noexcept
{
    m_maxLimitOrderVolume = maxLimitOrderVolume;
}

AsterProduct::PositionType AsterProduct::positionType() const noexcept
{
    return m_positionType;
}

void AsterProduct::setPositionType(PositionType positionType) noexcept
{
    m_positionType = positionType;
}

AsterProduct::PositionDateType AsterProduct::positionDateType() const noexcept
{
    return m_positionDateType;
}

void AsterProduct::setPositionDateType(PositionDateType positionDateType) noexcept
{
    m_positionDateType = positionDateType;
}

AsterProduct::CloseDealType AsterProduct::closeDealType() const noexcept
{
    return m_closeDealType;
}

void AsterProduct::setCloseDealType(CloseDealType closeDealType) noexcept
{
    m_closeDealType = closeDealType;
}

AsterProduct::MortgageFundUseRange AsterProduct::mortgageFundUseRange() const noexcept
{
    return m_mortgageFundUseRange;
}

void AsterProduct::setMortgageFundUseRange(MortgageFundUseRange mortgageFundUseRange) noexcept
{
    m_mortgageFundUseRange = mortgageFundUseRange;
}

double AsterProduct::underlyingMultiple() const noexcept
{
    return m_underlyingMultiple;
}

void AsterProduct::setUnderlyingMultiple(double underlyingMultiple) noexcept
{
    m_underlyingMultiple = underlyingMultiple;
}

AsterProduct::ControlLevel AsterProduct::openLimitControlLevel() const noexcept
{
    return m_openLimitControlLevel;
}

void AsterProduct::setOpenLimitControlLevel(ControlLevel openLimitControlLevel) noexcept
{
    m_openLimitControlLevel = openLimitControlLevel;
}

AsterProduct::ControlLevel AsterProduct::orderFrequencyControlLevel() const noexcept
{
    return m_orderFrequencyControlLevel;
}

void AsterProduct::setOrderFrequencyControlLevel(ControlLevel orderFrequencyControlLevel) noexcept
{
    m_orderFrequencyControlLevel = orderFrequencyControlLevel;
}

bool AsterProduct::operator==(const AsterProduct& other) const noexcept
{
    return m_exchangeCode == other.m_exchangeCode && m_code == other.m_code && m_name == other.m_name &&
           m_type == other.m_type && m_currency == other.m_currency && m_tradingHours == other.m_tradingHours &&
           m_exchangeProductCode == other.m_exchangeProductCode &&
           m_multiplier == other.m_multiplier &&
           m_priceTick == other.m_priceTick &&
           m_minMarketOrderVolume == other.m_minMarketOrderVolume &&
           m_maxMarketOrderVolume == other.m_maxMarketOrderVolume &&
           m_minLimitOrderVolume == other.m_minLimitOrderVolume &&
           m_maxLimitOrderVolume == other.m_maxLimitOrderVolume &&
           m_positionType == other.m_positionType &&
           m_positionDateType == other.m_positionDateType &&
           m_closeDealType == other.m_closeDealType &&
           m_mortgageFundUseRange == other.m_mortgageFundUseRange &&
           m_underlyingMultiple == other.m_underlyingMultiple &&
           m_openLimitControlLevel == other.m_openLimitControlLevel &&
           m_orderFrequencyControlLevel == other.m_orderFrequencyControlLevel;
}

bool AsterProduct::isValidCode(const std::string& code) noexcept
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
