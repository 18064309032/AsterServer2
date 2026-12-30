#include "astersystemstartevent.h"

AsterSystemStartEvent::AsterSystemStartEvent(const AsterServerConfig& config)
    : AsterEvent(Aster::EventType::SystemStart),
      m_config(config)
{
}

const AsterServerConfig& AsterSystemStartEvent::config() const noexcept
{
    return m_config;
}

AsterSystemStartEvent* AsterSystemStartEvent::clone() const
{
    return new AsterSystemStartEvent(*this);
}
