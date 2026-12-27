#include "asterspmmcommoditymappingevent.h"

AsterSpmmCommodityMappingEvent::AsterSpmmCommodityMappingEvent(
        const AsterTd::SPMMInstParam* record,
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
        m_record.emplace<AsterTd::SPMMInstParam>(*record);
    }
}

AsterSpmmCommodityMappingEvent::AsterSpmmCommodityMappingEvent(
        const AsterTd::SPMMProductParam* record,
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
        m_record.emplace<AsterTd::SPMMProductParam>(*record);
    }
}

AsterSpmmCommodityMappingEvent::Kind AsterSpmmCommodityMappingEvent::kind() const noexcept
{
    return m_kind;
}

const AsterTd::SPMMInstParam* AsterSpmmCommodityMappingEvent::spmmInstParam() const noexcept
{
    return std::get_if<AsterTd::SPMMInstParam>(&m_record);
}

const AsterTd::SPMMProductParam* AsterSpmmCommodityMappingEvent::spmmProductParam() const noexcept
{
    return std::get_if<AsterTd::SPMMProductParam>(&m_record);
}

bool AsterSpmmCommodityMappingEvent::hasRecord() const noexcept
{
    return !std::holds_alternative<std::monostate>(m_record);
}

const AsterError& AsterSpmmCommodityMappingEvent::error() const noexcept
{
    return m_error;
}

int AsterSpmmCommodityMappingEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterSpmmCommodityMappingEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterSpmmCommodityMappingEvent::name() const noexcept
{
    return "AsterSpmmCommodityMappingEvent";
}

std::string_view AsterSpmmCommodityMappingEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterSpmmCommodityMappingEvent::description() const noexcept
{
    return "SPMM商品归属";
}

AsterEvent::Category AsterSpmmCommodityMappingEvent::category() const noexcept
{
    return Category::Trade;
}
