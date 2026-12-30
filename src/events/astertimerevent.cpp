#include "astertimerevent.h"

AsterTimerEvent::AsterTimerEvent(std::uint64_t timerId)
    : AsterEvent(Aster::EventType::Timer),
      m_timerId(timerId)
{
}

std::uint64_t AsterTimerEvent::timerId() const noexcept
{
    return m_timerId;
}

AsterTimerEvent* AsterTimerEvent::clone() const
{
    return new AsterTimerEvent(*this);
}
