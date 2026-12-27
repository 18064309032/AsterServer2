#include "asterbankbalanceevent.h"

AsterBankBalanceEvent::AsterBankBalanceEvent(const AsterTd::NotifyQueryAccount* record)
    : m_kind(Kind::Report)
    , m_record()
    , m_error(record ? AsterError(record->errorId, record->errorMsg) : AsterError())
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::NotifyQueryAccount>(*record);
    }
}

AsterBankBalanceEvent::AsterBankBalanceEvent(const AsterTd::ReqQueryAccount* record, const AsterError& error)
    : m_kind(Kind::Error)
    , m_record()
    , m_error(error)
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::ReqQueryAccount>(*record);
    }
}

AsterBankBalanceEvent::AsterBankBalanceEvent(
        const AsterTd::ReqQueryAccount* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Response)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ReqQueryAccount>(*record);
    }
}

AsterBankBalanceEvent::Kind AsterBankBalanceEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::NotifyQueryAccount* AsterBankBalanceEvent::notifyQueryAccount() const noexcept
{
    return std::get_if<AsterTd::NotifyQueryAccount>(&m_record);
}

const AsterTd::ReqQueryAccount* AsterBankBalanceEvent::reqQueryAccount() const noexcept
{
    return std::get_if<AsterTd::ReqQueryAccount>(&m_record);
}

bool AsterBankBalanceEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterBankBalanceEvent::error() const noexcept
{
    return m_error;
}

bool AsterBankBalanceEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterBankBalanceEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterBankBalanceEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterBankBalanceEvent::name() const noexcept
{
    return "AsterBankBalanceEvent";
}

std::string_view AsterBankBalanceEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterBankBalanceEvent::description() const noexcept
{
    return "银行余额";
}

AsterEvent::Category AsterBankBalanceEvent::category() const noexcept
{
    return Category::Account;
}
