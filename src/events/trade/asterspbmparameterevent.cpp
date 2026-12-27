#include "asterspbmparameterevent.h"

AsterSpbmParameterEvent::AsterSpbmParameterEvent(
        const AsterTd::SPBMFutureParameter* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Future)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::SPBMFutureParameter>(*record);
    }
}

AsterSpbmParameterEvent::AsterSpbmParameterEvent(
        const AsterTd::SPBMOptionParameter* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Option)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::SPBMOptionParameter>(*record);
    }
}

AsterSpbmParameterEvent::AsterSpbmParameterEvent(
        const AsterTd::SPBMIntraParameter* record,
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
        m_record.emplace<AsterTd::SPBMIntraParameter>(*record);
    }
}

AsterSpbmParameterEvent::AsterSpbmParameterEvent(
        const AsterTd::SPBMInterParameter* record,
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
        m_record.emplace<AsterTd::SPBMInterParameter>(*record);
    }
}

AsterSpbmParameterEvent::AsterSpbmParameterEvent(
        const AsterTd::SPBMAddOnInterParameter* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::AdditionalInter)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::SPBMAddOnInterParameter>(*record);
    }
}

AsterSpbmParameterEvent::Kind AsterSpbmParameterEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::SPBMFutureParameter* AsterSpbmParameterEvent::spbmFutureParameter() const noexcept
{
    return std::get_if<AsterTd::SPBMFutureParameter>(&m_record);
}

const AsterTd::SPBMOptionParameter* AsterSpbmParameterEvent::spbmOptionParameter() const noexcept
{
    return std::get_if<AsterTd::SPBMOptionParameter>(&m_record);
}

const AsterTd::SPBMIntraParameter* AsterSpbmParameterEvent::spbmIntraParameter() const noexcept
{
    return std::get_if<AsterTd::SPBMIntraParameter>(&m_record);
}

const AsterTd::SPBMInterParameter* AsterSpbmParameterEvent::spbmInterParameter() const noexcept
{
    return std::get_if<AsterTd::SPBMInterParameter>(&m_record);
}

const AsterTd::SPBMAddOnInterParameter* AsterSpbmParameterEvent::spbmAddOnInterParameter() const noexcept
{
    return std::get_if<AsterTd::SPBMAddOnInterParameter>(&m_record);
}

bool AsterSpbmParameterEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterSpbmParameterEvent::error() const noexcept
{
    return m_error;
}

int AsterSpbmParameterEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterSpbmParameterEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterSpbmParameterEvent::name() const noexcept
{
    return "AsterSpbmParameterEvent";
}

std::string_view AsterSpbmParameterEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterSpbmParameterEvent::description() const noexcept
{
    return "SPBM参数";
}

AsterEvent::Category AsterSpbmParameterEvent::category() const noexcept
{
    return Category::Trade;
}
