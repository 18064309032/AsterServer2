#include "astertradeevent.h"

AsterTradeEvent::AsterTradeEvent(const AsterTrade& trade)
    : m_trade(trade)
{
}

const AsterTrade& AsterTradeEvent::trade() const noexcept
{
    return m_trade;
}

std::string_view AsterTradeEvent::name() const noexcept
{
    return "AsterTradeEvent";
}

std::string_view AsterTradeEvent::source() const noexcept
{
    return "AsterTradeEngine";
}

std::string_view AsterTradeEvent::description() const noexcept
{
    return "收到成交回报";
}

AsterEvent::Category AsterTradeEvent::category() const noexcept
{
    return AsterEvent::Category::Trade;
}
