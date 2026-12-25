#include "asterinstrumentstatusevent.h"

AsterInstrumentStatusEvent::AsterInstrumentStatusEvent(const std::string& instrumentCode,
                                                       Status previousStatus,
                                                       Status currentStatus,
                                                       const AsterDateTime& effectiveTime)
    : m_instrumentCode(instrumentCode)
    , m_previousStatus(previousStatus)
    , m_currentStatus(currentStatus)
    , m_effectiveTime(effectiveTime)
{
}

const std::string& AsterInstrumentStatusEvent::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

AsterInstrumentStatusEvent::Status AsterInstrumentStatusEvent::previousStatus() const noexcept
{
    return m_previousStatus;
}

AsterInstrumentStatusEvent::Status AsterInstrumentStatusEvent::currentStatus() const noexcept
{
    return m_currentStatus;
}

const AsterDateTime& AsterInstrumentStatusEvent::effectiveTime() const noexcept
{
    return m_effectiveTime;
}

std::string_view AsterInstrumentStatusEvent::name() const noexcept
{
    return "AsterInstrumentStatusEvent";
}

std::string_view AsterInstrumentStatusEvent::source() const noexcept
{
    return "AsterTradeEngine";
}

std::string_view AsterInstrumentStatusEvent::description() const noexcept
{
    return "合约交易状态已改变";
}

AsterEvent::Category AsterInstrumentStatusEvent::category() const noexcept
{
    return AsterEvent::Category::Market;
}
