#include "astermdtickevent.h"

AsterMdTickEvent::AsterMdTickEvent(const AsterTick& tick, const AsterTime& updateTime)
    : AsterEvent(Aster::EventType::MdTick)
    , m_tick(tick)
    , m_updateTime(updateTime)
{
}

const AsterTick& AsterMdTickEvent::tick() const noexcept
{
    return m_tick;
}

const AsterTime& AsterMdTickEvent::updateTime() const noexcept
{
    return m_updateTime;
}

AsterMdTickEvent* AsterMdTickEvent::clone() const
{
    return new AsterMdTickEvent(*this);
}
