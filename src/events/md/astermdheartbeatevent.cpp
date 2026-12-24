#include "astermdheartbeatevent.h"

AsterMdHeartbeatEvent::AsterMdHeartbeatEvent(int seconds) noexcept
    : AsterEvent(Aster::EventType::MdHeartbeatWarning)
    , m_seconds(seconds)
{
}

int AsterMdHeartbeatEvent::seconds() const noexcept
{
    return m_seconds;
}
