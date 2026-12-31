#include "asterappstoppedevent.h"

AsterAppStoppedEvent::AsterAppStoppedEvent()
    : AsterEvent(Aster::EventType::AppStopped)
{
}

AsterAppStoppedEvent* AsterAppStoppedEvent::clone() const
{
    return new AsterAppStoppedEvent(*this);
}
