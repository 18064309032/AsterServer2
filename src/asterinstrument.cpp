#include <algorithm>
#include <cmath>
#include <format>
#include <limits>

#include "asterinstrument.h"

AsterInstrument::AsterInstrument()
    : m_productCode()
    , m_nativeCode()
    , m_deliveryYear(0)
    , m_deliveryMonth(0)
    , m_name()
    , m_multiplier(0)
    , m_priceTick(0.0)
    , m_minMarketOrderVolume(0)
    , m_maxMarketOrderVolume(0)
    , m_minLimitOrderVolume(0)
    , m_maxLimitOrderVolume(0)
    , m_createDate()
    , m_openDate()
    , m_expireDate()
    , m_startDeliveryDate()
    , m_endDeliveryDate()
    , m_lifePhase(AsterInstrument::LifePhase::Unknown)
    , m_trading(false)
    , m_positionType(AsterProduct::PositionType::Unknown)
    , m_positionDateType(AsterProduct::PositionDateType::Unknown)
    , m_longMarginRatio(0.0)
    , m_shortMarginRatio(0.0)
    , m_maxMarginSide(false)
    , m_exchangeCode()
    , m_nativeProductCode()
    , m_exchangeInstrumentCode()
    , m_productType(AsterProduct::Type::Unknown)
    , m_strikePrice(0.0)
    , m_optionType(OptionType::Unknown)
    , m_underlyingInstrumentCode()
    , m_underlyingMultiple(0.0)
    , m_combinationType(CombinationType::Unknown)
{
}

bool AsterInstrument::isValid() const noexcept
{
    if ((!m_exchangeCode.empty() && !isValidCode(m_exchangeCode)) ||
        (!m_nativeProductCode.empty() && !isValidCode(m_nativeProductCode)) ||
        (!m_exchangeInstrumentCode.empty() && !isValidCode(m_exchangeInstrumentCode)) ||
        m_productType < AsterProduct::Type::Unknown || m_productType > AsterProduct::Type::MetalIndex ||
        !std::isfinite(m_strikePrice) || m_strikePrice < 0.0 ||
        m_optionType < OptionType::Unknown || m_optionType > OptionType::Put ||
        (!m_underlyingInstrumentCode.empty() && !isValidCode(m_underlyingInstrumentCode)) ||
        !std::isfinite(m_underlyingMultiple) || m_underlyingMultiple < 0.0 ||
        m_combinationType < CombinationType::Unknown || m_combinationType > CombinationType::SellVertical)
    {
        return false;
    }
    if ((m_productType == AsterProduct::Type::FuturesOption || m_productType == AsterProduct::Type::SpotOption) &&
        (m_optionType == OptionType::Unknown || m_underlyingInstrumentCode.empty() || m_strikePrice <= 0.0))
    {
        return false;
    }
    if (!isValidCode(m_productCode) || !hasValidDelivery())
    {
        return false;
    }
    if (m_name.find_first_not_of(" \t\n\r\f\v") == std::string::npos || m_name.find('\0') != std::string::npos ||
        !std::isfinite(tickValue()) || !isValidLimitOrderVolume(m_minLimitOrderVolume))
    {
        return false;
    }
    if ((m_minMarketOrderVolume != 0 || m_maxMarketOrderVolume != 0) &&
        !isValidMarketOrderVolume(m_minMarketOrderVolume))
    {
        return false;
    }
    if (!isListed(m_openDate) || (m_createDate.isValid() && m_createDate > m_openDate) ||
        m_startDeliveryDate.isValid() != m_endDeliveryDate.isValid() ||
        (m_startDeliveryDate.isValid() && m_startDeliveryDate > m_endDeliveryDate))
    {
        return false;
    }
    if (m_lifePhase <= AsterInstrument::LifePhase::Unknown || m_lifePhase > AsterInstrument::LifePhase::Expired ||
        m_positionType < AsterProduct::PositionType::Unknown || m_positionType > AsterProduct::PositionType::Gross ||
        m_positionDateType < AsterProduct::PositionDateType::Unknown || m_positionDateType > AsterProduct::PositionDateType::NoHistory ||
        !std::isfinite(m_longMarginRatio) || m_longMarginRatio < 0.0 ||
        !std::isfinite(m_shortMarginRatio) || m_shortMarginRatio < 0.0)
    {
        return false;
    }
    return isValidCode(m_nativeCode);
}

