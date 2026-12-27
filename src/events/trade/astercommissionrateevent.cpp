#include "astercommissionrateevent.h"

AsterCommissionRateEvent::AsterCommissionRateEvent(
        const AsterTd::InstrumentCommissionRate* record,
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
        m_record.emplace<AsterTd::InstrumentCommissionRate>(*record);
    }
}

AsterCommissionRateEvent::AsterCommissionRateEvent(
        const AsterTd::MMInstrumentCommissionRate* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::MarketMakerInstrument)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::MMInstrumentCommissionRate>(*record);
    }
}

AsterCommissionRateEvent::AsterCommissionRateEvent(
        const AsterTd::MMOptionInstrCommRate* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::MarketMakerOption)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::MMOptionInstrCommRate>(*record);
    }
}

AsterCommissionRateEvent::AsterCommissionRateEvent(
        const AsterTd::InstrumentOrderCommRate* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::OrderAction)
    , m_record()
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_record.emplace<AsterTd::InstrumentOrderCommRate>(*record);
    }
}

AsterCommissionRateEvent::AsterCommissionRateEvent(
        const AsterTd::OptionInstrCommRate* record,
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
        m_record.emplace<AsterTd::OptionInstrCommRate>(*record);
    }
}

AsterCommissionRateEvent::Kind AsterCommissionRateEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::InstrumentCommissionRate* AsterCommissionRateEvent::instrumentCommissionRate() const noexcept
{
    return std::get_if<AsterTd::InstrumentCommissionRate>(&m_record);
}

const AsterTd::MMInstrumentCommissionRate* AsterCommissionRateEvent::marketMakerInstrumentRate() const noexcept
{
    return std::get_if<AsterTd::MMInstrumentCommissionRate>(&m_record);
}

const AsterTd::MMOptionInstrCommRate* AsterCommissionRateEvent::marketMakerOptionRate() const noexcept
{
    return std::get_if<AsterTd::MMOptionInstrCommRate>(&m_record);
}

const AsterTd::InstrumentOrderCommRate* AsterCommissionRateEvent::instrumentOrderCommRate() const noexcept
{
    return std::get_if<AsterTd::InstrumentOrderCommRate>(&m_record);
}

const AsterTd::OptionInstrCommRate* AsterCommissionRateEvent::optionInstrCommRate() const noexcept
{
    return std::get_if<AsterTd::OptionInstrCommRate>(&m_record);
}

bool AsterCommissionRateEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterCommissionRateEvent::error() const noexcept
{
    return m_error;
}

int AsterCommissionRateEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterCommissionRateEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterCommissionRateEvent::name() const noexcept
{
    return "AsterCommissionRateEvent";
}

std::string_view AsterCommissionRateEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterCommissionRateEvent::description() const noexcept
{
    return "手续费率";
}

AsterEvent::Category AsterCommissionRateEvent::category() const noexcept
{
    return Category::Trade;
}
