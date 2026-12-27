#include "astercombinedpositiondetailevent.h"

AsterCombinedPositionDetailEvent::AsterCombinedPositionDetailEvent(
        const AsterTd::InvestorPositionCombineDetail* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_combinedPositionDetail(record ? *record : AsterTd::InvestorPositionCombineDetail())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::InvestorPositionCombineDetail& AsterCombinedPositionDetailEvent::combinedPositionDetail() const noexcept
{
    return m_combinedPositionDetail;
}

bool AsterCombinedPositionDetailEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterCombinedPositionDetailEvent::error() const noexcept
{
    return m_error;
}

int AsterCombinedPositionDetailEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterCombinedPositionDetailEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterCombinedPositionDetailEvent::name() const noexcept
{
    return "AsterCombinedPositionDetailEvent";
}

std::string_view AsterCombinedPositionDetailEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterCombinedPositionDetailEvent::description() const noexcept
{
    return "组合持仓明细";
}

AsterEvent::Category AsterCombinedPositionDetailEvent::category() const noexcept
{
    return Category::Account;
}
