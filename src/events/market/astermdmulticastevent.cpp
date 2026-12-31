#include "astermdmulticastevent.h"

AsterMdMulticastEvent::AsterMdMulticastEvent(const std::shared_ptr<const AsterMulticastInstrument>& record, const AsterError& error, int requestId, bool isLast)
    : AsterEvent(Aster::EventType::MdMulticast)
    , m_record(record)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const std::shared_ptr<const AsterMulticastInstrument>& AsterMdMulticastEvent::record() const noexcept
{
    return m_record;
}

const AsterError& AsterMdMulticastEvent::error() const noexcept
{
    return m_error;
}

int AsterMdMulticastEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterMdMulticastEvent::isLast() const noexcept
{
    return m_isLast;
}

AsterMdMulticastEvent* AsterMdMulticastEvent::clone() const
{
    return new AsterMdMulticastEvent(*this);
}
