#include "asterstopevent.h"

AsterStopEvent::AsterStopEvent(AsterStopEvent::Reason reason)
    : m_reason(reason)
{
}

AsterStopEvent::Reason AsterStopEvent::reason() const
{
    return m_reason;
}
