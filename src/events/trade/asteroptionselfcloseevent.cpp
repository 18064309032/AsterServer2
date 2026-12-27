#include "asteroptionselfcloseevent.h"

AsterOptionSelfCloseEvent::AsterOptionSelfCloseEvent(
        const AsterTd::InputOptionSelfClose* record,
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
        m_record.emplace<AsterTd::InputOptionSelfClose>(*record);
    }
}

AsterOptionSelfCloseEvent::AsterOptionSelfCloseEvent(
        const AsterTd::InputOptionSelfCloseAction* record,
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
        m_record.emplace<AsterTd::InputOptionSelfCloseAction>(*record);
    }
}

AsterOptionSelfCloseEvent::AsterOptionSelfCloseEvent(
        const AsterTd::OptionSelfClose* record,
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
        m_record.emplace<AsterTd::OptionSelfClose>(*record);
    }
}

AsterOptionSelfCloseEvent::AsterOptionSelfCloseEvent(const AsterTd::OptionSelfClose* record)
    : m_kind(Kind::Realtime)
    , m_record()
    , m_error()
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::OptionSelfClose>(*record);
    }
}

AsterOptionSelfCloseEvent::AsterOptionSelfCloseEvent(
        const AsterTd::InputOptionSelfClose* record,
        const AsterError& error)
    : m_kind(Kind::InsertError)
    , m_record()
    , m_error(error)
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputOptionSelfClose>(*record);
    }
}

AsterOptionSelfCloseEvent::AsterOptionSelfCloseEvent(
        const AsterTd::OptionSelfCloseAction* record,
        const AsterError& error)
    : m_kind(Kind::ActionError)
    , m_record()
    , m_error(error)
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::OptionSelfCloseAction>(*record);
    }
}

AsterOptionSelfCloseEvent::Kind AsterOptionSelfCloseEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::InputOptionSelfClose* AsterOptionSelfCloseEvent::inputOptionSelfClose() const noexcept
{
    return std::get_if<AsterTd::InputOptionSelfClose>(&m_record);
}

const AsterTd::InputOptionSelfCloseAction* AsterOptionSelfCloseEvent::inputOptionSelfCloseAction() const noexcept
{
    return std::get_if<AsterTd::InputOptionSelfCloseAction>(&m_record);
}

const AsterTd::OptionSelfClose* AsterOptionSelfCloseEvent::optionSelfClose() const noexcept
{
    return std::get_if<AsterTd::OptionSelfClose>(&m_record);
}

const AsterTd::OptionSelfCloseAction* AsterOptionSelfCloseEvent::optionSelfCloseAction() const noexcept
{
    return std::get_if<AsterTd::OptionSelfCloseAction>(&m_record);
}

bool AsterOptionSelfCloseEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterOptionSelfCloseEvent::error() const noexcept
{
    return m_error;
}

bool AsterOptionSelfCloseEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterOptionSelfCloseEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterOptionSelfCloseEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterOptionSelfCloseEvent::name() const noexcept
{
    return "AsterOptionSelfCloseEvent";
}

std::string_view AsterOptionSelfCloseEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterOptionSelfCloseEvent::description() const noexcept
{
    return "期权自对冲";
}

AsterEvent::Category AsterOptionSelfCloseEvent::category() const noexcept
{
    return Category::Trade;
}
