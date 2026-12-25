#include "asterpositiondetailevent.h"

AsterPositionDetailEvent::AsterPositionDetailEvent(const AsterPositionDetail& positionDetail)
    : m_positionDetail(positionDetail)
{
}

const AsterPositionDetail& AsterPositionDetailEvent::positionDetail() const noexcept
{
    return m_positionDetail;
}

std::string_view AsterPositionDetailEvent::name() const noexcept
{
    return "AsterPositionDetailEvent";
}

std::string_view AsterPositionDetailEvent::source() const noexcept
{
    return "AsterTradeEngine";
}

std::string_view AsterPositionDetailEvent::description() const noexcept
{
    return "持仓明细已更新";
}

AsterEvent::Category AsterPositionDetailEvent::category() const noexcept
{
    return AsterEvent::Category::Account;
}
