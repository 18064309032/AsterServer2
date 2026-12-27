#include "asterparkedorderevent.h"

AsterParkedOrderEvent::AsterParkedOrderEvent(
        Mode mode,
        const AsterTd::ParkedOrder* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_operation(mode == Mode::Insert ? Operation::Insert : Operation::Query)
    , m_target(Target::Order)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ParkedOrder>(*record);
    }
}

AsterParkedOrderEvent::AsterParkedOrderEvent(
        Mode mode,
        const AsterTd::ParkedOrderAction* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_operation(mode == Mode::Insert ? Operation::Insert : Operation::Query)
    , m_target(Target::Action)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ParkedOrderAction>(*record);
    }
}

AsterParkedOrderEvent::AsterParkedOrderEvent(
        const AsterTd::RemoveParkedOrder* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_operation(Operation::Remove)
    , m_target(Target::Order)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::RemoveParkedOrder>(*record);
    }
}

AsterParkedOrderEvent::AsterParkedOrderEvent(
        const AsterTd::RemoveParkedOrderAction* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_operation(Operation::Remove)
    , m_target(Target::Action)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::RemoveParkedOrderAction>(*record);
    }
}

AsterParkedOrderEvent::Operation AsterParkedOrderEvent::operation() const noexcept
{
    return m_operation;
}

AsterParkedOrderEvent::Target AsterParkedOrderEvent::target() const noexcept
{
    return m_target;
}

const AsterTd::ParkedOrder* AsterParkedOrderEvent::parkedOrder() const noexcept
{
    return std::get_if<AsterTd::ParkedOrder>(&m_record);
}

const AsterTd::ParkedOrderAction* AsterParkedOrderEvent::parkedOrderAction() const noexcept
{
    return std::get_if<AsterTd::ParkedOrderAction>(&m_record);
}

const AsterTd::RemoveParkedOrder* AsterParkedOrderEvent::removeParkedOrder() const noexcept
{
    return std::get_if<AsterTd::RemoveParkedOrder>(&m_record);
}

const AsterTd::RemoveParkedOrderAction* AsterParkedOrderEvent::removeParkedOrderAction() const noexcept
{
    return std::get_if<AsterTd::RemoveParkedOrderAction>(&m_record);
}

bool AsterParkedOrderEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterParkedOrderEvent::error() const noexcept
{
    return m_error;
}

int AsterParkedOrderEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterParkedOrderEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterParkedOrderEvent::name() const noexcept
{
    return "AsterParkedOrderEvent";
}

std::string_view AsterParkedOrderEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterParkedOrderEvent::description() const noexcept
{
    return "预埋委托";
}

AsterEvent::Category AsterParkedOrderEvent::category() const noexcept
{
    return Category::Trade;
}
