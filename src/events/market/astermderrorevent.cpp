#include "astermderrorevent.h"

AsterMdErrorEvent::AsterMdErrorEvent(const AsterError& error, int requestId, bool isLast)
    : AsterEvent(Aster::EventType::MdError)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterError& AsterMdErrorEvent::error() const noexcept
{
    return m_error;
}

int AsterMdErrorEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterMdErrorEvent::isLast() const noexcept
{
    return m_isLast;
}

AsterMdErrorEvent* AsterMdErrorEvent::clone() const
{
    return new AsterMdErrorEvent(*this);
}
