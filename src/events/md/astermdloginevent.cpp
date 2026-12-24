#include <utility>

#include "astermdloginevent.h"

AsterMdLoginEvent::AsterMdLoginEvent(AsterError error)
    : AsterEvent(Aster::EventType::MdLogin)
    , m_error(std::move(error))
{
}

const AsterError& AsterMdLoginEvent::error() const noexcept
{
    return m_error;
}

bool AsterMdLoginEvent::isSuccessful() const noexcept
{
    return !m_error.hasError();
}

bool AsterMdLoginEvent::hasError() const noexcept
{
    return m_error.hasError();
}
