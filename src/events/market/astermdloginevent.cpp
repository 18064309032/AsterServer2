#include "astermdloginevent.h"

AsterMdLoginEvent::AsterMdLoginEvent(const std::shared_ptr<const AsterLoginResponse>& response, const AsterError& error, int requestId, bool isLast)
    : AsterEvent(Aster::EventType::MdLogin)
    , m_response(response)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const std::shared_ptr<const AsterLoginResponse>& AsterMdLoginEvent::response() const noexcept
{
    return m_response;
}

const AsterError& AsterMdLoginEvent::error() const noexcept
{
    return m_error;
}

int AsterMdLoginEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterMdLoginEvent::isLast() const noexcept
{
    return m_isLast;
}

AsterMdLoginEvent* AsterMdLoginEvent::clone() const
{
    return new AsterMdLoginEvent(*this);
}
