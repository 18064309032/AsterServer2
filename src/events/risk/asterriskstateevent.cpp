#include "asterriskstateevent.h"

AsterRiskStateEvent::AsterRiskStateEvent(State previousState, State currentState)
    : m_previousState(previousState)
    , m_currentState(currentState)
{
}

AsterRiskStateEvent::State AsterRiskStateEvent::previousState() const noexcept
{
    return m_previousState;
}

AsterRiskStateEvent::State AsterRiskStateEvent::currentState() const noexcept
{
    return m_currentState;
}

std::string_view AsterRiskStateEvent::name() const noexcept
{
    return "AsterRiskStateEvent";
}

std::string_view AsterRiskStateEvent::source() const noexcept
{
    return "AsterRiskEngine";
}

std::string_view AsterRiskStateEvent::description() const noexcept
{
    return "风控状态已改变";
}

AsterEvent::Category AsterRiskStateEvent::category() const noexcept
{
    return AsterEvent::Category::Risk;
}
