#include "asterindicatorerrorevent.h"

AsterIndicatorErrorEvent::AsterIndicatorErrorEvent(const std::string& indicatorId,
                                                   const std::string& instrumentCode,
                                                   const AsterInterval& interval,
                                                   const AsterError& error)
    : m_indicatorId(indicatorId)
    , m_instrumentCode(instrumentCode)
    , m_interval(interval)
    , m_error(error)
{
}

const std::string& AsterIndicatorErrorEvent::indicatorId() const noexcept
{
    return m_indicatorId;
}

const std::string& AsterIndicatorErrorEvent::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterInterval& AsterIndicatorErrorEvent::interval() const noexcept
{
    return m_interval;
}

const AsterError& AsterIndicatorErrorEvent::error() const noexcept
{
    return m_error;
}

std::string_view AsterIndicatorErrorEvent::name() const noexcept
{
    return "AsterIndicatorErrorEvent";
}

std::string_view AsterIndicatorErrorEvent::source() const noexcept
{
    return "AsterIndicatorEngine";
}

std::string_view AsterIndicatorErrorEvent::description() const noexcept
{
    return "指标发生错误";
}

AsterEvent::Category AsterIndicatorErrorEvent::category() const noexcept
{
    return AsterEvent::Category::Indicator;
}
