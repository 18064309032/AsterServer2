#include "asterpasswordupdateevent.h"

AsterPasswordUpdateEvent::AsterPasswordUpdateEvent(
        const AsterTd::UserPasswordUpdate* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::User)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::UserPasswordUpdate>(*record);
    }
}

AsterPasswordUpdateEvent::AsterPasswordUpdateEvent(
        const AsterTd::TradingAccountPasswordUpdate* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::TradingAccount)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::TradingAccountPasswordUpdate>(*record);
    }
}

AsterPasswordUpdateEvent::Kind AsterPasswordUpdateEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::UserPasswordUpdate* AsterPasswordUpdateEvent::userPasswordUpdate() const noexcept
{
    return std::get_if<AsterTd::UserPasswordUpdate>(&m_record);
}

const AsterTd::TradingAccountPasswordUpdate* AsterPasswordUpdateEvent::tradingAccountPasswordUpdate() const noexcept
{
    return std::get_if<AsterTd::TradingAccountPasswordUpdate>(&m_record);
}

bool AsterPasswordUpdateEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterPasswordUpdateEvent::error() const noexcept
{
    return m_error;
}

int AsterPasswordUpdateEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterPasswordUpdateEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterPasswordUpdateEvent::name() const noexcept
{
    return "AsterPasswordUpdateEvent";
}

std::string_view AsterPasswordUpdateEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterPasswordUpdateEvent::description() const noexcept
{
    return "密码修改";
}

AsterEvent::Category AsterPasswordUpdateEvent::category() const noexcept
{
    return Category::Trade;
}
