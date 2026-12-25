#include "asterstrategyerrorevent.h"

AsterStrategyErrorEvent::AsterStrategyErrorEvent(const std::string& strategyId,
                                                 const std::string& productCode,
                                                 const AsterError& error)
    : m_strategyId(strategyId)
    , m_productCode(productCode)
    , m_error(error)
{
}

const std::string& AsterStrategyErrorEvent::strategyId() const noexcept
{
    return m_strategyId;
}

const std::string& AsterStrategyErrorEvent::productCode() const noexcept
{
    return m_productCode;
}

const AsterError& AsterStrategyErrorEvent::error() const noexcept
{
    return m_error;
}

std::string_view AsterStrategyErrorEvent::name() const noexcept
{
    return "AsterStrategyErrorEvent";
}

std::string_view AsterStrategyErrorEvent::source() const noexcept
{
    return "AsterStrategyEngine";
}

std::string_view AsterStrategyErrorEvent::description() const noexcept
{
    return "策略发生错误";
}

AsterEvent::Category AsterStrategyErrorEvent::category() const noexcept
{
    return AsterEvent::Category::Strategy;
}
