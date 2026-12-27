#include "asterinvestorprodrcamsmarginevent.h"

AsterInvestorProdRcamsMarginEvent::AsterInvestorProdRcamsMarginEvent(
        const AsterTd::InvestorProdRCAMSMargin* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_investorProdRcamsMargin(record ? *record : AsterTd::InvestorProdRCAMSMargin())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::InvestorProdRCAMSMargin& AsterInvestorProdRcamsMarginEvent::investorProdRcamsMargin() const noexcept
{
    return m_investorProdRcamsMargin;
}

bool AsterInvestorProdRcamsMarginEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterInvestorProdRcamsMarginEvent::error() const noexcept
{
    return m_error;
}

int AsterInvestorProdRcamsMarginEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterInvestorProdRcamsMarginEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterInvestorProdRcamsMarginEvent::name() const noexcept
{
    return "AsterInvestorProdRcamsMarginEvent";
}

std::string_view AsterInvestorProdRcamsMarginEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterInvestorProdRcamsMarginEvent::description() const noexcept
{
    return "投资者品种RCAMS保证金";
}

AsterEvent::Category AsterInvestorProdRcamsMarginEvent::category() const noexcept
{
    return Category::Account;
}
