#include "asterappstopevent.h"

AsterAppStopEvent::AsterAppStopEvent(int code, Reason reason)
    : AsterEvent(Aster::EventType::AppStop)
    , m_code(code)
    , m_reason(reason)
{
}

int AsterAppStopEvent::code() const noexcept
{
    return m_code;
}

AsterAppStopEvent::Reason AsterAppStopEvent::reason() const noexcept
{
    return m_reason;
}

AsterAppStopEvent* AsterAppStopEvent::clone() const
{
    return new AsterAppStopEvent(*this);
}