const std::string& AsterInstrument::productCode() const noexcept
{
    return m_productCode;
}

void AsterInstrument::setProductCode(const std::string& productCode)
{
    m_productCode = productCode;
}

std::string AsterInstrument::code() const
{
    if ((m_productType != AsterProduct::Type::Unknown && m_productType != AsterProduct::Type::Futures) ||
        m_optionType != OptionType::Unknown || m_combinationType != CombinationType::Unknown ||
        !isValidCode(m_productCode) || !hasValidDelivery())
    {
        return std::string();
    }
    return std::format("{}{:02}{:02}", m_productCode, m_deliveryYear % 100, m_deliveryMonth);
}

const std::string& AsterInstrument::nativeCode() const noexcept
{
    return m_nativeCode;
}

void AsterInstrument::setNativeCode(const std::string& code)
{
    m_nativeCode = code;
}

int AsterInstrument::deliveryYear() const noexcept
{
    return m_deliveryYear;
}

int AsterInstrument::deliveryMonth() const noexcept
{
    return m_deliveryMonth;
}

void AsterInstrument::setDelivery(int year, int month) noexcept
{
    m_deliveryYear = year;
    m_deliveryMonth = month;
}

const std::string& AsterInstrument::name() const noexcept
{
    return m_name;
}

void AsterInstrument::setName(const std::string& name)
{
    m_name = name;
}

int AsterInstrument::multiplier() const noexcept
{
    return m_multiplier;
}

void AsterInstrument::setMultiplier(int multiplier) noexcept
{
    m_multiplier = multiplier;
}

double AsterInstrument::priceTick() const noexcept
{
    return m_priceTick;
}

void AsterInstrument::setPriceTick(double priceTick) noexcept
{
    m_priceTick = priceTick;
}

int AsterInstrument::minMarketOrderVolume() const noexcept
{
    return m_minMarketOrderVolume;
}

void AsterInstrument::setMinMarketOrderVolume(int minMarketOrderVolume) noexcept
{
    m_minMarketOrderVolume = minMarketOrderVolume;
}

int AsterInstrument::maxMarketOrderVolume() const noexcept
{
    return m_maxMarketOrderVolume;
}

void AsterInstrument::setMaxMarketOrderVolume(int maxMarketOrderVolume) noexcept
{
    m_maxMarketOrderVolume = maxMarketOrderVolume;
}

int AsterInstrument::minLimitOrderVolume() const noexcept
{
    return m_minLimitOrderVolume;
}

void AsterInstrument::setMinLimitOrderVolume(int minLimitOrderVolume) noexcept
{
    m_minLimitOrderVolume = minLimitOrderVolume;
}

int AsterInstrument::maxLimitOrderVolume() const noexcept
{
    return m_maxLimitOrderVolume;
}

void AsterInstrument::setMaxLimitOrderVolume(int maxLimitOrderVolume) noexcept
{
    m_maxLimitOrderVolume = maxLimitOrderVolume;
}

const AsterDate& AsterInstrument::createDate() const noexcept
{
    return m_createDate;
}

void AsterInstrument::setCreateDate(const AsterDate& createDate) noexcept
{
    m_createDate = createDate;
}

const AsterDate& AsterInstrument::openDate() const noexcept
{
    return m_openDate;
}

void AsterInstrument::setOpenDate(const AsterDate& openDate) noexcept
{
    m_openDate = openDate;
}

const AsterDate& AsterInstrument::expireDate() const noexcept
{
    return m_expireDate;
}

void AsterInstrument::setExpireDate(const AsterDate& expireDate) noexcept
{
    m_expireDate = expireDate;
}

const AsterDate& AsterInstrument::startDeliveryDate() const noexcept
{
    return m_startDeliveryDate;
}

void AsterInstrument::setStartDeliveryDate(const AsterDate& startDeliveryDate) noexcept
{
    m_startDeliveryDate = startDeliveryDate;
}

