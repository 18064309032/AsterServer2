#include "asterstopevent.h"

std::string_view AsterStopEvent::name() const noexcept
{
    return "AsterStopEvent";
}

std::string_view AsterStopEvent::source() const noexcept
{
    return "AsterEventEngine";
}

std::string_view AsterStopEvent::description() const noexcept
{
    return "事件引擎正在停止";
}

AsterEvent::Category AsterStopEvent::category() const noexcept
{
    return AsterEvent::Category::System;
}
