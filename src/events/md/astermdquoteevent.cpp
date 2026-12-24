#include <utility>

#include "astermdquoteevent.h"

AsterMdQuoteEvent::AsterMdQuoteEvent(std::string nativeInstrumentCode)
    : AsterEvent(Aster::EventType::MdForQuote)
    , m_nativeInstrumentCode(std::move(nativeInstrumentCode))
{
}

const std::string& AsterMdQuoteEvent::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}
