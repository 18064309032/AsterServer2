#include "astersettlementinfoevent.h"

AsterSettlementInfoEvent::AsterSettlementInfoEvent(
        const AsterSettlementInfo* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_settlementInfo(record ? *record : AsterSettlementInfo())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterSettlementInfo& AsterSettlementInfoEvent::settlementInfo() const noexcept
{
    return m_settlementInfo;
}

bool AsterSettlementInfoEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterSettlementInfoEvent::error() const noexcept
{
    return m_error;
}

int AsterSettlementInfoEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterSettlementInfoEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterSettlementInfoEvent::name() const noexcept
{
    return "AsterSettlementInfoEvent";
}

std::string_view AsterSettlementInfoEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterSettlementInfoEvent::description() const noexcept
{
    return "结算单片段";
}

AsterEvent::Category AsterSettlementInfoEvent::category() const noexcept
{
    return Category::Trade;
}
