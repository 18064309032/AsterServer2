#include "astertickevent.h"

AsterTickEvent::AsterTickEvent(const AsterTick& tick)
    : m_kind(Kind::Realtime)
    , m_tick(tick)
    , m_exchangeCode()
    , m_hasRecord(true)
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterTickEvent::AsterTickEvent(
        const AsterTick* record,
        const std::string& exchangeCode,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Query)
    , m_tick(record ? *record : AsterTick())
    , m_exchangeCode(exchangeCode)
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterTickEvent::Kind AsterTickEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTick& AsterTickEvent::tick() const noexcept
{
    return m_tick;
}

const std::string& AsterTickEvent::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

bool AsterTickEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterTickEvent::error() const noexcept
{
    return m_error;
}

int AsterTickEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterTickEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterTickEvent::name() const noexcept
{
    return "AsterTickEvent";
}

std::string_view AsterTickEvent::source() const noexcept
{
    return m_kind == Kind::Query ? "AsterTdApi" : "AsterMarketEngine";
}

std::string_view AsterTickEvent::description() const noexcept
{
    return m_kind == Kind::Query ? "行情查询响应" : "Tick行情已改变";
}

AsterEvent::Category AsterTickEvent::category() const noexcept
{
    return Category::Market;
}
