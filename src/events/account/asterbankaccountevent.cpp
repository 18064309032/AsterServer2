#include "asterbankaccountevent.h"

AsterBankAccountEvent::AsterBankAccountEvent(
        const AsterTd::Accountregister* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Registration)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::Accountregister>(*record);
    }
}

AsterBankAccountEvent::AsterBankAccountEvent(const AsterTd::OpenAccount* record)
    : m_kind(Kind::Open)
    , m_record()
    , m_error(record ? AsterError(record->errorId, record->errorMsg) : AsterError())
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::OpenAccount>(*record);
    }
}

AsterBankAccountEvent::AsterBankAccountEvent(const AsterTd::CancelAccount* record)
    : m_kind(Kind::Cancel)
    , m_record()
    , m_error(record ? AsterError(record->errorId, record->errorMsg) : AsterError())
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::CancelAccount>(*record);
    }
}

AsterBankAccountEvent::AsterBankAccountEvent(const AsterTd::ChangeAccount* record)
    : m_kind(Kind::Change)
    , m_record()
    , m_error(record ? AsterError(record->errorId, record->errorMsg) : AsterError())
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::ChangeAccount>(*record);
    }
}

AsterBankAccountEvent::Kind AsterBankAccountEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::Accountregister* AsterBankAccountEvent::registration() const noexcept
{
    return std::get_if<AsterTd::Accountregister>(&m_record);
}

const AsterTd::OpenAccount* AsterBankAccountEvent::openAccount() const noexcept
{
    return std::get_if<AsterTd::OpenAccount>(&m_record);
}

const AsterTd::CancelAccount* AsterBankAccountEvent::cancelAccount() const noexcept
{
    return std::get_if<AsterTd::CancelAccount>(&m_record);
}

const AsterTd::ChangeAccount* AsterBankAccountEvent::changeAccount() const noexcept
{
    return std::get_if<AsterTd::ChangeAccount>(&m_record);
}

bool AsterBankAccountEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterBankAccountEvent::error() const noexcept
{
    return m_error;
}

bool AsterBankAccountEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterBankAccountEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterBankAccountEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterBankAccountEvent::name() const noexcept
{
    return "AsterBankAccountEvent";
}

std::string_view AsterBankAccountEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterBankAccountEvent::description() const noexcept
{
    return "银期账户";
}

AsterEvent::Category AsterBankAccountEvent::category() const noexcept
{
    return Category::Account;
}
