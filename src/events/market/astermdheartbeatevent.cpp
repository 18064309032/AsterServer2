#include "astermdheartbeatevent.h"

AsterMdHeartbeatEvent::AsterMdHeartbeatEvent(int seconds)
    : AsterEvent(Aster::EventType::MdHeartbeat)
    , m_seconds(seconds)
{
}

int AsterMdHeartbeatEvent::seconds() const noexcept
{
    return m_seconds;
}

AsterMdHeartbeatEvent* AsterMdHeartbeatEvent::clone() const
{
    return new AsterMdHeartbeatEvent(*this);
}
