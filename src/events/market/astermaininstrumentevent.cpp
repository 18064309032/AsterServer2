#include "astermaininstrumentevent.h"

AsterMainInstrumentEvent::AsterMainInstrumentEvent(const std::string& productCode,
                                                   const std::string& previousInstrumentCode,
                                                   const std::string& currentInstrumentCode,
                                                   const AsterDateTime& effectiveTime)
    : m_productCode(productCode)
    , m_previousInstrumentCode(previousInstrumentCode)
    , m_currentInstrumentCode(currentInstrumentCode)
    , m_effectiveTime(effectiveTime)
{
}

const std::string& AsterMainInstrumentEvent::productCode() const noexcept
{
    return m_productCode;
}

const std::string& AsterMainInstrumentEvent::previousInstrumentCode() const noexcept
{
    return m_previousInstrumentCode;
}

const std::string& AsterMainInstrumentEvent::currentInstrumentCode() const noexcept
{
    return m_currentInstrumentCode;
}

const AsterDateTime& AsterMainInstrumentEvent::effectiveTime() const noexcept
{
    return m_effectiveTime;
}

std::string_view AsterMainInstrumentEvent::name() const noexcept
{
    return "AsterMainInstrumentEvent";
}

std::string_view AsterMainInstrumentEvent::source() const noexcept
{
    return "AsterMarketEngine";
}

std::string_view AsterMainInstrumentEvent::description() const noexcept
{
    return "主力合约已切换";
}

AsterEvent::Category AsterMainInstrumentEvent::category() const noexcept
{
    return AsterEvent::Category::Market;
}
