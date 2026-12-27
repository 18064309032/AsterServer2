#include "asterewarrantoffsetevent.h"

AsterEWarrantOffsetEvent::AsterEWarrantOffsetEvent(
        const AsterTd::EWarrantOffset* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_warrantOffset(record ? *record : AsterTd::EWarrantOffset())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::EWarrantOffset& AsterEWarrantOffsetEvent::warrantOffset() const noexcept
{
    return m_warrantOffset;
}

bool AsterEWarrantOffsetEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterEWarrantOffsetEvent::error() const noexcept
{
    return m_error;
}

int AsterEWarrantOffsetEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterEWarrantOffsetEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterEWarrantOffsetEvent::name() const noexcept
{
    return "AsterEWarrantOffsetEvent";
}

std::string_view AsterEWarrantOffsetEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterEWarrantOffsetEvent::description() const noexcept
{
    return "仓单折抵";
}

AsterEvent::Category AsterEWarrantOffsetEvent::category() const noexcept
{
    return Category::Account;
}
