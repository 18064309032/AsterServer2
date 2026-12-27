#include "astersecagentaccountmapevent.h"

AsterSecAgentAccountMapEvent::AsterSecAgentAccountMapEvent(
        const AsterTd::SecAgentACIDMap* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_accountMap(record ? *record : AsterTd::SecAgentACIDMap())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::SecAgentACIDMap& AsterSecAgentAccountMapEvent::accountMap() const noexcept
{
    return m_accountMap;
}

bool AsterSecAgentAccountMapEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterSecAgentAccountMapEvent::error() const noexcept
{
    return m_error;
}

int AsterSecAgentAccountMapEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterSecAgentAccountMapEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterSecAgentAccountMapEvent::name() const noexcept
{
    return "AsterSecAgentAccountMapEvent";
}

std::string_view AsterSecAgentAccountMapEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterSecAgentAccountMapEvent::description() const noexcept
{
    return "二级代理账户映射";
}

AsterEvent::Category AsterSecAgentAccountMapEvent::category() const noexcept
{
    return Category::Account;
}
