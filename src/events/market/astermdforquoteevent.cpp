#include "astermdforquoteevent.h"

AsterMdForQuoteEvent::AsterMdForQuoteEvent(const AsterForQuote& notice)
    : AsterEvent(Aster::EventType::MdForQuote)
    , m_notice(notice)
{
}

const AsterForQuote& AsterMdForQuoteEvent::notice() const noexcept
{
    return m_notice;
}

AsterMdForQuoteEvent* AsterMdForQuoteEvent::clone() const
{
    return new AsterMdForQuoteEvent(*this);
}
