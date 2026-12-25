#include "asterindicatorevent.h"

AsterIndicatorEvent::AsterIndicatorEvent(const std::string& indicatorId,
                                         const std::string& instrumentCode,
                                         const AsterInterval& interval,
                                         std::uint64_t inputSequence,
                                         const AsterDateTime& inputTime,
                                         const std::map<std::string, double>& values)
    : m_indicatorId(indicatorId)
    , m_instrumentCode(instrumentCode)
    , m_interval(interval)
    , m_inputSequence(inputSequence)
    , m_inputTime(inputTime)
    , m_values(values)
{
}

const std::string& AsterIndicatorEvent::indicatorId() const noexcept
{
    return m_indicatorId;
}

const std::string& AsterIndicatorEvent::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

const AsterInterval& AsterIndicatorEvent::interval() const noexcept
{
    return m_interval;
}

std::uint64_t AsterIndicatorEvent::inputSequence() const noexcept
{
    return m_inputSequence;
}

const AsterDateTime& AsterIndicatorEvent::inputTime() const noexcept
{
    return m_inputTime;
}

const std::map<std::string, double>& AsterIndicatorEvent::values() const noexcept
{
    return m_values;
}

std::string_view AsterIndicatorEvent::name() const noexcept
{
    return "AsterIndicatorEvent";
}

std::string_view AsterIndicatorEvent::source() const noexcept
{
    return "AsterIndicatorEngine";
}

std::string_view AsterIndicatorEvent::description() const noexcept
{
    return "指标已更新";
}

AsterEvent::Category AsterIndicatorEvent::category() const noexcept
{
    return AsterEvent::Category::Indicator;
}
