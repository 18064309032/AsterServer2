#include <limits>

#include "asterinstrument.h"

AsterInstrument::AsterInstrument(const std::string& exchangeCode, const std::string& productCode, const std::string& code)
    : m_exchangeCode(exchangeCode),
      m_productCode(productCode),
      m_code(code),
      m_nativeCode(),
      m_name(),
      m_type(),
      m_deliveryYear(-1),
      m_deliveryMonth(-1),
      m_multiplier(-1),
      m_priceTick(std::numeric_limits<double>::quiet_NaN()),
      m_minMarketVolume(-1),
      m_maxMarketVolume(-1),
      m_minLimitVolume(-1),
      m_maxLimitVolume(-1),
      m_createdOn(),
      m_listedOn(),
      m_expiresOn(),
      m_deliveryStart(),
      m_deliveryEnd(),
      m_phase(),
      m_trading(false),
      m_positionType(),
      m_positionDateType(),
      m_longMarginRatio(std::numeric_limits<double>::quiet_NaN()),
      m_shortMarginRatio(std::numeric_limits<double>::quiet_NaN()),
      m_maxMarginSide(),
      m_underlyingCode(),
      m_strikePrice(std::numeric_limits<double>::quiet_NaN()),
      m_optionType(),
      m_underlyingMultiplier(std::numeric_limits<double>::quiet_NaN()),
      m_combinationType()
{
}

const std::string& AsterInstrument::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterInstrument::productCode() const noexcept
{
    return m_productCode;
}

const std::string& AsterInstrument::code() const noexcept
{
    return m_code;
}

const std::string& AsterInstrument::nativeCode() const noexcept
{
    return m_nativeCode;
}

const std::string& AsterInstrument::name() const noexcept
{
    return m_name;
}

const std::string& AsterInstrument::type() const noexcept
{
    return m_type;
}

int AsterInstrument::deliveryYear() const noexcept
{
    return m_deliveryYear;
}

int AsterInstrument::deliveryMonth() const noexcept
{
    return m_deliveryMonth;
}

int AsterInstrument::multiplier() const noexcept
{
    return m_multiplier;
}

double AsterInstrument::priceTick() const noexcept
{
    return m_priceTick;
}

int AsterInstrument::minMarketVolume() const noexcept
{
    return m_minMarketVolume;
}

int AsterInstrument::maxMarketVolume() const noexcept
{
    return m_maxMarketVolume;
}

int AsterInstrument::minLimitVolume() const noexcept
{
    return m_minLimitVolume;
}

int AsterInstrument::maxLimitVolume() const noexcept
{
    return m_maxLimitVolume;
}

const AsterDate& AsterInstrument::createdOn() const noexcept
{
    return m_createdOn;
}

const AsterDate& AsterInstrument::listedOn() const noexcept
{
    return m_listedOn;
}

const AsterDate& AsterInstrument::expiresOn() const noexcept
{
    return m_expiresOn;
}

const AsterDate& AsterInstrument::deliveryStart() const noexcept
{
    return m_deliveryStart;
}

const AsterDate& AsterInstrument::deliveryEnd() const noexcept
{
    return m_deliveryEnd;
}

const std::string& AsterInstrument::phase() const noexcept
{
    return m_phase;
}

bool AsterInstrument::isTrading() const noexcept
{
    return m_trading;
}

const std::string& AsterInstrument::positionType() const noexcept
{
    return m_positionType;
}

const std::string& AsterInstrument::positionDateType() const noexcept
{
    return m_positionDateType;
}

double AsterInstrument::longMarginRatio() const noexcept
{
    return m_longMarginRatio;
}

double AsterInstrument::shortMarginRatio() const noexcept
{
    return m_shortMarginRatio;
}

const std::string& AsterInstrument::maxMarginSide() const noexcept
{
    return m_maxMarginSide;
}

const std::string& AsterInstrument::underlyingCode() const noexcept
{
    return m_underlyingCode;
}

double AsterInstrument::strikePrice() const noexcept
{
    return m_strikePrice;
}

const std::string& AsterInstrument::optionType() const noexcept
{
    return m_optionType;
}

double AsterInstrument::underlyingMultiplier() const noexcept
{
    return m_underlyingMultiplier;
}

const std::string& AsterInstrument::combinationType() const noexcept
{
    return m_combinationType;
}

void AsterInstrument::setNativeCode(const std::string& nativeCode)
{
    m_nativeCode = nativeCode;
}

void AsterInstrument::setName(const std::string& name)
{
    m_name = name;
}

void AsterInstrument::setType(const std::string& type)
{
    m_type = type;
}

void AsterInstrument::setDeliveryYear(int year) noexcept
{
    m_deliveryYear = year;
}

void AsterInstrument::setDeliveryMonth(int month) noexcept
{
    m_deliveryMonth = month;
}

void AsterInstrument::setMultiplier(int multiplier) noexcept
{
    m_multiplier = multiplier;
}

void AsterInstrument::setPriceTick(double priceTick) noexcept
{
    m_priceTick = priceTick;
}

void AsterInstrument::setMinMarketVolume(int volume) noexcept
{
    m_minMarketVolume = volume;
}

void AsterInstrument::setMaxMarketVolume(int volume) noexcept
{
    m_maxMarketVolume = volume;
}

void AsterInstrument::setMinLimitVolume(int volume) noexcept
{
    m_minLimitVolume = volume;
}

void AsterInstrument::setMaxLimitVolume(int volume) noexcept
{
    m_maxLimitVolume = volume;
}

void AsterInstrument::setCreatedOn(const AsterDate& date)
{
    m_createdOn = date;
}

void AsterInstrument::setListedOn(const AsterDate& date)
{
    m_listedOn = date;
}

void AsterInstrument::setExpiresOn(const AsterDate& date)
{
    m_expiresOn = date;
}

void AsterInstrument::setDeliveryStart(const AsterDate& date)
{
    m_deliveryStart = date;
}

void AsterInstrument::setDeliveryEnd(const AsterDate& date)
{
    m_deliveryEnd = date;
}

void AsterInstrument::setPhase(const std::string& phase)
{
    m_phase = phase;
}

void AsterInstrument::setTrading(bool trading) noexcept
{
    m_trading = trading;
}

void AsterInstrument::setPositionType(const std::string& positionType)
{
    m_positionType = positionType;
}

void AsterInstrument::setPositionDateType(const std::string& positionDateType)
{
    m_positionDateType = positionDateType;
}

void AsterInstrument::setLongMarginRatio(double ratio) noexcept
{
    m_longMarginRatio = ratio;
}

void AsterInstrument::setShortMarginRatio(double ratio) noexcept
{
    m_shortMarginRatio = ratio;
}

void AsterInstrument::setMaxMarginSide(const std::string& maxMarginSide)
{
    m_maxMarginSide = maxMarginSide;
}

void AsterInstrument::setUnderlyingCode(const std::string& underlyingCode)
{
    m_underlyingCode = underlyingCode;
}

void AsterInstrument::setStrikePrice(double price) noexcept
{
    m_strikePrice = price;
}

void AsterInstrument::setOptionType(const std::string& optionType)
{
    m_optionType = optionType;
}

void AsterInstrument::setUnderlyingMultiplier(double multiplier) noexcept
{
    m_underlyingMultiplier = multiplier;
}

void AsterInstrument::setCombinationType(const std::string& combinationType)
{
    m_combinationType = combinationType;
}
