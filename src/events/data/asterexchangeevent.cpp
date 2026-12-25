#include "asterexchangeevent.h"

AsterExchangeEvent::AsterExchangeEvent(const AsterExchange& exchange)
    : m_exchange(exchange)
{
}

const AsterExchange& AsterExchangeEvent::exchange() const noexcept
{
    return m_exchange;
}

std::string_view AsterExchangeEvent::name() const noexcept
{
    return "AsterExchangeEvent";
}

std::string_view AsterExchangeEvent::source() const noexcept
{
    return "AsterDataEngine";
}

std::string_view AsterExchangeEvent::description() const noexcept
{
    return "交易所资料已更新";
}

AsterEvent::Category AsterExchangeEvent::category() const noexcept
{
    return AsterEvent::Category::Data;
}
