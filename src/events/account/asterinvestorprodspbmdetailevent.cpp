#include "asterinvestorprodspbmdetailevent.h"

AsterInvestorProdSpbmDetailEvent::AsterInvestorProdSpbmDetailEvent(
        const AsterTd::InvestorProdSPBMDetail* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_investorProdSpbmDetail(record ? *record : AsterTd::InvestorProdSPBMDetail())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::InvestorProdSPBMDetail& AsterInvestorProdSpbmDetailEvent::investorProdSpbmDetail() const noexcept
{
    return m_investorProdSpbmDetail;
}

bool AsterInvestorProdSpbmDetailEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterInvestorProdSpbmDetailEvent::error() const noexcept
{
    return m_error;
}

int AsterInvestorProdSpbmDetailEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterInvestorProdSpbmDetailEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterInvestorProdSpbmDetailEvent::name() const noexcept
{
    return "AsterInvestorProdSpbmDetailEvent";
}

std::string_view AsterInvestorProdSpbmDetailEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterInvestorProdSpbmDetailEvent::description() const noexcept
{
    return "投资者产品SPBM明细";
}

AsterEvent::Category AsterInvestorProdSpbmDetailEvent::category() const noexcept
{
    return Category::Account;
}
