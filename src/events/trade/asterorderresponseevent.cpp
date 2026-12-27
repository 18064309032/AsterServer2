#include "asterorderresponseevent.h"

AsterOrderResponseEvent::AsterOrderResponseEvent(
        const AsterOrderRequest* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Insert)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterOrderRequest>(*record);
    }
}

AsterOrderResponseEvent::AsterOrderResponseEvent(
        const AsterOrderAction* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Action)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterOrderAction>(*record);
    }
}

AsterOrderResponseEvent::AsterOrderResponseEvent(
        const AsterTd::InputBatchOrderAction* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Batch)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputBatchOrderAction>(*record);
    }
}

AsterOrderResponseEvent::Kind AsterOrderResponseEvent::kind() const noexcept
{
    return m_kind;
}

const AsterOrderRequest* AsterOrderResponseEvent::insertRequest() const noexcept
{
    return std::get_if<AsterOrderRequest>(&m_record);
}

const AsterOrderAction* AsterOrderResponseEvent::orderAction() const noexcept
{
    return std::get_if<AsterOrderAction>(&m_record);
}

const AsterTd::InputBatchOrderAction* AsterOrderResponseEvent::batchAction() const noexcept
{
    return std::get_if<AsterTd::InputBatchOrderAction>(&m_record);
}

bool AsterOrderResponseEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterOrderResponseEvent::error() const noexcept
{
    return m_error;
}

int AsterOrderResponseEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterOrderResponseEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterOrderResponseEvent::name() const noexcept
{
    return "AsterOrderResponseEvent";
}

std::string_view AsterOrderResponseEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterOrderResponseEvent::description() const noexcept
{
    return "委托操作响应";
}

AsterEvent::Category AsterOrderResponseEvent::category() const noexcept
{
    return Category::Trade;
}
