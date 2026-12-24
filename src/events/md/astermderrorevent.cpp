#include <utility>

#include "astermderrorevent.h"

AsterMdErrorEvent::AsterMdErrorEvent(AsterError error, int requestId, bool isLast)
    : AsterEvent(Aster::EventType::MdError)
    , m_error(std::move(error))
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
