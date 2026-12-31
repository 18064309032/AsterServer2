#include "astermdsubscriptionevent.h"

AsterMdSubscriptionEvent::AsterMdSubscriptionEvent(AsterSubscriptionType subscriptionType, AsterSubscriptionAction action, const std::string& nativeCode, bool hasRecord, const AsterError& error, int requestId, bool isLast)
    : AsterEvent(Aster::EventType::MdSubscription)
    , m_subscriptionType(subscriptionType)
    , m_action(action)
    , m_nativeCode(nativeCode)
    , m_hasRecord(hasRecord)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterSubscriptionType AsterMdSubscriptionEvent::subscriptionType() const noexcept
{
    return m_subscriptionType;
}

AsterSubscriptionAction AsterMdSubscriptionEvent::action() const noexcept
{
    return m_action;
}

const std::string& AsterMdSubscriptionEvent::nativeCode() const noexcept
{
    return m_nativeCode;
}

bool AsterMdSubscriptionEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterMdSubscriptionEvent::error() const noexcept
{
    return m_error;
}

int AsterMdSubscriptionEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterMdSubscriptionEvent::isLast() const noexcept
{
    return m_isLast;
}

AsterMdSubscriptionEvent* AsterMdSubscriptionEvent::clone() const
{
    return new AsterMdSubscriptionEvent(*this);
}
