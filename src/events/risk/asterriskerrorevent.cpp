#include "asterriskerrorevent.h"

AsterRiskErrorEvent::AsterRiskErrorEvent(const AsterError& error)
    : m_error(error)
{
}

const AsterError& AsterRiskErrorEvent::error() const noexcept
{
    return m_error;
}

std::string_view AsterRiskErrorEvent::name() const noexcept
{
    return "AsterRiskErrorEvent";
}

std::string_view AsterRiskErrorEvent::source() const noexcept
{
    return "AsterRiskEngine";
}

std::string_view AsterRiskErrorEvent::description() const noexcept
{
    return "风控发生错误";
}

AsterEvent::Category AsterRiskErrorEvent::category() const noexcept
{
    return AsterEvent::Category::Risk;
}
