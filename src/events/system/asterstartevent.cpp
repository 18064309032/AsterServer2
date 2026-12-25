#include "asterstartevent.h"

std::string_view AsterStartEvent::name() const noexcept
{
    return "AsterStartEvent";
}

std::string_view AsterStartEvent::source() const noexcept
{
    return "AsterEventEngine";
}

std::string_view AsterStartEvent::description() const noexcept
{
    return "事件引擎已启动";
}

AsterEvent::Category AsterStartEvent::category() const noexcept
{
    return AsterEvent::Category::System;
}
