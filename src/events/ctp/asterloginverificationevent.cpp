#include "asterloginverificationevent.h"

AsterLoginVerificationEvent::AsterLoginVerificationEvent(
        const AsterTd::RspUserAuthMethod* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::AuthMethod)
    , m_record()
    , m_captchaAvailable(false)
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::RspUserAuthMethod>(*record);
    }
}

AsterLoginVerificationEvent::AsterLoginVerificationEvent(
        const AsterTd::RspGenUserCaptcha* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Captcha)
    , m_record()
    , m_captchaAvailable(record && !record->captchaInfo.empty())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterLoginVerificationEvent::AsterLoginVerificationEvent(
        const AsterTd::RspGenUserText* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::TextMessage)
    , m_record()
    , m_captchaAvailable(false)
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::RspGenUserText>(*record);
    }
}

AsterLoginVerificationEvent::Kind AsterLoginVerificationEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::RspUserAuthMethod* AsterLoginVerificationEvent::authMethod() const noexcept
{
    return std::get_if<AsterTd::RspUserAuthMethod>(&m_record);
}

bool AsterLoginVerificationEvent::captchaAvailable() const noexcept
{
    return m_captchaAvailable;
}

const AsterTd::RspGenUserText* AsterLoginVerificationEvent::textMessage() const noexcept
{
    return std::get_if<AsterTd::RspGenUserText>(&m_record);
}

bool AsterLoginVerificationEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterLoginVerificationEvent::error() const noexcept
{
    return m_error;
}

int AsterLoginVerificationEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterLoginVerificationEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterLoginVerificationEvent::name() const noexcept
{
    return "AsterLoginVerificationEvent";
}

std::string_view AsterLoginVerificationEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterLoginVerificationEvent::description() const noexcept
{
    return "登录验证";
}

AsterEvent::Category AsterLoginVerificationEvent::category() const noexcept
{
    return Category::Trade;
}
