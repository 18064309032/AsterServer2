#include <cmath>
#include <limits>

#include "asterorderaction.h"

AsterOrderAction::AsterOrderAction()
    : m_brokerId()
    , m_investorId()
    , m_userId()
    , m_investUnitId()
    , m_exchangeCode()
    , m_instrumentCode()
    , m_orderRef()
    , m_orderSysId()
    , m_frontId(0)
    , m_sessionId(0)
    , m_requestId(0)
    , m_orderActionRef(0)
    , m_actionFlag(Aster::ActionFlag::Unknown)
    , m_limitPrice(std::numeric_limits<double>::quiet_NaN())
    , m_volumeChange(0)
    , m_memo()
    , m_macAddress()
    , m_ipAddress()
    , m_sessionRequestSequence(0)
{
}

const std::string& AsterOrderAction::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterOrderAction::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterOrderAction::investorId() const noexcept
{
    return m_investorId;
}

void AsterOrderAction::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterOrderAction::userId() const noexcept
{
    return m_userId;
}

void AsterOrderAction::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::string& AsterOrderAction::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterOrderAction::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterOrderAction::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterOrderAction::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterOrderAction::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterOrderAction::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterOrderAction::orderRef() const noexcept
{
    return m_orderRef;
}

void AsterOrderAction::setOrderRef(const std::string& orderRef)
{
    m_orderRef = orderRef;
}

const std::string& AsterOrderAction::orderSysId() const noexcept
{
    return m_orderSysId;
}

void AsterOrderAction::setOrderSysId(const std::string& orderSysId)
{
    m_orderSysId = orderSysId;
}

int AsterOrderAction::frontId() const noexcept
{
    return m_frontId;
}

void AsterOrderAction::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterOrderAction::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterOrderAction::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

int AsterOrderAction::requestId() const noexcept
{
    return m_requestId;
}

void AsterOrderAction::setRequestId(int requestId) noexcept
{
    m_requestId = requestId;
}

int AsterOrderAction::orderActionRef() const noexcept
{
    return m_orderActionRef;
}

void AsterOrderAction::setOrderActionRef(int orderActionRef) noexcept
{
    m_orderActionRef = orderActionRef;
}

Aster::ActionFlag AsterOrderAction::actionFlag() const noexcept
{
    return m_actionFlag;
}

void AsterOrderAction::setActionFlag(Aster::ActionFlag actionFlag) noexcept
{
    m_actionFlag = actionFlag;
}

double AsterOrderAction::limitPrice() const noexcept
{
    return m_limitPrice;
}

void AsterOrderAction::setLimitPrice(double limitPrice) noexcept
{
    m_limitPrice = limitPrice;
}

int AsterOrderAction::volumeChange() const noexcept
{
    return m_volumeChange;
}

void AsterOrderAction::setVolumeChange(int volumeChange) noexcept
{
    m_volumeChange = volumeChange;
}

const std::string& AsterOrderAction::memo() const noexcept
{
    return m_memo;
}

void AsterOrderAction::setMemo(const std::string& memo)
{
    m_memo = memo;
}

const std::string& AsterOrderAction::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterOrderAction::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterOrderAction::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterOrderAction::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

int AsterOrderAction::sessionRequestSequence() const noexcept
{
    return m_sessionRequestSequence;
}

void AsterOrderAction::setSessionRequestSequence(int sessionRequestSequence) noexcept
{
    m_sessionRequestSequence = sessionRequestSequence;
}

bool AsterOrderAction::isValid() const noexcept
{
    if (!isValidCode(m_brokerId) || !isValidCode(m_investorId) || !isValidCode(m_instrumentCode) ||
        (!m_exchangeCode.empty() && !isValidCode(m_exchangeCode)) ||
        (!m_investUnitId.empty() && !isValidCode(m_investUnitId)) ||
        (!m_userId.empty() && !isValidCode(m_userId)) || m_requestId < 0 || m_sessionRequestSequence < 0)
    {
        return false;
    }
    if (m_orderActionRef < 0 || (!hasExchangeOrder() && !hasSessionOrder()))
    {
        return false;
    }
    if (isCancel())
    {
        return m_volumeChange == 0 && (std::isnan(m_limitPrice) || m_limitPrice == 0.0);
    }
    const bool hasPrice = std::isfinite(m_limitPrice) && m_limitPrice > 0.0;
    return isModify() && (hasPrice || (m_volumeChange != 0 && (std::isnan(m_limitPrice) || m_limitPrice == 0.0)));
}

bool AsterOrderAction::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_investorId.empty() && m_userId.empty() && m_investUnitId.empty() &&
           m_exchangeCode.empty() && m_instrumentCode.empty() && m_orderRef.empty() &&
           m_orderSysId.empty() && m_frontId == 0 && m_sessionId == 0 && m_requestId == 0 &&
           m_orderActionRef == 0 && m_actionFlag == Aster::ActionFlag::Unknown && std::isnan(m_limitPrice) &&
           m_volumeChange == 0 && m_memo.empty() && m_macAddress.empty() && m_ipAddress.empty() &&
           m_sessionRequestSequence == 0;
}

bool AsterOrderAction::isCancel() const noexcept
{
    return m_actionFlag == Aster::ActionFlag::Delete;
}

bool AsterOrderAction::isModify() const noexcept
{
    return m_actionFlag == Aster::ActionFlag::Modify;
}

bool AsterOrderAction::hasSessionOrder() const noexcept
{
    return m_frontId != 0 && m_sessionId != 0 && isValidCode(m_orderRef);
}

bool AsterOrderAction::hasExchangeOrder() const noexcept
{
    return isValidCode(m_exchangeCode) && m_orderSysId.find_first_not_of(" \t\n\r\f\v") != std::string::npos &&
           m_orderSysId.find('\0') == std::string::npos;
}

void AsterOrderAction::clear()
{
    *this = AsterOrderAction();
}

bool AsterOrderAction::isValidCode(const std::string& code) noexcept
{
    for (const unsigned char character : code)
    {
        if (character <= 0x20 || character == 0x7f)
        {
            return false;
        }
    }
    return !code.empty();
}
