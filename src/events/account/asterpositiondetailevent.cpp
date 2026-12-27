#include "asterpositiondetailevent.h"

AsterPositionDetailEvent::AsterPositionDetailEvent(const AsterPositionDetail& positionDetail)
    : m_kind(Kind::Update)
    , m_positionDetail(positionDetail)
    , m_hasRecord(true)
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterPositionDetailEvent::AsterPositionDetailEvent(
        const AsterPositionDetail* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Query)
    , m_positionDetail(record ? *record : AsterPositionDetail())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterPositionDetailEvent::Kind AsterPositionDetailEvent::kind() const noexcept
{
    return m_kind;
}

const AsterPositionDetail& AsterPositionDetailEvent::positionDetail() const noexcept
{
    return m_positionDetail;
}

bool AsterPositionDetailEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterPositionDetailEvent::error() const noexcept
{
    return m_error;
}

int AsterPositionDetailEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterPositionDetailEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterPositionDetailEvent::name() const noexcept
{
    return "AsterPositionDetailEvent";
}

std::string_view AsterPositionDetailEvent::source() const noexcept
{
    return m_kind == Kind::Query ? "AsterTdApi" : "AsterTradeEngine";
}

std::string_view AsterPositionDetailEvent::description() const noexcept
{
    return m_kind == Kind::Query ? "持仓明细查询响应" : "持仓明细已更新";
}

AsterEvent::Category AsterPositionDetailEvent::category() const noexcept
{
    return Category::Account;
}
