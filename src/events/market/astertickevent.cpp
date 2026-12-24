#include <utility>

#include "astertickevent.h"

AsterTickEvent::AsterTickEvent(AsterTick tick)
    : AsterEvent(Aster::EventType::Tick)
    , m_tick(std::move(tick))
{
}

const AsterTick& AsterTickEvent::tick() const noexcept
{
    return m_tick;
}