const AsterDate& AsterInstrument::endDeliveryDate() const noexcept
{
    return m_endDeliveryDate;
}

void AsterInstrument::setEndDeliveryDate(const AsterDate& endDeliveryDate) noexcept
{
    m_endDeliveryDate = endDeliveryDate;
}

AsterInstrument::LifePhase AsterInstrument::lifePhase() const noexcept
{
    return m_lifePhase;
}

void AsterInstrument::setLifePhase(AsterInstrument::LifePhase lifePhase) noexcept
{
    m_lifePhase = lifePhase;
}

bool AsterInstrument::isTrading() const noexcept
{
    return m_trading;
}

void AsterInstrument::setTrading(bool trading) noexcept
{
    m_trading = trading;
}

AsterProduct::PositionType AsterInstrument::positionType() const noexcept
{
    return m_positionType;
}

void AsterInstrument::setPositionType(AsterProduct::PositionType positionType) noexcept
{
    m_positionType = positionType;
}

AsterProduct::PositionDateType AsterInstrument::positionDateType() const noexcept
{
    return m_positionDateType;
}

void AsterInstrument::setPositionDateType(AsterProduct::PositionDateType positionDateType) noexcept
{
    m_positionDateType = positionDateType;
}

double AsterInstrument::longMarginRatio() const noexcept
{
    return m_longMarginRatio;
}

void AsterInstrument::setLongMarginRatio(double longMarginRatio) noexcept
{
    m_longMarginRatio = longMarginRatio;
}

double AsterInstrument::shortMarginRatio() const noexcept
{
    return m_shortMarginRatio;
}

void AsterInstrument::setShortMarginRatio(double shortMarginRatio) noexcept
{
    m_shortMarginRatio = shortMarginRatio;
}

bool AsterInstrument::usesMaxMarginSide() const noexcept
{
    return m_maxMarginSide;
}

void AsterInstrument::setMaxMarginSide(bool maxMarginSide) noexcept
{
    m_maxMarginSide = maxMarginSide;
}

const std::string& AsterInstrument::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterInstrument::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterInstrument::nativeProductCode() const noexcept
{
    return m_nativeProductCode;
}

void AsterInstrument::setNativeProductCode(const std::string& nativeProductCode)
{
    m_nativeProductCode = nativeProductCode;
}

const std::string& AsterInstrument::exchangeInstrumentCode() const noexcept
{
    return m_exchangeInstrumentCode;
}

void AsterInstrument::setExchangeInstrumentCode(const std::string& exchangeInstrumentCode)
{
    m_exchangeInstrumentCode = exchangeInstrumentCode;
}

AsterProduct::Type AsterInstrument::productType() const noexcept
{
    return m_productType;
}

void AsterInstrument::setProductType(AsterProduct::Type productType) noexcept
{
    m_productType = productType;
}

double AsterInstrument::strikePrice() const noexcept
{
    return m_strikePrice;
}

void AsterInstrument::setStrikePrice(double strikePrice) noexcept
{
    m_strikePrice = strikePrice;
}

AsterInstrument::OptionType AsterInstrument::optionType() const noexcept
{
    return m_optionType;
}

void AsterInstrument::setOptionType(OptionType optionType) noexcept
{
    m_optionType = optionType;
}

const std::string& AsterInstrument::underlyingInstrumentCode() const noexcept
{
    return m_underlyingInstrumentCode;
}

void AsterInstrument::setUnderlyingInstrumentCode(const std::string& underlyingInstrumentCode)
{
    m_underlyingInstrumentCode = underlyingInstrumentCode;
}

double AsterInstrument::underlyingMultiple() const noexcept
{
    return m_underlyingMultiple;
}

void AsterInstrument::setUnderlyingMultiple(double underlyingMultiple) noexcept
{
    m_underlyingMultiple = underlyingMultiple;
}

AsterInstrument::CombinationType AsterInstrument::combinationType() const noexcept
{
    return m_combinationType;
}

void AsterInstrument::setCombinationType(CombinationType combinationType) noexcept
{
    m_combinationType = combinationType;
}

