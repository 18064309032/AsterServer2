#include "asterbarevent.h"

AsterBarEvent::AsterBarEvent(const AsterBar& bar)
    : m_bar(bar)
{
}

const AsterBar& AsterBarEvent::bar() const noexcept
{
    return m_bar;
}

std::string_view AsterBarEvent::name() const noexcept
{
    return "AsterBarEvent";
}

std::string_view AsterBarEvent::source() const noexcept
{
    return "AsterMarketEngine";
}

std::string_view AsterBarEvent::description() const noexcept
{
    return "K线已改变";
}

AsterEvent::Category AsterBarEvent::category() const noexcept
{
    return AsterEvent::Category::Market;
}
