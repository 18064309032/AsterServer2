#include <limits>

#include "astermulticastinstrument.h"

AsterMulticastInstrument::AsterMulticastInstrument(int topicId, int instrumentNo, const std::string& nativeCode)
    : m_topicId(topicId),
      m_instrumentNo(instrumentNo),
      m_nativeCode(nativeCode),
      m_codePrice(std::numeric_limits<double>::quiet_NaN()),
      m_volumeMultiple(-1),
      m_priceTick(std::numeric_limits<double>::quiet_NaN())
{
}

int AsterMulticastInstrument::topicId() const noexcept
{
    return m_topicId;
}

int AsterMulticastInstrument::instrumentNo() const noexcept
{
    return m_instrumentNo;
}

const std::string& AsterMulticastInstrument::nativeCode() const noexcept
{
    return m_nativeCode;
}

double AsterMulticastInstrument::codePrice() const noexcept
{
    return m_codePrice;
}

void AsterMulticastInstrument::setCodePrice(double codePrice) noexcept
{
    m_codePrice = codePrice;
}

int AsterMulticastInstrument::volumeMultiple() const noexcept
{
    return m_volumeMultiple;
}

void AsterMulticastInstrument::setVolumeMultiple(int volumeMultiple) noexcept
{
    m_volumeMultiple = volumeMultiple;
}

double AsterMulticastInstrument::priceTick() const noexcept
{
    return m_priceTick;
}

void AsterMulticastInstrument::setPriceTick(double priceTick) noexcept
{
    m_priceTick = priceTick;
}
