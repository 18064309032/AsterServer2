#include "asteroptioninstrtradecostevent.h"

AsterOptionInstrTradeCostEvent::AsterOptionInstrTradeCostEvent(
        const AsterTd::OptionInstrTradeCost* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_optionInstrTradeCost(record ? *record : AsterTd::OptionInstrTradeCost())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::OptionInstrTradeCost& AsterOptionInstrTradeCostEvent::optionInstrTradeCost() const noexcept
{
    return m_optionInstrTradeCost;
}

bool AsterOptionInstrTradeCostEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterOptionInstrTradeCostEvent::error() const noexcept
{
    return m_error;
}

int AsterOptionInstrTradeCostEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterOptionInstrTradeCostEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterOptionInstrTradeCostEvent::name() const noexcept
{
    return "AsterOptionInstrTradeCostEvent";
}

std::string_view AsterOptionInstrTradeCostEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterOptionInstrTradeCostEvent::description() const noexcept
{
    return "期权交易成本";
}

AsterEvent::Category AsterOptionInstrTradeCostEvent::category() const noexcept
{
    return Category::Trade;
}
