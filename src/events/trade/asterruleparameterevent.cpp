#include "asterruleparameterevent.h"

AsterRuleParameterEvent::AsterRuleParameterEvent(
        const AsterTd::RULEInstrParameter* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Instrument)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::RULEInstrParameter>(*record);
    }
}

AsterRuleParameterEvent::AsterRuleParameterEvent(
        const AsterTd::RULEIntraParameter* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Intra)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::RULEIntraParameter>(*record);
    }
}

AsterRuleParameterEvent::AsterRuleParameterEvent(
        const AsterTd::RULEInterParameter* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Inter)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::RULEInterParameter>(*record);
    }
}

AsterRuleParameterEvent::Kind AsterRuleParameterEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::RULEInstrParameter* AsterRuleParameterEvent::ruleInstrParameter() const noexcept
{
    return std::get_if<AsterTd::RULEInstrParameter>(&m_record);
}

const AsterTd::RULEIntraParameter* AsterRuleParameterEvent::ruleIntraParameter() const noexcept
{
    return std::get_if<AsterTd::RULEIntraParameter>(&m_record);
}

const AsterTd::RULEInterParameter* AsterRuleParameterEvent::ruleInterParameter() const noexcept
{
    return std::get_if<AsterTd::RULEInterParameter>(&m_record);
}

bool AsterRuleParameterEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterRuleParameterEvent::error() const noexcept
{
    return m_error;
}

int AsterRuleParameterEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterRuleParameterEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterRuleParameterEvent::name() const noexcept
{
    return "AsterRuleParameterEvent";
}

std::string_view AsterRuleParameterEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterRuleParameterEvent::description() const noexcept
{
    return "RULE参数";
}

AsterEvent::Category AsterRuleParameterEvent::category() const noexcept
{
    return Category::Trade;
}
