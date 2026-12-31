#include "astermdconnectionevent.h"

AsterMdConnectionEvent::AsterMdConnectionEvent(State state, int reason)
    : AsterEvent(Aster::EventType::MdConnection)
    , m_state(state)
    , m_reason(reason)
{
}

AsterMdConnectionEvent::State AsterMdConnectionEvent::state() const noexcept
{
    return m_state;
}

int AsterMdConnectionEvent::reason() const noexcept
{
    return m_reason;
}

AsterMdConnectionEvent* AsterMdConnectionEvent::clone() const
{
    return new AsterMdConnectionEvent(*this);
}
