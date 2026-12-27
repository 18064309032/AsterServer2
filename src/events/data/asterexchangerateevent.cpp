#include "asterexchangerateevent.h"

AsterExchangeRateEvent::AsterExchangeRateEvent(
        const AsterTd::ExchangeRate* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Currency)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ExchangeRate>(*record);
    }
}

AsterExchangeRateEvent::AsterExchangeRateEvent(
        const AsterTd::ProductExchRate* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Product)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::ProductExchRate>(*record);
    }
}

AsterExchangeRateEvent::Kind AsterExchangeRateEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::ExchangeRate* AsterExchangeRateEvent::exchangeRate() const noexcept
{
    return std::get_if<AsterTd::ExchangeRate>(&m_record);
}

const AsterTd::ProductExchRate* AsterExchangeRateEvent::productExchRate() const noexcept
{
    return std::get_if<AsterTd::ProductExchRate>(&m_record);
}

bool AsterExchangeRateEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterExchangeRateEvent::error() const noexcept
{
    return m_error;
}

int AsterExchangeRateEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterExchangeRateEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterExchangeRateEvent::name() const noexcept
{
    return "AsterExchangeRateEvent";
}

std::string_view AsterExchangeRateEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterExchangeRateEvent::description() const noexcept
{
    return "汇率";
}

AsterEvent::Category AsterExchangeRateEvent::category() const noexcept
{
    return Category::Data;
}
