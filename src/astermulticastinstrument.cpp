#include "astermulticastinstrument.h"

AsterMulticastInstrument::AsterMulticastInstrument()
    : m_instrumentCode()
    , m_topicId(0)
    , m_instrumentNo(0)
    , m_codePrice(0.0)
    , m_volumeMultiple(0)
    , m_priceTick(0.0)
{
}

const std::string& AsterMulticastInstrument::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterMulticastInstrument::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

int AsterMulticastInstrument::topicId() const noexcept
{
    return m_topicId;
}

void AsterMulticastInstrument::setTopicId(int topicId) noexcept
{
    m_topicId = topicId;
}

int AsterMulticastInstrument::instrumentNo() const noexcept
{
    return m_instrumentNo;
}

void AsterMulticastInstrument::setInstrumentNo(int instrumentNo) noexcept
{
    m_instrumentNo = instrumentNo;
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
