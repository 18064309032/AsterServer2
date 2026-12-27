#include "asterheartbeatwarningevent.h"

AsterHeartbeatWarningEvent::AsterHeartbeatWarningEvent(int elapsedSeconds)
    : m_elapsedSeconds(elapsedSeconds)
{
}

int AsterHeartbeatWarningEvent::elapsedSeconds() const noexcept
{
    return m_elapsedSeconds;
}

std::string_view AsterHeartbeatWarningEvent::name() const noexcept
{
    return "AsterHeartbeatWarningEvent";
}

std::string_view AsterHeartbeatWarningEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterHeartbeatWarningEvent::description() const noexcept
{
    return "交易前置心跳告警";
}

AsterEvent::Category AsterHeartbeatWarningEvent::category() const noexcept
{
    return Category::Trade;
}
