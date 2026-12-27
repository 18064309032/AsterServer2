#include "asterspbmportfolioevent.h"

AsterSpbmPortfolioEvent::AsterSpbmPortfolioEvent(
        const AsterTd::SPBMPortfDefinition* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Definition)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::SPBMPortfDefinition>(*record);
    }
}

AsterSpbmPortfolioEvent::AsterSpbmPortfolioEvent(
        const AsterTd::SPBMInvestorPortfDef* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::InvestorSelection)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::SPBMInvestorPortfDef>(*record);
    }
}

AsterSpbmPortfolioEvent::Kind AsterSpbmPortfolioEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::SPBMPortfDefinition* AsterSpbmPortfolioEvent::spbmPortfDefinition() const noexcept
{
    return std::get_if<AsterTd::SPBMPortfDefinition>(&m_record);
}

const AsterTd::SPBMInvestorPortfDef* AsterSpbmPortfolioEvent::spbmInvestorPortfDef() const noexcept
{
    return std::get_if<AsterTd::SPBMInvestorPortfDef>(&m_record);
}

bool AsterSpbmPortfolioEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterSpbmPortfolioEvent::error() const noexcept
{
    return m_error;
}

int AsterSpbmPortfolioEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterSpbmPortfolioEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterSpbmPortfolioEvent::name() const noexcept
{
    return "AsterSpbmPortfolioEvent";
}

std::string_view AsterSpbmPortfolioEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterSpbmPortfolioEvent::description() const noexcept
{
    return "SPBM组合定义与选择";
}

AsterEvent::Category AsterSpbmPortfolioEvent::category() const noexcept
{
    return Category::Trade;
}
