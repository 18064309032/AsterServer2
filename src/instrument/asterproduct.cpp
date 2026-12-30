#include <limits>

#include "asterproduct.h"

AsterProduct::AsterProduct(const std::string& exchangeCode, const std::string& code)
    : m_exchangeCode(exchangeCode),
      m_code(code),
      m_exchangeSymbol(),
      m_name(),
      m_type(),
      m_category(),
      m_multiplier(-1),
      m_priceTick(std::numeric_limits<double>::quiet_NaN()),
      m_unit(),
      m_quoteUnit(),
      m_currency(),
      m_minMarketVolume(-1),
      m_maxMarketVolume(-1),
      m_minLimitVolume(-1),
      m_maxLimitVolume(-1),
      m_positionType(),
      m_positionDateType(),
      m_closeType(),
      m_description(),
      m_origin(),
      m_uses(),
      m_seasonality(),
      m_deliveryUnit(),
      m_deliveryStandard(),
      m_deliveryMethod()
{
}

const std::string& AsterProduct::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterProduct::code() const noexcept
{
    return m_code;
}

const std::string& AsterProduct::exchangeSymbol() const noexcept
{
    return m_exchangeSymbol;
}

const std::string& AsterProduct::name() const noexcept
{
    return m_name;
}

const std::string& AsterProduct::type() const noexcept
{
    return m_type;
}

const std::string& AsterProduct::category() const noexcept
{
    return m_category;
}

int AsterProduct::multiplier() const noexcept
{
    return m_multiplier;
}

double AsterProduct::priceTick() const noexcept
{
    return m_priceTick;
}

const std::string& AsterProduct::unit() const noexcept
{
    return m_unit;
}

const std::string& AsterProduct::quoteUnit() const noexcept
{
    return m_quoteUnit;
}

const std::string& AsterProduct::currency() const noexcept
{
    return m_currency;
}

int AsterProduct::minMarketVolume() const noexcept
{
    return m_minMarketVolume;
}

int AsterProduct::maxMarketVolume() const noexcept
{
    return m_maxMarketVolume;
}

int AsterProduct::minLimitVolume() const noexcept
{
    return m_minLimitVolume;
}

int AsterProduct::maxLimitVolume() const noexcept
{
    return m_maxLimitVolume;
}

const std::string& AsterProduct::positionType() const noexcept
{
    return m_positionType;
}

const std::string& AsterProduct::positionDateType() const noexcept
{
    return m_positionDateType;
}

const std::string& AsterProduct::closeType() const noexcept
{
    return m_closeType;
}

const std::string& AsterProduct::description() const noexcept
{
    return m_description;
}

const std::string& AsterProduct::origin() const noexcept
{
    return m_origin;
}

const std::string& AsterProduct::uses() const noexcept
{
    return m_uses;
}

const std::string& AsterProduct::seasonality() const noexcept
{
    return m_seasonality;
}

const std::string& AsterProduct::deliveryUnit() const noexcept
{
    return m_deliveryUnit;
}

const std::string& AsterProduct::deliveryStandard() const noexcept
{
    return m_deliveryStandard;
}

const std::string& AsterProduct::deliveryMethod() const noexcept
{
    return m_deliveryMethod;
}

void AsterProduct::setExchangeSymbol(const std::string& exchangeSymbol)
{
    m_exchangeSymbol = exchangeSymbol;
}

void AsterProduct::setName(const std::string& name)
{
    m_name = name;
}

void AsterProduct::setType(const std::string& type)
{
    m_type = type;
}

void AsterProduct::setCategory(const std::string& category)
{
    m_category = category;
}

void AsterProduct::setMultiplier(int multiplier) noexcept
{
    m_multiplier = multiplier;
}

void AsterProduct::setPriceTick(double priceTick) noexcept
{
    m_priceTick = priceTick;
}

void AsterProduct::setUnit(const std::string& unit)
{
    m_unit = unit;
}

void AsterProduct::setQuoteUnit(const std::string& quoteUnit)
{
    m_quoteUnit = quoteUnit;
}

void AsterProduct::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

void AsterProduct::setMinMarketVolume(int volume) noexcept
{
    m_minMarketVolume = volume;
}

void AsterProduct::setMaxMarketVolume(int volume) noexcept
{
    m_maxMarketVolume = volume;
}

void AsterProduct::setMinLimitVolume(int volume) noexcept
{
    m_minLimitVolume = volume;
}

void AsterProduct::setMaxLimitVolume(int volume) noexcept
{
    m_maxLimitVolume = volume;
}

void AsterProduct::setPositionType(const std::string& positionType)
{
    m_positionType = positionType;
}

void AsterProduct::setPositionDateType(const std::string& positionDateType)
{
    m_positionDateType = positionDateType;
}

void AsterProduct::setCloseType(const std::string& closeType)
{
    m_closeType = closeType;
}

void AsterProduct::setDescription(const std::string& description)
{
    m_description = description;
}

void AsterProduct::setOrigin(const std::string& origin)
{
    m_origin = origin;
}

void AsterProduct::setUses(const std::string& uses)
{
    m_uses = uses;
}

void AsterProduct::setSeasonality(const std::string& seasonality)
{
    m_seasonality = seasonality;
}

void AsterProduct::setDeliveryUnit(const std::string& deliveryUnit)
{
    m_deliveryUnit = deliveryUnit;
}

void AsterProduct::setDeliveryStandard(const std::string& deliveryStandard)
{
    m_deliveryStandard = deliveryStandard;
}

void AsterProduct::setDeliveryMethod(const std::string& deliveryMethod)
{
    m_deliveryMethod = deliveryMethod;
}
