#include "asterappstartevent.h"

AsterAppStartEvent::AsterAppStartEvent()
    : AsterEvent(Aster::EventType::AppStart)
    , m_config()
{
}

AsterAppStartEvent::AsterAppStartEvent(const AsterServerConfig& config)
    : AsterEvent(Aster::EventType::AppStart)
    , m_config(config)
{
}

const AsterServerConfig& AsterAppStartEvent::config() const
{
    return m_config.value();
}

AsterAppStartEvent* AsterAppStartEvent::clone() const
{
    return new AsterAppStartEvent(*this);
}
