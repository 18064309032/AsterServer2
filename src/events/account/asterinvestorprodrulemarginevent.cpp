#include "asterinvestorprodrulemarginevent.h"

AsterInvestorProdRuleMarginEvent::AsterInvestorProdRuleMarginEvent(
        const AsterTd::InvestorProdRULEMargin* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_investorProdRuleMargin(record ? *record : AsterTd::InvestorProdRULEMargin())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::InvestorProdRULEMargin& AsterInvestorProdRuleMarginEvent::investorProdRuleMargin() const noexcept
{
    return m_investorProdRuleMargin;
}

bool AsterInvestorProdRuleMarginEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterInvestorProdRuleMarginEvent::error() const noexcept
{
    return m_error;
}

int AsterInvestorProdRuleMarginEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterInvestorProdRuleMarginEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterInvestorProdRuleMarginEvent::name() const noexcept
{
    return "AsterInvestorProdRuleMarginEvent";
}

std::string_view AsterInvestorProdRuleMarginEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterInvestorProdRuleMarginEvent::description() const noexcept
{
    return "投资者产品RULE保证金";
}

AsterEvent::Category AsterInvestorProdRuleMarginEvent::category() const noexcept
{
    return Category::Account;
}
