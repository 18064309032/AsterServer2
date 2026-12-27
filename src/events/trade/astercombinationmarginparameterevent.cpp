#include "astercombinationmarginparameterevent.h"

AsterCombinationMarginParameterEvent::AsterCombinationMarginParameterEvent(
        const AsterTd::CombInstrumentGuard* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Guard)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::CombInstrumentGuard>(*record);
    }
}

AsterCombinationMarginParameterEvent::AsterCombinationMarginParameterEvent(
        const AsterTd::CombPromotionParam* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Promotion)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::CombPromotionParam>(*record);
    }
}

AsterCombinationMarginParameterEvent::Kind AsterCombinationMarginParameterEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::CombInstrumentGuard* AsterCombinationMarginParameterEvent::combInstrumentGuard() const noexcept
{
    return std::get_if<AsterTd::CombInstrumentGuard>(&m_record);
}

const AsterTd::CombPromotionParam* AsterCombinationMarginParameterEvent::combPromotionParam() const noexcept
{
    return std::get_if<AsterTd::CombPromotionParam>(&m_record);
}

bool AsterCombinationMarginParameterEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterCombinationMarginParameterEvent::error() const noexcept
{
    return m_error;
}

int AsterCombinationMarginParameterEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterCombinationMarginParameterEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterCombinationMarginParameterEvent::name() const noexcept
{
    return "AsterCombinationMarginParameterEvent";
}

std::string_view AsterCombinationMarginParameterEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterCombinationMarginParameterEvent::description() const noexcept
{
    return "组合合约保证金参数";
}

AsterEvent::Category AsterCombinationMarginParameterEvent::category() const noexcept
{
    return Category::Trade;
}
