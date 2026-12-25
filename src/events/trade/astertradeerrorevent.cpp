#include "astertradeerrorevent.h"

AsterTradeErrorEvent::AsterTradeErrorEvent(const AsterError& error)
    : m_error(error)
{
}

const AsterError& AsterTradeErrorEvent::error() const noexcept
{
    return m_error;
}

std::string_view AsterTradeErrorEvent::name() const noexcept
{
    return "AsterTradeErrorEvent";
}

std::string_view AsterTradeErrorEvent::source() const noexcept
{
    return "AsterTradeEngine";
}

std::string_view AsterTradeErrorEvent::description() const noexcept
{
    return "交易会话发生错误";
}

AsterEvent::Category AsterTradeErrorEvent::category() const noexcept
{
    return AsterEvent::Category::Trade;
}
