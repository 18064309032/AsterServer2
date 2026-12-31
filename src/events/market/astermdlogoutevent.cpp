#include "astermdlogoutevent.h"

AsterMdLogoutEvent::AsterMdLogoutEvent(const std::string& brokerCode, const std::string& userId, bool hasRecord, const AsterError& error, int requestId, bool isLast)
    : AsterEvent(Aster::EventType::MdLogout)
    , m_brokerCode(brokerCode)
    , m_userId(userId)
    , m_hasRecord(hasRecord)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const std::string& AsterMdLogoutEvent::brokerCode() const noexcept
{
    return m_brokerCode;
}

const std::string& AsterMdLogoutEvent::userId() const noexcept
{
    return m_userId;
}

bool AsterMdLogoutEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterMdLogoutEvent::error() const noexcept
{
    return m_error;
}

int AsterMdLogoutEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterMdLogoutEvent::isLast() const noexcept
{
    return m_isLast;
}

AsterMdLogoutEvent* AsterMdLogoutEvent::clone() const
{
    return new AsterMdLogoutEvent(*this);
}
