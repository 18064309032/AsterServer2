#include "asterproductgroupevent.h"

AsterProductGroupEvent::AsterProductGroupEvent(
        const AsterTd::ProductGroup* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_productGroup(record ? *record : AsterTd::ProductGroup())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::ProductGroup& AsterProductGroupEvent::productGroup() const noexcept
{
    return m_productGroup;
}

bool AsterProductGroupEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterProductGroupEvent::error() const noexcept
{
    return m_error;
}

int AsterProductGroupEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterProductGroupEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterProductGroupEvent::name() const noexcept
{
    return "AsterProductGroupEvent";
}

std::string_view AsterProductGroupEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterProductGroupEvent::description() const noexcept
{
    return "产品组";
}

AsterEvent::Category AsterProductGroupEvent::category() const noexcept
{
    return Category::Data;
}
