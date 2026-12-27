#include "astermaxordervolumeevent.h"

AsterMaxOrderVolumeEvent::AsterMaxOrderVolumeEvent(
        const AsterTd::QryMaxOrderVolume* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_maxOrderVolume(record ? *record : AsterTd::QryMaxOrderVolume())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::QryMaxOrderVolume& AsterMaxOrderVolumeEvent::maxOrderVolume() const noexcept
{
    return m_maxOrderVolume;
}

bool AsterMaxOrderVolumeEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterMaxOrderVolumeEvent::error() const noexcept
{
    return m_error;
}

int AsterMaxOrderVolumeEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterMaxOrderVolumeEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterMaxOrderVolumeEvent::name() const noexcept
{
    return "AsterMaxOrderVolumeEvent";
}

std::string_view AsterMaxOrderVolumeEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterMaxOrderVolumeEvent::description() const noexcept
{
    return "最大报单数量";
}

AsterEvent::Category AsterMaxOrderVolumeEvent::category() const noexcept
{
    return Category::Trade;
}
