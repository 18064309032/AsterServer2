#include "astertradeerrorevent.h"

AsterTradeErrorEvent::AsterTradeErrorEvent(const AsterError& error)
    : m_kind(Kind::Business)
    , m_error(error)
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterTradeErrorEvent::AsterTradeErrorEvent(const AsterError& error, int requestId, bool isLast)
    : m_kind(Kind::Response)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterTradeErrorEvent::Kind AsterTradeErrorEvent::kind() const noexcept
{
    return m_kind;
}

const AsterError& AsterTradeErrorEvent::error() const noexcept
{
    return m_error;
}

int AsterTradeErrorEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterTradeErrorEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterTradeErrorEvent::name() const noexcept
{
    return "AsterTradeErrorEvent";
}

std::string_view AsterTradeErrorEvent::source() const noexcept
{
    return m_kind == Kind::Response ? "AsterTdApi" : "AsterTradeEngine";
}

std::string_view AsterTradeErrorEvent::description() const noexcept
{
    return m_kind == Kind::Response ? "柜台错误响应" : "交易会话发生错误";
}

AsterEvent::Category AsterTradeErrorEvent::category() const noexcept
{
    return Category::Trade;
}
