#include "astersettlementconfirmevent.h"

AsterSettlementConfirmEvent::AsterSettlementConfirmEvent(
        Kind kind,
        const AsterSettlementConfirm* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(kind)
    , m_settlementConfirm(record ? *record : AsterSettlementConfirm())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterSettlementConfirmEvent::Kind AsterSettlementConfirmEvent::kind() const noexcept
{
    return m_kind;
}

const AsterSettlementConfirm& AsterSettlementConfirmEvent::settlementConfirm() const noexcept
{
    return m_settlementConfirm;
}

bool AsterSettlementConfirmEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterSettlementConfirmEvent::error() const noexcept
{
    return m_error;
}

int AsterSettlementConfirmEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterSettlementConfirmEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterSettlementConfirmEvent::name() const noexcept
{
    return "AsterSettlementConfirmEvent";
}

std::string_view AsterSettlementConfirmEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterSettlementConfirmEvent::description() const noexcept
{
    return "结算确认";
}

AsterEvent::Category AsterSettlementConfirmEvent::category() const noexcept
{
    return Category::Trade;
}
