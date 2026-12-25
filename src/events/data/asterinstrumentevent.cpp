#include "asterinstrumentevent.h"

AsterInstrumentEvent::AsterInstrumentEvent(const AsterInstrument& instrument)
    : m_instrument(instrument)
{
}

const AsterInstrument& AsterInstrumentEvent::instrument() const noexcept
{
    return m_instrument;
}

std::string_view AsterInstrumentEvent::name() const noexcept
{
    return "AsterInstrumentEvent";
}

std::string_view AsterInstrumentEvent::source() const noexcept
{
    return "AsterDataEngine";
}

std::string_view AsterInstrumentEvent::description() const noexcept
{
    return "合约资料已更新";
}

AsterEvent::Category AsterInstrumentEvent::category() const noexcept
{
    return AsterEvent::Category::Data;
}
