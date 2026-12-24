#include "astermddisconnectedevent.h"

AsterMdDisconnectedEvent::AsterMdDisconnectedEvent(int reason) noexcept
    : AsterEvent(Aster::EventType::MdDisconnected)
    , m_reason(reason)
{
}

int AsterMdDisconnectedEvent::reason() const noexcept
{
    return m_reason;
}
