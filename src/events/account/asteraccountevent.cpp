#include "asteraccountevent.h"

AsterAccountEvent::AsterAccountEvent(const AsterAccount& account)
    : m_kind(Kind::Update)
    , m_scope(Scope::Investor)
    , m_account(account)
    , m_hasRecord(true)
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterAccountEvent::AsterAccountEvent(
        Scope scope,
        const AsterAccount* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Query)
    , m_scope(scope)
    , m_account(record ? *record : AsterAccount())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterAccountEvent::Kind AsterAccountEvent::kind() const noexcept
{
    return m_kind;
}

AsterAccountEvent::Scope AsterAccountEvent::scope() const noexcept
{
    return m_scope;
}

const AsterAccount& AsterAccountEvent::account() const noexcept
{
    return m_account;
}

bool AsterAccountEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterAccountEvent::error() const noexcept
{
    return m_error;
}

int AsterAccountEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterAccountEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterAccountEvent::name() const noexcept
{
    return "AsterAccountEvent";
}

std::string_view AsterAccountEvent::source() const noexcept
{
    return m_kind == Kind::Query ? "AsterTdApi" : "AsterTradeEngine";
}

std::string_view AsterAccountEvent::description() const noexcept
{
    return m_kind == Kind::Query ? "资金账户查询响应" : "账户资金已更新";
}

AsterEvent::Category AsterAccountEvent::category() const noexcept
{
    return Category::Account;
}
