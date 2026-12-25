#include "asterpositionevent.h"

AsterPositionEvent::AsterPositionEvent(const AsterPosition& position)
    : m_position(position)
{
}

const AsterPosition& AsterPositionEvent::position() const noexcept
{
    return m_position;
}

std::string_view AsterPositionEvent::name() const noexcept
{
    return "AsterPositionEvent";
}

std::string_view AsterPositionEvent::source() const noexcept
{
    return "AsterTradeEngine";
}

std::string_view AsterPositionEvent::description() const noexcept
{
    return "持仓已更新";
}

AsterEvent::Category AsterPositionEvent::category() const noexcept
{
    return AsterEvent::Category::Account;
}
