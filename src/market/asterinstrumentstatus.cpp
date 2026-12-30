#include "asterinstrumentstatus.h"

AsterInstrumentStatus::AsterInstrumentStatus(const std::string& exchangeCode, const std::string& instrumentCode)
    : m_exchangeCode(exchangeCode),
      m_instrumentCode(instrumentCode),
      m_status(AsterInstrumentStatus::Status::Unknown),
      m_effectiveAt(),
      m_receivedAt()
{
}

const std::string& AsterInstrumentStatus::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterInstrumentStatus::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

AsterInstrumentStatus::Status AsterInstrumentStatus::status() const noexcept
{
    return m_status;
}

const AsterDateTime& AsterInstrumentStatus::effectiveAt() const noexcept
{
    return m_effectiveAt;
}

const AsterDateTime& AsterInstrumentStatus::receivedAt() const noexcept
{
    return m_receivedAt;
}

void AsterInstrumentStatus::setStatus(AsterInstrumentStatus::Status status) noexcept
{
    m_status = status;
}

void AsterInstrumentStatus::setEffectiveAt(const AsterDateTime& effectiveAt)
{
    m_effectiveAt = effectiveAt;
}

void AsterInstrumentStatus::setReceivedAt(const AsterDateTime& receivedAt)
{
    m_receivedAt = receivedAt;
}
