#include "astermarketerrorevent.h"

AsterMarketErrorEvent::AsterMarketErrorEvent(const AsterError& error)
    : m_error(error)
{
}

const AsterError& AsterMarketErrorEvent::error() const noexcept
{
    return m_error;
}

std::string_view AsterMarketErrorEvent::name() const noexcept
{
    return "AsterMarketErrorEvent";
}

std::string_view AsterMarketErrorEvent::source() const noexcept
{
    return "AsterMarketEngine";
}

std::string_view AsterMarketErrorEvent::description() const noexcept
{
    return "行情发生错误";
}

AsterEvent::Category AsterMarketErrorEvent::category() const noexcept
{
    return AsterEvent::Category::Market;
}
