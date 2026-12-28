#include "astereventsubscription.h"

const void* AsterEventSubscription::object() const noexcept
{
    return m_object;
}

void AsterEventSubscription::invoke(const void* event) const
{
    m_callback(event);
}
