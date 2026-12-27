#include "asterorderevent.h"

AsterOrderEvent::AsterOrderEvent(const AsterOrder& order)
    : m_kind(Kind::Realtime)
    , m_order(order)
    , m_hasRecord(true)
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterOrderEvent::AsterOrderEvent(const AsterOrder* record, const AsterError& error, int requestId, bool isLast)
    : m_kind(Kind::Query)
    , m_order(record ? *record : AsterOrder())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterOrderEvent::Kind AsterOrderEvent::kind() const noexcept
{
    return m_kind;
}

const AsterOrder& AsterOrderEvent::order() const noexcept
{
    return m_order;
}

bool AsterOrderEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterOrderEvent::error() const noexcept
{
    return m_error;
}

int AsterOrderEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterOrderEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterOrderEvent::name() const noexcept
{
    return "AsterOrderEvent";
}

std::string_view AsterOrderEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterOrderEvent::description() const noexcept
{
    return m_kind == Kind::Query ? "委托查询响应" : "委托已更新";
}

AsterEvent::Category AsterOrderEvent::category() const noexcept
{
    return Category::Trade;
}
