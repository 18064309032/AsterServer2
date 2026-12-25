#include "asterindicatorstateevent.h"

AsterIndicatorStateEvent::AsterIndicatorStateEvent(const std::string& indicatorId,
                                                   const std::string& instrumentCode,
                                                   const AsterInterval& interval,
                                                   State previousState,
                                                   State currentState)
    : m_indicatorId(indicatorId)
    , m_instrumentCode(instrumentCode)
    , m_interval(interval)
    , m_previousState(previousState)
    , m_currentState(currentState)
{
}

const std::string& AsterIndicatorStateEvent::indicatorId() const noexcept
{
    return m_indicatorId;
}

const std::string& AsterIndicatorStateEvent::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterInterval& AsterIndicatorStateEvent::interval() const noexcept
{
    return m_interval;
}

AsterIndicatorStateEvent::State AsterIndicatorStateEvent::previousState() const noexcept
{
    return m_previousState;
}

AsterIndicatorStateEvent::State AsterIndicatorStateEvent::currentState() const noexcept
{
    return m_currentState;
}

std::string_view AsterIndicatorStateEvent::name() const noexcept
{
    return "AsterIndicatorStateEvent";
}

std::string_view AsterIndicatorStateEvent::source() const noexcept
{
    return "AsterIndicatorEngine";
}

std::string_view AsterIndicatorStateEvent::description() const noexcept
{
    return "指标状态已改变";
}

AsterEvent::Category AsterIndicatorStateEvent::category() const noexcept
{
    return AsterEvent::Category::Indicator;
}
