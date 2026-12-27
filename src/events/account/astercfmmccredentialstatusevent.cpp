#include "astercfmmccredentialstatusevent.h"

AsterCfmmcCredentialStatusEvent::AsterCfmmcCredentialStatusEvent(
        const AsterTd::CFMMCTradingAccountKey* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::KeyQuery)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::CFMMCTradingAccountKey>(*record);
    }
}

AsterCfmmcCredentialStatusEvent::AsterCfmmcCredentialStatusEvent(const AsterTd::CFMMCTradingAccountToken* record)
    : m_kind(Kind::TokenReport)
    , m_record()
    , m_error()
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::CFMMCTradingAccountToken>(*record);
    }
}

AsterCfmmcCredentialStatusEvent::AsterCfmmcCredentialStatusEvent(
        const AsterTd::QueryCFMMCTradingAccountToken* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::TokenResponse)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::QueryCFMMCTradingAccountToken>(*record);
    }
}

AsterCfmmcCredentialStatusEvent::Kind AsterCfmmcCredentialStatusEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::CFMMCTradingAccountKey* AsterCfmmcCredentialStatusEvent::keyStatus() const noexcept
{
    return std::get_if<AsterTd::CFMMCTradingAccountKey>(&m_record);
}

const AsterTd::CFMMCTradingAccountToken* AsterCfmmcCredentialStatusEvent::tokenStatus() const noexcept
{
    return std::get_if<AsterTd::CFMMCTradingAccountToken>(&m_record);
}

const AsterTd::QueryCFMMCTradingAccountToken* AsterCfmmcCredentialStatusEvent::tokenRequest() const noexcept
{
    return std::get_if<AsterTd::QueryCFMMCTradingAccountToken>(&m_record);
}

bool AsterCfmmcCredentialStatusEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterCfmmcCredentialStatusEvent::error() const noexcept
{
    return m_error;
}

bool AsterCfmmcCredentialStatusEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterCfmmcCredentialStatusEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterCfmmcCredentialStatusEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterCfmmcCredentialStatusEvent::name() const noexcept
{
    return "AsterCfmmcCredentialStatusEvent";
}

std::string_view AsterCfmmcCredentialStatusEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterCfmmcCredentialStatusEvent::description() const noexcept
{
    return "监控中心凭据状态";
}

AsterEvent::Category AsterCfmmcCredentialStatusEvent::category() const noexcept
{
    return Category::Account;
}
