#include "asterinvestorportfolioconfigevent.h"

AsterInvestorPortfolioConfigEvent::AsterInvestorPortfolioConfigEvent(
        const AsterTd::InvestorPortfMarginRatio* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::MarginRatio)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InvestorPortfMarginRatio>(*record);
    }
}

AsterInvestorPortfolioConfigEvent::AsterInvestorPortfolioConfigEvent(
        const AsterTd::InvestorPortfSetting* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::UsePortfolio)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InvestorPortfSetting>(*record);
    }
}

AsterInvestorPortfolioConfigEvent::Kind AsterInvestorPortfolioConfigEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::InvestorPortfMarginRatio* AsterInvestorPortfolioConfigEvent::investorPortfMarginRatio() const noexcept
{
    return std::get_if<AsterTd::InvestorPortfMarginRatio>(&m_record);
}

const AsterTd::InvestorPortfSetting* AsterInvestorPortfolioConfigEvent::investorPortfSetting() const noexcept
{
    return std::get_if<AsterTd::InvestorPortfSetting>(&m_record);
}

bool AsterInvestorPortfolioConfigEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterInvestorPortfolioConfigEvent::error() const noexcept
{
    return m_error;
}

int AsterInvestorPortfolioConfigEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterInvestorPortfolioConfigEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterInvestorPortfolioConfigEvent::name() const noexcept
{
    return "AsterInvestorPortfolioConfigEvent";
}

std::string_view AsterInvestorPortfolioConfigEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterInvestorPortfolioConfigEvent::description() const noexcept
{
    return "投资者组合保证金配置";
}

AsterEvent::Category AsterInvestorPortfolioConfigEvent::category() const noexcept
{
    return Category::Trade;
}
