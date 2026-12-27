#include "asterpositionevent.h"

AsterPositionEvent::AsterPositionEvent(const AsterPosition& position)
    : m_kind(Kind::Update)
    , m_purpose(Purpose::Trading)
    , m_position(position)
    , m_hasRecord(true)
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterPositionEvent::AsterPositionEvent(
        Purpose purpose,
        const AsterPosition* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Query)
    , m_purpose(purpose)
    , m_position(record ? *record : AsterPosition())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterPositionEvent::Kind AsterPositionEvent::kind() const noexcept
{
    return m_kind;
}

AsterPositionEvent::Purpose AsterPositionEvent::purpose() const noexcept
{
    return m_purpose;
}

const AsterPosition& AsterPositionEvent::position() const noexcept
{
    return m_position;
}

bool AsterPositionEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterPositionEvent::error() const noexcept
{
    return m_error;
}

int AsterPositionEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterPositionEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterPositionEvent::name() const noexcept
{
    return "AsterPositionEvent";
}

std::string_view AsterPositionEvent::source() const noexcept
{
    return m_kind == Kind::Query ? "AsterTdApi" : "AsterTradeEngine";
}

std::string_view AsterPositionEvent::description() const noexcept
{
    return m_kind == Kind::Query ? "持仓查询响应" : "持仓已更新";
}

AsterEvent::Category AsterPositionEvent::category() const noexcept
{
    return Category::Account;
}
