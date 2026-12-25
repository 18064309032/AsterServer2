#include "asterctpstateevent.h"

AsterCtpStateEvent::AsterCtpStateEvent(State state)
    : m_state(state)
{
}

AsterCtpStateEvent::State AsterCtpStateEvent::state() const noexcept
{
    return m_state;
}

std::string_view AsterCtpStateEvent::name() const noexcept
{
    return "AsterCtpStateEvent";
}

std::string_view AsterCtpStateEvent::source() const noexcept
{
    return category() == Category::Market ? "AsterMarketEngine" : "AsterTradeEngine";
}

std::string_view AsterCtpStateEvent::description() const noexcept
{
    return "CTP 接口状态已改变";
}

AsterEvent::Category AsterCtpStateEvent::category() const noexcept
{
    const bool market = m_state == State::MdConnected || m_state == State::MdDisconnected ||
                        m_state == State::MdLoggedIn || m_state == State::MdLoggedOut || m_state == State::MdReady;
    return market ? Category::Market : Category::Trade;
}
