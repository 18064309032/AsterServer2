#include "asterevent.h"

AsterEvent::AsterEvent(Aster::EventType type)
    : m_type(type),
      m_accepted(true),
      m_createdAt(AsterDateTime::currentDateTime())
{
}

AsterEvent::~AsterEvent() = default;

Aster::EventType AsterEvent::type() const noexcept
{
    return m_type;
}

bool AsterEvent::isAccepted() const noexcept
{
    return m_accepted;
}

void AsterEvent::accept() noexcept
{
    setAccepted(true);
}

void AsterEvent::ignore() noexcept
{
    setAccepted(false);
}

const AsterDateTime& AsterEvent::createdAt() const noexcept
{
    return m_createdAt;
}

void AsterEvent::setAccepted(bool accepted) noexcept
{
    m_accepted = accepted;
}

AsterEvent* AsterEvent::clone() const
{
    return new AsterEvent(*this);
}
