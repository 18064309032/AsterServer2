#include "astertransferserialevent.h"

AsterTransferSerialEvent::AsterTransferSerialEvent(
        const AsterTd::TransferSerial* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_transferSerial(record ? *record : AsterTd::TransferSerial())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::TransferSerial& AsterTransferSerialEvent::transferSerial() const noexcept
{
    return m_transferSerial;
}

bool AsterTransferSerialEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterTransferSerialEvent::error() const noexcept
{
    return m_error;
}

int AsterTransferSerialEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterTransferSerialEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterTransferSerialEvent::name() const noexcept
{
    return "AsterTransferSerialEvent";
}

std::string_view AsterTransferSerialEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterTransferSerialEvent::description() const noexcept
{
    return "银期转账流水";
}

AsterEvent::Category AsterTransferSerialEvent::category() const noexcept
{
    return Category::Account;
}
