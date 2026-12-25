#include "astertickevent.h"

AsterTickEvent::AsterTickEvent(const AsterTick& tick)
    : m_tick(tick)
{
}

const AsterTick& AsterTickEvent::tick() const noexcept
{
    return m_tick;
}

std::string_view AsterTickEvent::name() const noexcept
{
    return "AsterTickEvent";
}

std::string_view AsterTickEvent::source() const noexcept
{
    return "AsterMarketEngine";
}

std::string_view AsterTickEvent::description() const noexcept
{
    return "Tick行情已改变";
}

AsterEvent::Category AsterTickEvent::category() const noexcept
{
    return AsterEvent::Category::Market;
}
