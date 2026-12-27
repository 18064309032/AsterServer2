#include "asterrcamsparameterevent.h"

AsterRcamsParameterEvent::AsterRcamsParameterEvent(
        const AsterTd::RCAMSInstrParameter* record,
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
        m_record.emplace<AsterTd::RCAMSInstrParameter>(*record);
    }
}

AsterRcamsParameterEvent::AsterRcamsParameterEvent(
        const AsterTd::RCAMSIntraParameter* record,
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
        m_record.emplace<AsterTd::RCAMSIntraParameter>(*record);
    }
}

AsterRcamsParameterEvent::AsterRcamsParameterEvent(
        const AsterTd::RCAMSInterParameter* record,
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
        m_record.emplace<AsterTd::RCAMSInterParameter>(*record);
    }
}

AsterRcamsParameterEvent::AsterRcamsParameterEvent(
        const AsterTd::RCAMSShortOptAdjustParam* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::ShortOptionAdjustment)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::RCAMSShortOptAdjustParam>(*record);
    }
}

AsterRcamsParameterEvent::Kind AsterRcamsParameterEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::RCAMSInstrParameter* AsterRcamsParameterEvent::rcamsInstrParameter() const noexcept
{
    return std::get_if<AsterTd::RCAMSInstrParameter>(&m_record);
}

const AsterTd::RCAMSIntraParameter* AsterRcamsParameterEvent::rcamsIntraParameter() const noexcept
{
    return std::get_if<AsterTd::RCAMSIntraParameter>(&m_record);
}

const AsterTd::RCAMSInterParameter* AsterRcamsParameterEvent::rcamsInterParameter() const noexcept
{
    return std::get_if<AsterTd::RCAMSInterParameter>(&m_record);
}

const AsterTd::RCAMSShortOptAdjustParam* AsterRcamsParameterEvent::rcamsShortOptAdjustParam() const noexcept
{
    return std::get_if<AsterTd::RCAMSShortOptAdjustParam>(&m_record);
}

bool AsterRcamsParameterEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterRcamsParameterEvent::error() const noexcept
{
    return m_error;
}

int AsterRcamsParameterEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterRcamsParameterEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterRcamsParameterEvent::name() const noexcept
{
    return "AsterRcamsParameterEvent";
}

std::string_view AsterRcamsParameterEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterRcamsParameterEvent::description() const noexcept
{
    return "RCAMS参数";
}

AsterEvent::Category AsterRcamsParameterEvent::category() const noexcept
{
    return Category::Trade;
}
