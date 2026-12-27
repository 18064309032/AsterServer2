#include "asterforquoteevent.h"

AsterForQuoteEvent::AsterForQuoteEvent(
        const AsterTd::InputForQuote* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::InsertResponse)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputForQuote>(*record);
    }
}

AsterForQuoteEvent::AsterForQuoteEvent(
        const AsterTd::ForQuote* record,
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
        m_record.emplace<AsterTd::ForQuote>(*record);
    }
}

AsterForQuoteEvent::AsterForQuoteEvent(const AsterTd::InputForQuote* record, const AsterError& error)
    : m_kind(Kind::InsertError)
    , m_record()
    , m_error(error)
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputForQuote>(*record);
    }
}

AsterForQuoteEvent::AsterForQuoteEvent(const AsterTd::ForQuoteRsp* record)
    : m_kind(Kind::Inquiry)
    , m_record()
    , m_error()
    , m_hasRequestId(false)
    , m_requestId(0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::ForQuoteRsp>(*record);
    }
}

AsterForQuoteEvent::Kind AsterForQuoteEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::InputForQuote* AsterForQuoteEvent::inputForQuote() const noexcept
{
    return std::get_if<AsterTd::InputForQuote>(&m_record);
}

const AsterTd::ForQuote* AsterForQuoteEvent::forQuote() const noexcept
{
    return std::get_if<AsterTd::ForQuote>(&m_record);
}

const AsterTd::ForQuoteRsp* AsterForQuoteEvent::forQuoteRsp() const noexcept
{
    return std::get_if<AsterTd::ForQuoteRsp>(&m_record);
}

bool AsterForQuoteEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterForQuoteEvent::error() const noexcept
{
    return m_error;
}

bool AsterForQuoteEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterForQuoteEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterForQuoteEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterForQuoteEvent::name() const noexcept
{
    return "AsterForQuoteEvent";
}

std::string_view AsterForQuoteEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterForQuoteEvent::description() const noexcept
{
    return "询价";
}

AsterEvent::Category AsterForQuoteEvent::category() const noexcept
{
    return Category::Trade;
}
