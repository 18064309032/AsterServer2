#include "astertransferbankevent.h"

AsterTransferBankEvent::AsterTransferBankEvent(
        const AsterTd::TransferBank* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Transfer)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::TransferBank>(*record);
    }
}

AsterTransferBankEvent::AsterTransferBankEvent(
        const AsterTd::ContractBank* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Contract)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ContractBank>(*record);
    }
}

AsterTransferBankEvent::Kind AsterTransferBankEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::TransferBank* AsterTransferBankEvent::transferBank() const noexcept
{
    return std::get_if<AsterTd::TransferBank>(&m_record);
}

const AsterTd::ContractBank* AsterTransferBankEvent::contractBank() const noexcept
{
    return std::get_if<AsterTd::ContractBank>(&m_record);
}

bool AsterTransferBankEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterTransferBankEvent::error() const noexcept
{
    return m_error;
}

int AsterTransferBankEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterTransferBankEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterTransferBankEvent::name() const noexcept
{
    return "AsterTransferBankEvent";
}

std::string_view AsterTransferBankEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterTransferBankEvent::description() const noexcept
{
    return "转账银行";
}

AsterEvent::Category AsterTransferBankEvent::category() const noexcept
{
    return Category::Account;
}
