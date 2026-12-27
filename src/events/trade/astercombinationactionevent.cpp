#include "astercombinationactionevent.h"

AsterCombinationActionEvent::AsterCombinationActionEvent(
        const AsterTd::InputCombAction* record,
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
        m_record.emplace<AsterTd::InputCombAction>(*record);
    }
}

AsterCombinationActionEvent::AsterCombinationActionEvent(
        const AsterTd::CombAction* record,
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
        m_record.emplace<AsterTd::CombAction>(*record);
    }
}

AsterCombinationActionEvent::AsterCombinationActionEvent(const AsterTd::CombAction* record)
    : m_kind(Kind::Realtime)
    , m_record()
    , m_error()
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::CombAction>(*record);
    }
}

AsterCombinationActionEvent::AsterCombinationActionEvent(
        const AsterTd::InputCombAction* record,
        const AsterError& error)
    : m_kind(Kind::InsertError)
    , m_record()
    , m_error(error)
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputCombAction>(*record);
    }
}

AsterCombinationActionEvent::Kind AsterCombinationActionEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::InputCombAction* AsterCombinationActionEvent::inputCombAction() const noexcept
{
    return std::get_if<AsterTd::InputCombAction>(&m_record);
}

const AsterTd::CombAction* AsterCombinationActionEvent::combAction() const noexcept
{
    return std::get_if<AsterTd::CombAction>(&m_record);
}

bool AsterCombinationActionEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterCombinationActionEvent::error() const noexcept
{
    return m_error;
}

bool AsterCombinationActionEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterCombinationActionEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterCombinationActionEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterCombinationActionEvent::name() const noexcept
{
    return "AsterCombinationActionEvent";
}

std::string_view AsterCombinationActionEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterCombinationActionEvent::description() const noexcept
{
    return "组合申请";
}

AsterEvent::Category AsterCombinationActionEvent::category() const noexcept
{
    return Category::Trade;
}
