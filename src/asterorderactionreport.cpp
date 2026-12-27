#include "asterorderactionreport.h"

AsterOrderActionReport::AsterOrderActionReport()
    : m_action()
    , m_requestId(0)
    , m_orderLocalId()
    , m_actionLocalId()
    , m_actionDate()
    , m_actionTime()
    , m_status(Status::Unknown)
    , m_statusMessage()
{
}

const AsterOrderAction& AsterOrderActionReport::action() const noexcept
{
    return m_action;
}

void AsterOrderActionReport::setAction(const AsterOrderAction& action)
{
    m_action = action;
}

int AsterOrderActionReport::requestId() const noexcept
{
    return m_requestId;
}

void AsterOrderActionReport::setRequestId(int requestId) noexcept
{
    m_requestId = requestId;
}

const std::string& AsterOrderActionReport::orderLocalId() const noexcept
{
    return m_orderLocalId;
}

void AsterOrderActionReport::setOrderLocalId(const std::string& orderLocalId)
{
    m_orderLocalId = orderLocalId;
}

const std::string& AsterOrderActionReport::actionLocalId() const noexcept
{
    return m_actionLocalId;
}

void AsterOrderActionReport::setActionLocalId(const std::string& actionLocalId)
{
    m_actionLocalId = actionLocalId;
}

AsterDate AsterOrderActionReport::actionDate() const noexcept
{
    return m_actionDate;
}

void AsterOrderActionReport::setActionDate(AsterDate actionDate) noexcept
{
    m_actionDate = actionDate;
}

AsterTime AsterOrderActionReport::actionTime() const noexcept
{
    return m_actionTime;
}

void AsterOrderActionReport::setActionTime(AsterTime actionTime) noexcept
{
    m_actionTime = actionTime;
}

AsterOrderActionReport::Status AsterOrderActionReport::status() const noexcept
{
    return m_status;
}

void AsterOrderActionReport::setStatus(Status status) noexcept
{
    m_status = status;
}

const std::string& AsterOrderActionReport::statusMessage() const noexcept
{
    return m_statusMessage;
}

void AsterOrderActionReport::setStatusMessage(const std::string& statusMessage)
{
    m_statusMessage = statusMessage;
}

bool AsterOrderActionReport::isValid() const noexcept
{
    return m_status >= Status::Submitted && m_status <= Status::Rejected && m_requestId >= 0 &&
           ((m_actionDate.isNull() && m_actionTime.isNull()) ||
            (m_actionDate.isValid() && m_actionTime.isValid())) &&
           (m_requestId > 0 || m_action.orderActionRef() > 0 ||
            m_action.hasSessionOrder() || m_action.hasExchangeOrder());
}

bool AsterOrderActionReport::isEmpty() const noexcept
{
    return m_action.isEmpty() && m_requestId == 0 && m_orderLocalId.empty() && m_actionLocalId.empty() &&
           m_actionDate.isNull() && m_actionTime.isNull() && m_status == Status::Unknown &&
           m_statusMessage.empty();
}

void AsterOrderActionReport::clear()
{
    *this = AsterOrderActionReport();
}
