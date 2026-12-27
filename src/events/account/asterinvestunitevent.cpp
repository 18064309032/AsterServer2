#include "asterinvestunitevent.h"

AsterInvestUnitEvent::AsterInvestUnitEvent(
        const AsterTd::InvestUnit* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_investUnit(record ? *record : AsterTd::InvestUnit())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::InvestUnit& AsterInvestUnitEvent::investUnit() const noexcept
{
    return m_investUnit;
}

bool AsterInvestUnitEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterInvestUnitEvent::error() const noexcept
{
    return m_error;
}

int AsterInvestUnitEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterInvestUnitEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterInvestUnitEvent::name() const noexcept
{
    return "AsterInvestUnitEvent";
}

std::string_view AsterInvestUnitEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterInvestUnitEvent::description() const noexcept
{
    return "投资单元";
}

AsterEvent::Category AsterInvestUnitEvent::category() const noexcept
{
    return Category::Account;
}
