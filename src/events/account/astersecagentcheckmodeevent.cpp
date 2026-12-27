#include "astersecagentcheckmodeevent.h"

AsterSecAgentCheckModeEvent::AsterSecAgentCheckModeEvent(
        const AsterTd::SecAgentCheckMode* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_secAgentCheckMode(record ? *record : AsterTd::SecAgentCheckMode())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::SecAgentCheckMode& AsterSecAgentCheckModeEvent::secAgentCheckMode() const noexcept
{
    return m_secAgentCheckMode;
}

bool AsterSecAgentCheckModeEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterSecAgentCheckModeEvent::error() const noexcept
{
    return m_error;
}

int AsterSecAgentCheckModeEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterSecAgentCheckModeEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterSecAgentCheckModeEvent::name() const noexcept
{
    return "AsterSecAgentCheckModeEvent";
}

std::string_view AsterSecAgentCheckModeEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterSecAgentCheckModeEvent::description() const noexcept
{
    return "二级代理资金校验模式";
}

AsterEvent::Category AsterSecAgentCheckModeEvent::category() const noexcept
{
    return Category::Account;
}
