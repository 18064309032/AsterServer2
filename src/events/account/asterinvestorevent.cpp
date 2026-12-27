#include "asterinvestorevent.h"

AsterInvestorEvent::AsterInvestorEvent(
        const AsterInvestor* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_investor()
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
    if (record)
    {
        m_investor.setBrokerId(record->brokerId());
        m_investor.setInvestorId(record->investorId());
        m_investor.setInvestorGroupId(record->investorGroupId());
        m_investor.setActive(record->isActive());
        m_investor.setCommissionModelId(record->commissionModelId());
        m_investor.setMarginModelId(record->marginModelId());
        m_investor.setOrderFrequencyControlled(record->isOrderFrequencyControlled());
        m_investor.setOpenVolumeLimited(record->isOpenVolumeLimited());
    }
}

const AsterInvestor& AsterInvestorEvent::investor() const noexcept
{
    return m_investor;
}

bool AsterInvestorEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterInvestorEvent::error() const noexcept
{
    return m_error;
}

int AsterInvestorEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterInvestorEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterInvestorEvent::name() const noexcept
{
    return "AsterInvestorEvent";
}

std::string_view AsterInvestorEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterInvestorEvent::description() const noexcept
{
    return "投资者";
}

AsterEvent::Category AsterInvestorEvent::category() const noexcept
{
    return Category::Account;
}
