#include "asterdataerrorevent.h"

AsterDataErrorEvent::AsterDataErrorEvent(const AsterError& error)
    : m_error(error)
{
}

const AsterError& AsterDataErrorEvent::error() const noexcept
{
    return m_error;
}

std::string_view AsterDataErrorEvent::name() const noexcept
{
    return "AsterDataErrorEvent";
}

std::string_view AsterDataErrorEvent::source() const noexcept
{
    return "AsterDataEngine";
}

std::string_view AsterDataErrorEvent::description() const noexcept
{
    return "数据引擎发生错误";
}

AsterEvent::Category AsterDataErrorEvent::category() const noexcept
{
    return AsterEvent::Category::Data;
}
