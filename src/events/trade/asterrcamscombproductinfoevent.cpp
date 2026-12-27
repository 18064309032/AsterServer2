#include "asterrcamscombproductinfoevent.h"

AsterRcamsCombProductInfoEvent::AsterRcamsCombProductInfoEvent(
        const AsterTd::RCAMSCombProductInfo* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_rcamsCombProductInfo(record ? *record : AsterTd::RCAMSCombProductInfo())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::RCAMSCombProductInfo& AsterRcamsCombProductInfoEvent::rcamsCombProductInfo() const noexcept
{
    return m_rcamsCombProductInfo;
}

bool AsterRcamsCombProductInfoEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterRcamsCombProductInfoEvent::error() const noexcept
{
    return m_error;
}

int AsterRcamsCombProductInfoEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterRcamsCombProductInfoEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterRcamsCombProductInfoEvent::name() const noexcept
{
    return "AsterRcamsCombProductInfoEvent";
}

std::string_view AsterRcamsCombProductInfoEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterRcamsCombProductInfoEvent::description() const noexcept
{
    return "RCAMS组合产品";
}

AsterEvent::Category AsterRcamsCombProductInfoEvent::category() const noexcept
{
    return Category::Trade;
}
