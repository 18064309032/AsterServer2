#include "asterordererrorevent.h"

AsterOrderErrorEvent::AsterOrderErrorEvent(std::uint64_t requestId,
                                           Operation operation,
                                           const std::string& orderRef,
                                           const AsterError& error)
    : m_requestId(requestId)
    , m_operation(operation)
    , m_orderRef(orderRef)
    , m_error(error)
{
}

std::uint64_t AsterOrderErrorEvent::requestId() const noexcept
{
    return m_requestId;
}

AsterOrderErrorEvent::Operation AsterOrderErrorEvent::operation() const noexcept
{
    return m_operation;
}

const std::string& AsterOrderErrorEvent::orderRef() const noexcept
{
    return m_orderRef;
}

const AsterError& AsterOrderErrorEvent::error() const noexcept
{
    return m_error;
}

std::string_view AsterOrderErrorEvent::name() const noexcept
{
    return "AsterOrderErrorEvent";
}

std::string_view AsterOrderErrorEvent::source() const noexcept
{
    return "AsterTradeEngine";
}

std::string_view AsterOrderErrorEvent::description() const noexcept
{
    return "委托操作失败";
}

AsterEvent::Category AsterOrderErrorEvent::category() const noexcept
{
    return AsterEvent::Category::Trade;
}
