#include "asterorderevent.h"

AsterOrderEvent::AsterOrderEvent(const AsterOrder& order)
    : m_order(order)
{
}

const AsterOrder& AsterOrderEvent::order() const noexcept
{
    return m_order;
}

std::string_view AsterOrderEvent::name() const noexcept
{
    return "AsterOrderEvent";
}

std::string_view AsterOrderEvent::source() const noexcept
{
    return "AsterTradeEngine";
}

std::string_view AsterOrderEvent::description() const noexcept
{
    return "委托已更新";
}

AsterEvent::Category AsterOrderEvent::category() const noexcept
{
    return AsterEvent::Category::Trade;
}
