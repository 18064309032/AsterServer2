#include "asterordererrorevent.h"

AsterOrderErrorEvent::AsterOrderErrorEvent(
        std::uint64_t requestId,
        Operation operation,
        const std::string& orderRef,
        const AsterError& error)
    : m_hasBusinessRequestId(true)
    , m_requestId(requestId)
    , m_hasCtpRequestId(false)
    , m_ctpRequestId(0)
    , m_operation(operation)
    , m_orderRef(orderRef)
    , m_error(error)
    , m_report()
{
}

AsterOrderErrorEvent::AsterOrderErrorEvent(
        const AsterOrderRequest& request,
        int ctpRequestId,
        const AsterError& error)
    : m_hasBusinessRequestId(false)
    , m_requestId(0)
    , m_hasCtpRequestId(true)
    , m_ctpRequestId(ctpRequestId)
    , m_operation(Operation::Insert)
    , m_orderRef(request.orderRef())
    , m_error(error)
    , m_report(request)
{
}

AsterOrderErrorEvent::AsterOrderErrorEvent(const AsterOrderActionReport& action, const AsterError& error)
    : m_hasBusinessRequestId(false)
    , m_requestId(0)
    , m_hasCtpRequestId(true)
    , m_ctpRequestId(action.requestId())
    , m_operation(Operation::Unknown)
    , m_orderRef(action.action().orderRef())
    , m_error(error)
    , m_report(action)
{
    if (action.action().isCancel())
    {
        m_operation = Operation::Cancel;
    }
    else if (action.action().isModify())
    {
        m_operation = Operation::Modify;
    }
}

AsterOrderErrorEvent::AsterOrderErrorEvent(const AsterTd::ErrorConditionalOrder& order)
    : m_hasBusinessRequestId(false)
    , m_requestId(0)
    , m_hasCtpRequestId(true)
    , m_ctpRequestId(order.requestId)
    , m_operation(Operation::Conditional)
    , m_orderRef(order.orderRef)
    , m_error(order.errorId, order.errorMsg)
    , m_report(order)
{
}

AsterOrderErrorEvent::AsterOrderErrorEvent(const AsterTd::BatchOrderAction& batch, const AsterError& error)
    : m_hasBusinessRequestId(false)
    , m_requestId(0)
    , m_hasCtpRequestId(true)
    , m_ctpRequestId(batch.requestId)
    , m_operation(Operation::Batch)
    , m_orderRef()
    , m_error(error)
    , m_report(batch)
{
}

AsterOrderErrorEvent::AsterOrderErrorEvent(Operation operation, const AsterError& error)
    : m_hasBusinessRequestId(false)
    , m_requestId(0)
    , m_hasCtpRequestId(false)
    , m_ctpRequestId(0)
    , m_operation(operation)
    , m_orderRef()
    , m_error(error)
    , m_report()
{
}

bool AsterOrderErrorEvent::hasBusinessRequestId() const noexcept
{
    return m_hasBusinessRequestId;
}

std::uint64_t AsterOrderErrorEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterOrderErrorEvent::hasCtpRequestId() const noexcept
{
    return m_hasCtpRequestId;
}

int AsterOrderErrorEvent::ctpRequestId() const noexcept
{
    return m_ctpRequestId;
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

const AsterOrderRequest* AsterOrderErrorEvent::insertRequest() const noexcept
{
    return std::get_if<AsterOrderRequest>(&m_report);
}

const AsterOrderActionReport* AsterOrderErrorEvent::actionReport() const noexcept
{
    return std::get_if<AsterOrderActionReport>(&m_report);
}

const AsterTd::ErrorConditionalOrder* AsterOrderErrorEvent::conditionalOrder() const noexcept
{
    return std::get_if<AsterTd::ErrorConditionalOrder>(&m_report);
}

const AsterTd::BatchOrderAction* AsterOrderErrorEvent::batchAction() const noexcept
{
    return std::get_if<AsterTd::BatchOrderAction>(&m_report);
}

std::string_view AsterOrderErrorEvent::name() const noexcept
{
    return "AsterOrderErrorEvent";
}

std::string_view AsterOrderErrorEvent::source() const noexcept
{
    return m_hasBusinessRequestId ? "AsterTradeEngine" : "AsterTdApi";
}

std::string_view AsterOrderErrorEvent::description() const noexcept
{
    return "委托操作失败";
}

AsterEvent::Category AsterOrderErrorEvent::category() const noexcept
{
    return Category::Trade;
}
