#include "asterrcamsinvestorcombpositionevent.h"

AsterRcamsInvestorCombPositionEvent::AsterRcamsInvestorCombPositionEvent(
        const AsterTd::RCAMSInvestorCombPosition* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_rcamsInvestorCombPosition(record ? *record : AsterTd::RCAMSInvestorCombPosition())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::RCAMSInvestorCombPosition& AsterRcamsInvestorCombPositionEvent::rcamsInvestorCombPosition() const noexcept
{
    return m_rcamsInvestorCombPosition;
}

bool AsterRcamsInvestorCombPositionEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterRcamsInvestorCombPositionEvent::error() const noexcept
{
    return m_error;
}

int AsterRcamsInvestorCombPositionEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterRcamsInvestorCombPositionEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterRcamsInvestorCombPositionEvent::name() const noexcept
{
    return "AsterRcamsInvestorCombPositionEvent";
}

std::string_view AsterRcamsInvestorCombPositionEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterRcamsInvestorCombPositionEvent::description() const noexcept
{
    return "RCAMS投资者组合持仓";
}

AsterEvent::Category AsterRcamsInvestorCombPositionEvent::category() const noexcept
{
    return Category::Account;
}
