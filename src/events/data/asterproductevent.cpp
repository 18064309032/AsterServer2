#include "asterproductevent.h"

AsterProductEvent::AsterProductEvent(const AsterProduct& product)
    : m_kind(Kind::Update)
    , m_product(product)
    , m_queryRecord()
    , m_hasRecord(true)
    , m_error()
    , m_requestId(0)
    , m_isLast(false)
{
}

AsterProductEvent::AsterProductEvent(
        const AsterTd::Product* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_kind(Kind::Query)
    , m_product()
    , m_queryRecord(record ? *record : AsterTd::Product())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

AsterProductEvent::Kind AsterProductEvent::kind() const noexcept
{
    return m_kind;
}

const AsterProduct& AsterProductEvent::product() const noexcept
{
    return m_product;
}

const AsterTd::Product& AsterProductEvent::queryRecord() const noexcept
{
    return m_queryRecord;
}

bool AsterProductEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterProductEvent::error() const noexcept
{
    return m_error;
}

int AsterProductEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterProductEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterProductEvent::name() const noexcept
{
    return "AsterProductEvent";
}

std::string_view AsterProductEvent::source() const noexcept
{
    return m_kind == Kind::Query ? "AsterTdApi" : "AsterDataEngine";
}

std::string_view AsterProductEvent::description() const noexcept
{
    return m_kind == Kind::Query ? "品种查询响应" : "品种资料已更新";
}

AsterEvent::Category AsterProductEvent::category() const noexcept
{
    return Category::Data;
}
