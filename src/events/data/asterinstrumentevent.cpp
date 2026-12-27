#include "asterinstrumentevent.h"

AsterInstrumentEvent::AsterInstrumentEvent(const AsterInstrument& instrument)
    : m_kind(Kind::Update)
    , m_queryMode(QueryMode::Normal)
    , m_instrument(instrument)
    , m_queryRecord()
    , m_hasRecord(true)
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterInstrumentEvent::AsterInstrumentEvent(
        QueryMode queryMode,
        const AsterTd::Instrument* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Query)
    , m_queryMode(queryMode)
    , m_instrument()
    , m_queryRecord(record ? *record : AsterTd::Instrument())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterInstrumentEvent::Kind AsterInstrumentEvent::kind() const noexcept
{
    return m_kind;
}

AsterInstrumentEvent::QueryMode AsterInstrumentEvent::queryMode() const noexcept
{
    return m_queryMode;
}

const AsterInstrument& AsterInstrumentEvent::instrument() const noexcept
{
    return m_instrument;
}

const AsterTd::Instrument& AsterInstrumentEvent::queryRecord() const noexcept
{
    return m_queryRecord;
}

bool AsterInstrumentEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterInstrumentEvent::error() const noexcept
{
    return m_error;
}

int AsterInstrumentEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterInstrumentEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterInstrumentEvent::name() const noexcept
{
    return "AsterInstrumentEvent";
}

std::string_view AsterInstrumentEvent::source() const noexcept
{
    return m_kind == Kind::Query ? "AsterTdApi" : "AsterDataEngine";
}

std::string_view AsterInstrumentEvent::description() const noexcept
{
    return m_kind == Kind::Query ? "合约查询响应" : "合约资料已更新";
}

AsterEvent::Category AsterInstrumentEvent::category() const noexcept
{
    return Category::Data;
}
