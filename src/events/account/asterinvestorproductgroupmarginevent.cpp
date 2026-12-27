#include "asterinvestorproductgroupmarginevent.h"

AsterInvestorProductGroupMarginEvent::AsterInvestorProductGroupMarginEvent(
        const AsterTd::InvestorProductGroupMargin* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_investorProductGroupMargin(record ? *record : AsterTd::InvestorProductGroupMargin())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::InvestorProductGroupMargin& AsterInvestorProductGroupMarginEvent::investorProductGroupMargin() const noexcept
{
    return m_investorProductGroupMargin;
}

bool AsterInvestorProductGroupMarginEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterInvestorProductGroupMarginEvent::error() const noexcept
{
    return m_error;
}

int AsterInvestorProductGroupMarginEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterInvestorProductGroupMarginEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterInvestorProductGroupMarginEvent::name() const noexcept
{
    return "AsterInvestorProductGroupMarginEvent";
}

std::string_view AsterInvestorProductGroupMarginEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterInvestorProductGroupMarginEvent::description() const noexcept
{
    return "投资者产品组保证金";
}

AsterEvent::Category AsterInvestorProductGroupMarginEvent::category() const noexcept
{
    return Category::Account;
}
