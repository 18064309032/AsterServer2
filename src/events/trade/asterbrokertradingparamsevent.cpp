#include "asterbrokertradingparamsevent.h"

AsterBrokerTradingParamsEvent::AsterBrokerTradingParamsEvent(
        const AsterTd::BrokerTradingParams* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_brokerTradingParams(record ? *record : AsterTd::BrokerTradingParams())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::BrokerTradingParams& AsterBrokerTradingParamsEvent::brokerTradingParams() const noexcept
{
    return m_brokerTradingParams;
}

bool AsterBrokerTradingParamsEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterBrokerTradingParamsEvent::error() const noexcept
{
    return m_error;
}

int AsterBrokerTradingParamsEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterBrokerTradingParamsEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterBrokerTradingParamsEvent::name() const noexcept
{
    return "AsterBrokerTradingParamsEvent";
}

std::string_view AsterBrokerTradingParamsEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterBrokerTradingParamsEvent::description() const noexcept
{
    return "经纪公司交易参数";
}

AsterEvent::Category AsterBrokerTradingParamsEvent::category() const noexcept
{
    return Category::Trade;
}
