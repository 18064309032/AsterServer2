#include "astertradeevent.h"

AsterTradeEvent::AsterTradeEvent(const AsterTrade& trade)
    : m_kind(Kind::Realtime)
    , m_trade(trade)
    , m_hasRecord(true)
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterTradeEvent::AsterTradeEvent(const AsterTrade* record, const AsterError& error, int requestId, bool isLast)
    : m_kind(Kind::Query)
    , m_trade(record ? *record : AsterTrade())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterTradeEvent::Kind AsterTradeEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTrade& AsterTradeEvent::trade() const noexcept
{
    return m_trade;
}

bool AsterTradeEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterTradeEvent::error() const noexcept
{
    return m_error;
}

int AsterTradeEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterTradeEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterTradeEvent::name() const noexcept
{
    return "AsterTradeEvent";
}

std::string_view AsterTradeEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterTradeEvent::description() const noexcept
{
    return m_kind == Kind::Query ? "成交查询响应" : "收到成交回报";
}

AsterEvent::Category AsterTradeEvent::category() const noexcept
{
    return Category::Trade;
}
