#include "astersecagenttradeinfoevent.h"

AsterSecAgentTradeInfoEvent::AsterSecAgentTradeInfoEvent(
        const AsterTd::SecAgentTradeInfo* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_secAgentTradeInfo(record ? *record : AsterTd::SecAgentTradeInfo())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::SecAgentTradeInfo& AsterSecAgentTradeInfoEvent::secAgentTradeInfo() const noexcept
{
    return m_secAgentTradeInfo;
}

bool AsterSecAgentTradeInfoEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterSecAgentTradeInfoEvent::error() const noexcept
{
    return m_error;
}

int AsterSecAgentTradeInfoEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterSecAgentTradeInfoEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterSecAgentTradeInfoEvent::name() const noexcept
{
    return "AsterSecAgentTradeInfoEvent";
}

std::string_view AsterSecAgentTradeInfoEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterSecAgentTradeInfoEvent::description() const noexcept
{
    return "二级代理交易信息";
}

AsterEvent::Category AsterSecAgentTradeInfoEvent::category() const noexcept
{
    return Category::Account;
}
