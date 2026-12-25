#include "asterdatastateevent.h"

AsterDataStateEvent::AsterDataStateEvent(State previousState, State currentState)
    : m_previousState(previousState)
    , m_currentState(currentState)
{
}

AsterDataStateEvent::State AsterDataStateEvent::previousState() const noexcept
{
    return m_previousState;
}

AsterDataStateEvent::State AsterDataStateEvent::currentState() const noexcept
{
    return m_currentState;
}

std::string_view AsterDataStateEvent::name() const noexcept
{
    return "AsterDataStateEvent";
}

std::string_view AsterDataStateEvent::source() const noexcept
{
    return "AsterDataEngine";
}

std::string_view AsterDataStateEvent::description() const noexcept
{
    return "数据引擎状态已改变";
}

AsterEvent::Category AsterDataStateEvent::category() const noexcept
{
    return AsterEvent::Category::Data;
}
