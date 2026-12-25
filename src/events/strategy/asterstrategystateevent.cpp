#include "asterstrategystateevent.h"

AsterStrategyStateEvent::AsterStrategyStateEvent(const std::string& strategyId,
                                                 const std::string& productCode,
                                                 State previousState,
                                                 State currentState)
    : m_strategyId(strategyId)
    , m_productCode(productCode)
    , m_previousState(previousState)
    , m_currentState(currentState)
{
}

const std::string& AsterStrategyStateEvent::strategyId() const noexcept
{
    return m_strategyId;
}

const std::string& AsterStrategyStateEvent::productCode() const noexcept
{
    return m_productCode;
}

AsterStrategyStateEvent::State AsterStrategyStateEvent::previousState() const noexcept
{
    return m_previousState;
}

AsterStrategyStateEvent::State AsterStrategyStateEvent::currentState() const noexcept
{
    return m_currentState;
}

std::string_view AsterStrategyStateEvent::name() const noexcept
{
    return "AsterStrategyStateEvent";
}

std::string_view AsterStrategyStateEvent::source() const noexcept
{
    return "AsterStrategyEngine";
}

std::string_view AsterStrategyStateEvent::description() const noexcept
{
    return "策略状态已改变";
}

AsterEvent::Category AsterStrategyStateEvent::category() const noexcept
{
    return AsterEvent::Category::Strategy;
}
