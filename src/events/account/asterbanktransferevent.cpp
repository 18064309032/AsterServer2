#include "asterbanktransferevent.h"

AsterBankTransferEvent::AsterBankTransferEvent(
        Direction direction,
        Initiator initiator,
        const AsterTd::RspTransfer* record)
    : m_direction(direction)
    , m_initiator(initiator)
    , m_operation(Operation::Transfer)
    , m_stage(Stage::Report)
    , m_record()
    , m_error(record ? AsterError(record->errorId, record->errorMsg) : AsterError())
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::RspTransfer>(*record);
    }
}

AsterBankTransferEvent::AsterBankTransferEvent(
        Direction direction,
        RepealSource repealSource,
        const AsterTd::RspRepeal* record)
    : m_direction(direction)
    , m_initiator(repealSource == RepealSource::Bank ? Initiator::Bank : Initiator::Future)
    , m_operation(repealSource == RepealSource::FutureManual ? Operation::ManualRepeal : Operation::Repeal)
    , m_stage(Stage::Report)
    , m_record()
    , m_error(record ? AsterError(record->errorId, record->errorMsg) : AsterError())
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::RspRepeal>(*record);
    }
}

AsterBankTransferEvent::AsterBankTransferEvent(
        Direction direction,
        const AsterTd::ReqTransfer* record,
        const AsterError& error)
    : m_direction(direction)
    , m_initiator(Initiator::Future)
    , m_operation(Operation::Transfer)
    , m_stage(Stage::Error)
    , m_record()
    , m_error(error)
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::ReqTransfer>(*record);
    }
}

AsterBankTransferEvent::AsterBankTransferEvent(
        Direction direction,
        const AsterTd::ReqRepeal* record,
        const AsterError& error)
    : m_direction(direction)
    , m_initiator(Initiator::Future)
    , m_operation(Operation::ManualRepeal)
    , m_stage(Stage::Error)
    , m_record()
    , m_error(error)
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::ReqRepeal>(*record);
    }
}

AsterBankTransferEvent::AsterBankTransferEvent(
        Direction direction,
        const AsterTd::ReqTransfer* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_direction(direction)
    , m_initiator(Initiator::Future)
    , m_operation(Operation::Transfer)
    , m_stage(Stage::Response)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ReqTransfer>(*record);
    }
}

AsterBankTransferEvent::Direction AsterBankTransferEvent::direction() const noexcept
{
    return m_direction;
}

AsterBankTransferEvent::Initiator AsterBankTransferEvent::initiator() const noexcept
{
    return m_initiator;
}

AsterBankTransferEvent::Operation AsterBankTransferEvent::operation() const noexcept
{
    return m_operation;
}

AsterBankTransferEvent::Stage AsterBankTransferEvent::stage() const noexcept
{
    return m_stage;
}

const AsterTd::RspTransfer* AsterBankTransferEvent::transferReport() const noexcept
{
    return std::get_if<AsterTd::RspTransfer>(&m_record);
}

const AsterTd::RspRepeal* AsterBankTransferEvent::repealReport() const noexcept
{
    return std::get_if<AsterTd::RspRepeal>(&m_record);
}

const AsterTd::ReqTransfer* AsterBankTransferEvent::transferRequest() const noexcept
{
    return std::get_if<AsterTd::ReqTransfer>(&m_record);
}

const AsterTd::ReqRepeal* AsterBankTransferEvent::repealRequest() const noexcept
{
    return std::get_if<AsterTd::ReqRepeal>(&m_record);
}

bool AsterBankTransferEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterBankTransferEvent::error() const noexcept
{
    return m_error;
}

bool AsterBankTransferEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterBankTransferEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterBankTransferEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterBankTransferEvent::name() const noexcept
{
    return "AsterBankTransferEvent";
}

std::string_view AsterBankTransferEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterBankTransferEvent::description() const noexcept
{
    return "银期转账";
}

AsterEvent::Category AsterBankTransferEvent::category() const noexcept
{
    return Category::Account;
}
