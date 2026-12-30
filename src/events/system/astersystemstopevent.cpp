#include "astersystemstopevent.h"

AsterSystemStopEvent::AsterSystemStopEvent(AsterSystemStopEvent::Reason reason)
    : AsterEvent(Aster::EventType::SystemStop),
      m_reason(reason)
{
}

AsterSystemStopEvent::Reason AsterSystemStopEvent::reason() const noexcept
{
    return m_reason;
}

AsterSystemStopEvent* AsterSystemStopEvent::clone() const
{
    return new AsterSystemStopEvent(*this);
}
