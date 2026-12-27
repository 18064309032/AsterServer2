#include "astertradingnoticeevent.h"

AsterTradingNoticeEvent::AsterTradingNoticeEvent(
        const AsterTd::Notice* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::ClientNotice)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::Notice>(*record);
    }
}

AsterTradingNoticeEvent::AsterTradingNoticeEvent(const AsterTd::Bulletin* record)
    : m_kind(Kind::Bulletin)
    , m_record()
    , m_error()
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::Bulletin>(*record);
    }
}

AsterTradingNoticeEvent::AsterTradingNoticeEvent(const AsterTd::TradingNoticeInfo* record)
    : m_kind(Kind::Realtime)
    , m_record()
    , m_error()
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::TradingNoticeInfo>(*record);
    }
}

AsterTradingNoticeEvent::AsterTradingNoticeEvent(
        const AsterTd::TradingNotice* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Query)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::TradingNotice>(*record);
    }
}

AsterTradingNoticeEvent::Kind AsterTradingNoticeEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::Notice* AsterTradingNoticeEvent::notice() const noexcept
{
    return std::get_if<AsterTd::Notice>(&m_record);
}

const AsterTd::Bulletin* AsterTradingNoticeEvent::bulletin() const noexcept
{
    return std::get_if<AsterTd::Bulletin>(&m_record);
}

const AsterTd::TradingNoticeInfo* AsterTradingNoticeEvent::tradingNoticeInfo() const noexcept
{
    return std::get_if<AsterTd::TradingNoticeInfo>(&m_record);
}

const AsterTd::TradingNotice* AsterTradingNoticeEvent::tradingNotice() const noexcept
{
    return std::get_if<AsterTd::TradingNotice>(&m_record);
}

bool AsterTradingNoticeEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterTradingNoticeEvent::error() const noexcept
{
    return m_error;
}

bool AsterTradingNoticeEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterTradingNoticeEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterTradingNoticeEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterTradingNoticeEvent::name() const noexcept
{
    return "AsterTradingNoticeEvent";
}

std::string_view AsterTradingNoticeEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterTradingNoticeEvent::description() const noexcept
{
    return "交易通知";
}

AsterEvent::Category AsterTradingNoticeEvent::category() const noexcept
{
    return Category::Trade;
}
