#include "asterspmmmarginevent.h"

AsterSpmmMarginEvent::AsterSpmmMarginEvent(
        const AsterTd::InvestorCommoditySPMMMargin* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Commodity)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InvestorCommoditySPMMMargin>(*record);
    }
}

AsterSpmmMarginEvent::AsterSpmmMarginEvent(
        const AsterTd::InvestorCommodityGroupSPMMMargin* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::CommodityGroup)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InvestorCommodityGroupSPMMMargin>(*record);
    }
}

AsterSpmmMarginEvent::Kind AsterSpmmMarginEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::InvestorCommoditySPMMMargin* AsterSpmmMarginEvent::investorCommoditySpmmMargin() const noexcept
{
    return std::get_if<AsterTd::InvestorCommoditySPMMMargin>(&m_record);
}

const AsterTd::InvestorCommodityGroupSPMMMargin* AsterSpmmMarginEvent::investorCommodityGroupSpmmMargin() const noexcept
{
    return std::get_if<AsterTd::InvestorCommodityGroupSPMMMargin>(&m_record);
}

bool AsterSpmmMarginEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterSpmmMarginEvent::error() const noexcept
{
    return m_error;
}

int AsterSpmmMarginEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterSpmmMarginEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterSpmmMarginEvent::name() const noexcept
{
    return "AsterSpmmMarginEvent";
}

std::string_view AsterSpmmMarginEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterSpmmMarginEvent::description() const noexcept
{
    return "SPMM保证金";
}

AsterEvent::Category AsterSpmmMarginEvent::category() const noexcept
{
    return Category::Account;
}
