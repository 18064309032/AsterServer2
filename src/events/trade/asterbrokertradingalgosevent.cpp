#include "asterbrokertradingalgosevent.h"

AsterBrokerTradingAlgosEvent::AsterBrokerTradingAlgosEvent(
        const AsterTd::BrokerTradingAlgos* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_brokerTradingAlgos(record ? *record : AsterTd::BrokerTradingAlgos())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::BrokerTradingAlgos& AsterBrokerTradingAlgosEvent::brokerTradingAlgos() const noexcept
{
    return m_brokerTradingAlgos;
}

bool AsterBrokerTradingAlgosEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterBrokerTradingAlgosEvent::error() const noexcept
{
    return m_error;
}

int AsterBrokerTradingAlgosEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterBrokerTradingAlgosEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterBrokerTradingAlgosEvent::name() const noexcept
{
    return "AsterBrokerTradingAlgosEvent";
}

std::string_view AsterBrokerTradingAlgosEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterBrokerTradingAlgosEvent::description() const noexcept
{
    return "经纪公司交易算法";
}

AsterEvent::Category AsterBrokerTradingAlgosEvent::category() const noexcept
{
    return Category::Trade;
}
