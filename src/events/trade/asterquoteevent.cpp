#include "asterquoteevent.h"

AsterQuoteEvent::AsterQuoteEvent(
        const AsterTd::InputQuote* record,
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
        m_record.emplace<AsterTd::InputQuote>(*record);
    }
}

AsterQuoteEvent::AsterQuoteEvent(
        const AsterTd::InputQuoteAction* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::ActionResponse)
    , m_record()
    , m_error(error)
    , m_hasRequestId(true)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputQuoteAction>(*record);
    }
}

AsterQuoteEvent::AsterQuoteEvent(
        const AsterTd::Quote* record,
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
        m_record.emplace<AsterTd::Quote>(*record);
    }
}

AsterQuoteEvent::AsterQuoteEvent(const AsterTd::Quote* record)
    : m_kind(Kind::Realtime)
    , m_record()
    , m_error()
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::Quote>(*record);
    }
}

AsterQuoteEvent::AsterQuoteEvent(const AsterTd::InputQuote* record, const AsterError& error)
    : m_kind(Kind::InsertError)
    , m_record()
    , m_error(error)
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::InputQuote>(*record);
    }
}

AsterQuoteEvent::AsterQuoteEvent(const AsterTd::QuoteAction* record, const AsterError& error)
    : m_kind(Kind::ActionError)
    , m_record()
    , m_error(error)
    , m_hasRequestId(record != nullptr)
    , m_requestId(record ? record->requestId : 0)
    , m_isLast(false)
{
    if (record)
    {
        m_record.emplace<AsterTd::QuoteAction>(*record);
    }
}

AsterQuoteEvent::Kind AsterQuoteEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::InputQuote* AsterQuoteEvent::inputQuote() const noexcept
{
    return std::get_if<AsterTd::InputQuote>(&m_record);
}

const AsterTd::InputQuoteAction* AsterQuoteEvent::inputQuoteAction() const noexcept
{
    return std::get_if<AsterTd::InputQuoteAction>(&m_record);
}

const AsterTd::Quote* AsterQuoteEvent::quote() const noexcept
{
    return std::get_if<AsterTd::Quote>(&m_record);
}

const AsterTd::QuoteAction* AsterQuoteEvent::quoteAction() const noexcept
{
    return std::get_if<AsterTd::QuoteAction>(&m_record);
}

bool AsterQuoteEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterQuoteEvent::error() const noexcept
{
    return m_error;
}

bool AsterQuoteEvent::hasRequestId() const noexcept
{
    return m_hasRequestId;
}

int AsterQuoteEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterQuoteEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterQuoteEvent::name() const noexcept
{
    return "AsterQuoteEvent";
}

std::string_view AsterQuoteEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterQuoteEvent::description() const noexcept
{
    return "报价";
}

AsterEvent::Category AsterQuoteEvent::category() const noexcept
{
    return Category::Trade;
}
