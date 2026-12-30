#include "asterenginestatechangeevent.h"

AsterEngineStateChangeEvent::AsterEngineStateChangeEvent(Aster::EngineType engineType, Aster::EngineState state)
    : AsterEvent(Aster::EventType::EngineStateChange),
      m_engineType(engineType),
      m_state(state),
      m_error()
{
}

AsterEngineStateChangeEvent::AsterEngineStateChangeEvent(Aster::EngineType engineType, Aster::EngineState state, const AsterError& error)
    : AsterEvent(Aster::EventType::EngineStateChange),
      m_engineType(engineType),
      m_state(state),
      m_error(error)
{
}

Aster::EngineType AsterEngineStateChangeEvent::engineType() const noexcept
{
    return m_engineType;
}

Aster::EngineState AsterEngineStateChangeEvent::state() const noexcept
{
    return m_state;
}

const AsterError& AsterEngineStateChangeEvent::error() const noexcept
{
    return m_error;
}

AsterEngineStateChangeEvent* AsterEngineStateChangeEvent::clone() const
{
    return new AsterEngineStateChangeEvent(*this);
}
