#include "asterexchangeevent.h"

AsterExchangeEvent::AsterExchangeEvent(const AsterExchange& exchange)
    : m_kind(Kind::Update)
    , m_exchange(exchange)
    , m_queryRecord()
    , m_hasRecord(true)
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterExchangeEvent::AsterExchangeEvent(
        const AsterTd::Exchange* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Query)
    , m_exchange()
    , m_queryRecord(record ? *record : AsterTd::Exchange())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterExchangeEvent::Kind AsterExchangeEvent::kind() const noexcept
{
    return m_kind;
}

const AsterExchange& AsterExchangeEvent::exchange() const noexcept
{
    return m_exchange;
}

const AsterTd::Exchange& AsterExchangeEvent::queryRecord() const noexcept
{
    return m_queryRecord;
}

bool AsterExchangeEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterExchangeEvent::error() const noexcept
{
    return m_error;
}

int AsterExchangeEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterExchangeEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterExchangeEvent::name() const noexcept
{
    return "AsterExchangeEvent";
}

std::string_view AsterExchangeEvent::source() const noexcept
{
    return m_kind == Kind::Query ? "AsterTdApi" : "AsterDataEngine";
}

std::string_view AsterExchangeEvent::description() const noexcept
{
    return m_kind == Kind::Query ? "交易所查询响应" : "交易所资料已更新";
}

AsterEvent::Category AsterExchangeEvent::category() const noexcept
{
    return Category::Data;
}
