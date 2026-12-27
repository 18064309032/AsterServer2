#include "asterexecorderevent.h"

AsterExecOrderEvent::AsterExecOrderEvent(
        const AsterTd::InputExecOrder* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::InsertResponse)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputExecOrder>(*record);
    }
}

AsterExecOrderEvent::AsterExecOrderEvent(
        const AsterTd::InputExecOrderAction* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::ActionResponse)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputExecOrderAction>(*record);
    }
}

AsterExecOrderEvent::AsterExecOrderEvent(
        const AsterTd::ExecOrder* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Query)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ExecOrder>(*record);
    }
}

AsterExecOrderEvent::AsterExecOrderEvent(const AsterTd::ExecOrder* record)
    : m_kind(Kind::Realtime)
    , m_record()
    , m_error()
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::ExecOrder>(*record);
    }
}

AsterExecOrderEvent::AsterExecOrderEvent(const AsterTd::InputExecOrder* record, const AsterError& error)
    : m_kind(Kind::InsertError)
    , m_record()
    , m_error(error)
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputExecOrder>(*record);
    }
}

AsterExecOrderEvent::AsterExecOrderEvent(const AsterTd::ExecOrderAction* record, const AsterError& error)
    : m_kind(Kind::ActionError)
    , m_record()
    , m_error(error)
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::ExecOrderAction>(*record);
    }
}

AsterExecOrderEvent::Kind AsterExecOrderEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::InputExecOrder* AsterExecOrderEvent::inputExecOrder() const noexcept
{
    return std::get_if<AsterTd::InputExecOrder>(&m_record);
}

const AsterTd::InputExecOrderAction* AsterExecOrderEvent::inputExecOrderAction() const noexcept
{
    return std::get_if<AsterTd::InputExecOrderAction>(&m_record);
}

const AsterTd::ExecOrder* AsterExecOrderEvent::execOrder() const noexcept
{
    return std::get_if<AsterTd::ExecOrder>(&m_record);
}

const AsterTd::ExecOrderAction* AsterExecOrderEvent::execOrderAction() const noexcept
{
    return std::get_if<AsterTd::ExecOrderAction>(&m_record);
}

bool AsterExecOrderEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterExecOrderEvent::error() const noexcept
{
    return m_error;
}

bool AsterExecOrderEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterExecOrderEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterExecOrderEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterExecOrderEvent::name() const noexcept
{
    return "AsterExecOrderEvent";
}

std::string_view AsterExecOrderEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterExecOrderEvent::description() const noexcept
{
    return "执行宣告";
}

AsterEvent::Category AsterExecOrderEvent::category() const noexcept
{
    return Category::Trade;
}
