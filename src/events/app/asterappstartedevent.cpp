#include "asterappstartedevent.h"

AsterAppStartedEvent::AsterAppStartedEvent()
    : AsterEvent(Aster::EventType::AppStarted)
{
}

AsterAppStartedEvent* AsterAppStartedEvent::clone() const
{
    return new AsterAppStartedEvent(*this);
}
