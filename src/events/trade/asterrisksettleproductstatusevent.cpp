#include "asterrisksettleproductstatusevent.h"

AsterRiskSettleProductStatusEvent::AsterRiskSettleProductStatusEvent(
        const AsterTd::RiskSettleProductStatus* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_riskSettleProductStatus(record ? *record : AsterTd::RiskSettleProductStatus())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::RiskSettleProductStatus& AsterRiskSettleProductStatusEvent::riskSettleProductStatus() const noexcept
{
    return m_riskSettleProductStatus;
}

bool AsterRiskSettleProductStatusEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterRiskSettleProductStatusEvent::error() const noexcept
{
    return m_error;
}

int AsterRiskSettleProductStatusEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterRiskSettleProductStatusEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterRiskSettleProductStatusEvent::name() const noexcept
{
    return "AsterRiskSettleProductStatusEvent";
}

std::string_view AsterRiskSettleProductStatusEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterRiskSettleProductStatusEvent::description() const noexcept
{
    return "风险结算产品状态";
}

AsterEvent::Category AsterRiskSettleProductStatusEvent::category() const noexcept
{
    return Category::Trade;
}
