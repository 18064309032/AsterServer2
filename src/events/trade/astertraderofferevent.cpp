#include "astertraderofferevent.h"

AsterTraderOfferEvent::AsterTraderOfferEvent(
        const AsterTd::TraderOffer* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_traderOffer(record ? *record : AsterTd::TraderOffer())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::TraderOffer& AsterTraderOfferEvent::traderOffer() const noexcept
{
    return m_traderOffer;
}

bool AsterTraderOfferEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterTraderOfferEvent::error() const noexcept
{
    return m_error;
}

int AsterTraderOfferEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterTraderOfferEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterTraderOfferEvent::name() const noexcept
{
    return "AsterTraderOfferEvent";
}

std::string_view AsterTraderOfferEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterTraderOfferEvent::description() const noexcept
{
    return "交易员报盘机";
}

AsterEvent::Category AsterTraderOfferEvent::category() const noexcept
{
    return Category::Trade;
}
