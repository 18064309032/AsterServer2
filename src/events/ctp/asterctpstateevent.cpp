#include "asterctpstateevent.h"

AsterCtpStateEvent::AsterCtpStateEvent(State state)
    : m_state(state)
    , m_fromApi(false)
    , m_reason(0)
    , m_hasLoginResponse(false)
    , m_loginResponse()
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterCtpStateEvent::AsterCtpStateEvent(Front front, int reason)
    : m_state(front == Front::Connected ? State::TdConnected : State::TdDisconnected)
    , m_fromApi(true)
    , m_reason(reason)
    , m_hasLoginResponse(false)
    , m_loginResponse()
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterCtpStateEvent::AsterCtpStateEvent(Response response, const AsterError& error, int requestId, bool isLast)
    : m_state(response == Response::Authenticate ? State::TdAuthenticating : State::TdLoggingOut)
    , m_fromApi(true)
    , m_reason(0)
    , m_hasLoginResponse(false)
    , m_loginResponse()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (response == Response::Authenticate)
    {
        if (error)
        {
            m_state = State::TdAuthenticationFailed;
        }
        else if (isLast)
        {
            m_state = State::TdAuthenticated;
        }
    }
    else if (error)
    {
        m_state = State::TdLogoutFailed;
    }
    else if (isLast)
    {
        m_state = State::TdLoggedOut;
    }
}

AsterCtpStateEvent::AsterCtpStateEvent(
        const AsterLoginResponse* login,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_state(State::TdLoggingIn)
    , m_fromApi(true)
    , m_reason(0)
    , m_hasLoginResponse(login != nullptr)
    , m_loginResponse(login ? *login : AsterLoginResponse())
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (error)
    {
        m_state = State::TdLoginFailed;
    }
    else if (isLast)
    {
        m_state = login && login->isValid() ? State::TdLoggedIn : State::TdLoginIncomplete;
    }
}

AsterCtpStateEvent::State AsterCtpStateEvent::state() const noexcept
{
    return m_state;
}

int AsterCtpStateEvent::reason() const noexcept
{
    return m_reason;
}

bool AsterCtpStateEvent::hasLoginResponse() const noexcept
{
    return m_hasLoginResponse;
}

const AsterLoginResponse& AsterCtpStateEvent::loginResponse() const noexcept
{
    return m_loginResponse;
}

const AsterError& AsterCtpStateEvent::error() const noexcept
{
    return m_error;
}

int AsterCtpStateEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterCtpStateEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterCtpStateEvent::name() const noexcept
{
    return "AsterCtpStateEvent";
}

std::string_view AsterCtpStateEvent::source() const noexcept
{
    if (m_fromApi)
    {
        return "AsterTdApi";
    }
    return category() == Category::Market ? "AsterMarketEngine" : "AsterTradeEngine";
}

std::string_view AsterCtpStateEvent::description() const noexcept
{
    return m_fromApi ? "交易接口会话回报" : "CTP 接口状态已改变";
}

AsterEvent::Category AsterCtpStateEvent::category() const noexcept
{
    const bool market = m_state == State::MdConnected || m_state == State::MdDisconnected ||
                        m_state == State::MdLoggedIn || m_state == State::MdLoggedOut || m_state == State::MdReady;
    return market ? Category::Market : Category::Trade;
}
