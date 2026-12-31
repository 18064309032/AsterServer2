#include "asteraccountchangedevent.h"

AsterAccountChangedEvent::AsterAccountChangedEvent(const AsterAccount& account)
    : AsterEvent(Aster::EventType::AccountChanged)
    , m_account(account)
{
}

const AsterAccount& AsterAccountChangedEvent::account() const noexcept
{
    return m_account;
}

AsterAccountChangedEvent* AsterAccountChangedEvent::clone() const
{
    return new AsterAccountChangedEvent(*this);
}