bool AsterInstrument::isListed(const AsterDate& date) const noexcept
{
    return date.isValid() && m_openDate.isValid() && m_expireDate.isValid() &&
           m_openDate <= date && date <= m_expireDate;
}

bool AsterInstrument::isExpired(const AsterDate& date) const noexcept
{
    return date.isValid() && m_expireDate.isValid() && date > m_expireDate;
}

bool AsterInstrument::isValidPrice(double price) const noexcept
{
    if (!std::isfinite(price) || price <= 0.0 || !std::isfinite(m_priceTick) || m_priceTick <= 0.0)
    {
        return false;
    }
    const double ticks = price / m_priceTick;
    if (!std::isfinite(ticks) || ticks < 0.5)
    {
        return false;
    }
    const double tolerance = std::min(1e-6, 4.0 * std::numeric_limits<double>::epsilon() * ticks);
    return std::abs(ticks - std::round(ticks)) <= tolerance;
}

bool AsterInstrument::isValidMarketOrderVolume(int volume) const noexcept
{
    return m_minMarketOrderVolume > 0 && volume >= m_minMarketOrderVolume && volume <= m_maxMarketOrderVolume;
}

bool AsterInstrument::isValidLimitOrderVolume(int volume) const noexcept
{
    return m_minLimitOrderVolume > 0 && volume >= m_minLimitOrderVolume && volume <= m_maxLimitOrderVolume;
}

double AsterInstrument::tickValue() const noexcept
{
    const double value = m_priceTick * m_multiplier;
    if (m_multiplier <= 0 || !std::isfinite(value) || value <= 0.0)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return value;
}

double AsterInstrument::turnover(double price, int volume) const noexcept
{
    if (m_multiplier <= 0 || volume <= 0 || !std::isfinite(price) || price <= 0.0)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double amount = price * m_multiplier * volume;
    return std::isfinite(amount) ? amount : std::numeric_limits<double>::quiet_NaN();
}

bool AsterInstrument::operator==(const AsterInstrument& other) const noexcept
{
    return m_productCode == other.m_productCode && m_nativeCode == other.m_nativeCode &&
           m_deliveryYear == other.m_deliveryYear && m_deliveryMonth == other.m_deliveryMonth &&
           m_name == other.m_name &&
           m_multiplier == other.m_multiplier &&
           m_priceTick == other.m_priceTick &&
           m_minMarketOrderVolume == other.m_minMarketOrderVolume &&
           m_maxMarketOrderVolume == other.m_maxMarketOrderVolume &&
           m_minLimitOrderVolume == other.m_minLimitOrderVolume &&
           m_maxLimitOrderVolume == other.m_maxLimitOrderVolume &&
           m_createDate == other.m_createDate &&
           m_openDate == other.m_openDate &&
           m_expireDate == other.m_expireDate &&
           m_startDeliveryDate == other.m_startDeliveryDate &&
           m_endDeliveryDate == other.m_endDeliveryDate &&
           m_lifePhase == other.m_lifePhase &&
           m_trading == other.m_trading &&
           m_positionType == other.m_positionType &&
           m_positionDateType == other.m_positionDateType &&
           m_longMarginRatio == other.m_longMarginRatio &&
           m_shortMarginRatio == other.m_shortMarginRatio &&
           m_maxMarginSide == other.m_maxMarginSide &&
           m_exchangeCode == other.m_exchangeCode &&
           m_nativeProductCode == other.m_nativeProductCode &&
           m_exchangeInstrumentCode == other.m_exchangeInstrumentCode &&
           m_productType == other.m_productType &&
           m_strikePrice == other.m_strikePrice &&
           m_optionType == other.m_optionType &&
           m_underlyingInstrumentCode == other.m_underlyingInstrumentCode &&
           m_underlyingMultiple == other.m_underlyingMultiple &&
           m_combinationType == other.m_combinationType;
}

bool AsterInstrument::hasValidDelivery() const noexcept
{
    return m_deliveryYear >= 1 && m_deliveryYear <= 9999 && m_deliveryMonth >= 1 && m_deliveryMonth <= 12;
}

bool AsterInstrument::isValidCode(const std::string& code) noexcept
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
