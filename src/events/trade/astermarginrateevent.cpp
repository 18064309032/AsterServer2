#include "astermarginrateevent.h"

AsterMarginRateEvent::AsterMarginRateEvent(
        const AsterTd::InstrumentMarginRate* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Investor)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InstrumentMarginRate>(*record);
    }
}

AsterMarginRateEvent::AsterMarginRateEvent(
        const AsterTd::ExchangeMarginRate* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Exchange)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ExchangeMarginRate>(*record);
    }
}

AsterMarginRateEvent::AsterMarginRateEvent(
        const AsterTd::ExchangeMarginRateAdjust* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::ExchangeAdjustment)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ExchangeMarginRateAdjust>(*record);
    }
}

AsterMarginRateEvent::Kind AsterMarginRateEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::InstrumentMarginRate* AsterMarginRateEvent::instrumentMarginRate() const noexcept
{
    return std::get_if<AsterTd::InstrumentMarginRate>(&m_record);
}

const AsterTd::ExchangeMarginRate* AsterMarginRateEvent::exchangeMarginRate() const noexcept
{
    return std::get_if<AsterTd::ExchangeMarginRate>(&m_record);
}

const AsterTd::ExchangeMarginRateAdjust* AsterMarginRateEvent::exchangeMarginRateAdjust() const noexcept
{
    return std::get_if<AsterTd::ExchangeMarginRateAdjust>(&m_record);
}

bool AsterMarginRateEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterMarginRateEvent::error() const noexcept
{
    return m_error;
}

int AsterMarginRateEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterMarginRateEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterMarginRateEvent::name() const noexcept
{
    return "AsterMarginRateEvent";
}

std::string_view AsterMarginRateEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterMarginRateEvent::description() const noexcept
{
    return "保证金率";
}

AsterEvent::Category AsterMarginRateEvent::category() const noexcept
{
    return Category::Trade;
}
