#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterspbmmargindetail.h"

AsterSpbmMarginDetail::AsterSpbmMarginDetail()
    : m_exchangeCode()
    , m_brokerId()
    , m_investorId()
    , m_productFamilyCode()
    , m_intraInstrumentMargin(std::numeric_limits<double>::quiet_NaN())
    , m_buyCollectingMargin(std::numeric_limits<double>::quiet_NaN())
    , m_sellCollectingMargin(std::numeric_limits<double>::quiet_NaN())
    , m_intraProductMargin(std::numeric_limits<double>::quiet_NaN())
    , m_netMargin(std::numeric_limits<double>::quiet_NaN())
    , m_interProductMargin(std::numeric_limits<double>::quiet_NaN())
    , m_singleMargin(std::numeric_limits<double>::quiet_NaN())
    , m_addOnMargin(std::numeric_limits<double>::quiet_NaN())
    , m_deliveryMargin(std::numeric_limits<double>::quiet_NaN())
    , m_callOptionMinRisk(std::numeric_limits<double>::quiet_NaN())
    , m_putOptionMinRisk(std::numeric_limits<double>::quiet_NaN())
    , m_optionMinRisk(std::numeric_limits<double>::quiet_NaN())
    , m_optionValueOffset(std::numeric_limits<double>::quiet_NaN())
    , m_optionRoyalty(std::numeric_limits<double>::quiet_NaN())
    , m_realOptionValueOffset(std::numeric_limits<double>::quiet_NaN())
    , m_margin(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterSpbmMarginDetail::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterSpbmMarginDetail::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterSpbmMarginDetail::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterSpbmMarginDetail::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterSpbmMarginDetail::investorId() const noexcept
{
    return m_investorId;
}

void AsterSpbmMarginDetail::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterSpbmMarginDetail::productFamilyCode() const noexcept
{
    return m_productFamilyCode;
}

void AsterSpbmMarginDetail::setProductFamilyCode(const std::string& productFamilyCode)
{
    m_productFamilyCode = productFamilyCode;
}

double AsterSpbmMarginDetail::intraInstrumentMargin() const noexcept
{
    return m_intraInstrumentMargin;
}

void AsterSpbmMarginDetail::setIntraInstrumentMargin(double intraInstrumentMargin) noexcept
{
    m_intraInstrumentMargin = intraInstrumentMargin;
}

double AsterSpbmMarginDetail::buyCollectingMargin() const noexcept
{
    return m_buyCollectingMargin;
}

void AsterSpbmMarginDetail::setBuyCollectingMargin(double buyCollectingMargin) noexcept
{
    m_buyCollectingMargin = buyCollectingMargin;
}

double AsterSpbmMarginDetail::sellCollectingMargin() const noexcept
{
    return m_sellCollectingMargin;
}

void AsterSpbmMarginDetail::setSellCollectingMargin(double sellCollectingMargin) noexcept
{
    m_sellCollectingMargin = sellCollectingMargin;
}

double AsterSpbmMarginDetail::intraProductMargin() const noexcept
{
    return m_intraProductMargin;
}

void AsterSpbmMarginDetail::setIntraProductMargin(double intraProductMargin) noexcept
{
    m_intraProductMargin = intraProductMargin;
}

double AsterSpbmMarginDetail::netMargin() const noexcept
{
    return m_netMargin;
}

void AsterSpbmMarginDetail::setNetMargin(double netMargin) noexcept
{
    m_netMargin = netMargin;
}

double AsterSpbmMarginDetail::interProductMargin() const noexcept
{
    return m_interProductMargin;
}

void AsterSpbmMarginDetail::setInterProductMargin(double interProductMargin) noexcept
{
    m_interProductMargin = interProductMargin;
}

double AsterSpbmMarginDetail::singleMargin() const noexcept
{
    return m_singleMargin;
}

void AsterSpbmMarginDetail::setSingleMargin(double singleMargin) noexcept
{
    m_singleMargin = singleMargin;
}

double AsterSpbmMarginDetail::addOnMargin() const noexcept
{
    return m_addOnMargin;
}

void AsterSpbmMarginDetail::setAddOnMargin(double addOnMargin) noexcept
{
    m_addOnMargin = addOnMargin;
}

double AsterSpbmMarginDetail::deliveryMargin() const noexcept
{
    return m_deliveryMargin;
}

void AsterSpbmMarginDetail::setDeliveryMargin(double deliveryMargin) noexcept
{
    m_deliveryMargin = deliveryMargin;
}

double AsterSpbmMarginDetail::callOptionMinRisk() const noexcept
{
    return m_callOptionMinRisk;
}

void AsterSpbmMarginDetail::setCallOptionMinRisk(double callOptionMinRisk) noexcept
{
    m_callOptionMinRisk = callOptionMinRisk;
}

double AsterSpbmMarginDetail::putOptionMinRisk() const noexcept
{
    return m_putOptionMinRisk;
}

void AsterSpbmMarginDetail::setPutOptionMinRisk(double putOptionMinRisk) noexcept
{
    m_putOptionMinRisk = putOptionMinRisk;
}

double AsterSpbmMarginDetail::optionMinRisk() const noexcept
{
    return m_optionMinRisk;
}

void AsterSpbmMarginDetail::setOptionMinRisk(double optionMinRisk) noexcept
{
    m_optionMinRisk = optionMinRisk;
}

double AsterSpbmMarginDetail::optionValueOffset() const noexcept
{
    return m_optionValueOffset;
}

void AsterSpbmMarginDetail::setOptionValueOffset(double optionValueOffset) noexcept
{
    m_optionValueOffset = optionValueOffset;
}

double AsterSpbmMarginDetail::optionRoyalty() const noexcept
{
    return m_optionRoyalty;
}

void AsterSpbmMarginDetail::setOptionRoyalty(double optionRoyalty) noexcept
{
    m_optionRoyalty = optionRoyalty;
}

double AsterSpbmMarginDetail::realOptionValueOffset() const noexcept
{
    return m_realOptionValueOffset;
}

void AsterSpbmMarginDetail::setRealOptionValueOffset(double realOptionValueOffset) noexcept
{
    m_realOptionValueOffset = realOptionValueOffset;
}

double AsterSpbmMarginDetail::margin() const noexcept
{
    return m_margin;
}

void AsterSpbmMarginDetail::setMargin(double margin) noexcept
{
    m_margin = margin;
}

double AsterSpbmMarginDetail::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterSpbmMarginDetail::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

bool AsterSpbmMarginDetail::isValid() const noexcept
{
    return Aster::isValidCtpCode(m_exchangeCode, 8) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_productFamilyCode, 80) &&
           isNonNegativeOrMissing(m_intraInstrumentMargin) &&
           isNonNegativeOrMissing(m_buyCollectingMargin) &&
           isNonNegativeOrMissing(m_sellCollectingMargin) &&
           isNonNegativeOrMissing(m_intraProductMargin) &&
           isNonNegativeOrMissing(m_netMargin) &&
           isNonNegativeOrMissing(m_interProductMargin) &&
           isNonNegativeOrMissing(m_singleMargin) &&
           isNonNegativeOrMissing(m_addOnMargin) &&
           isNonNegativeOrMissing(m_deliveryMargin) &&
           isNonNegativeOrMissing(m_callOptionMinRisk) &&
           isNonNegativeOrMissing(m_putOptionMinRisk) &&
           isNonNegativeOrMissing(m_optionMinRisk) &&
           isNonNegativeOrMissing(m_optionValueOffset) &&
           isNonNegativeOrMissing(m_optionRoyalty) &&
           isNonNegativeOrMissing(m_realOptionValueOffset) &&
           std::isfinite(m_margin) && m_margin >= 0.0 &&
           isNonNegativeOrMissing(m_exchangeMargin);
}

bool AsterSpbmMarginDetail::isEmpty() const noexcept
{
    return m_exchangeCode.empty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_productFamilyCode.empty() &&
           std::isnan(m_intraInstrumentMargin) &&
           std::isnan(m_buyCollectingMargin) &&
           std::isnan(m_sellCollectingMargin) &&
           std::isnan(m_intraProductMargin) &&
           std::isnan(m_netMargin) &&
           std::isnan(m_interProductMargin) &&
           std::isnan(m_singleMargin) &&
           std::isnan(m_addOnMargin) &&
           std::isnan(m_deliveryMargin) &&
           std::isnan(m_callOptionMinRisk) &&
           std::isnan(m_putOptionMinRisk) &&
           std::isnan(m_optionMinRisk) &&
           std::isnan(m_optionValueOffset) &&
           std::isnan(m_optionRoyalty) &&
           std::isnan(m_realOptionValueOffset) &&
           std::isnan(m_margin) &&
           std::isnan(m_exchangeMargin);
}

void AsterSpbmMarginDetail::clear()
{
    *this = AsterSpbmMarginDetail();
}

bool AsterSpbmMarginDetail::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
