#include "asterctpfields.h"

#include "asterexecorderaction.h"

AsterExecOrderAction::AsterExecOrderAction()
    : m_execOrderActionRef(0)
    , m_execOrderRef()
    , m_frontId(0)
    , m_sessionId(0)
    , m_exchangeCode()
    , m_execOrderSysId()
    , m_actionFlag(Aster::ActionFlag::Delete)
    , m_investUnitId()
    , m_macAddress()
    , m_nativeInstrumentCode()
    , m_ipAddress()
{
}

AsterExecOrderAction::AsterExecOrderAction(
    const std::string& nativeInstrumentCode,
    const std::string& exchangeCode,
    const std::string& execOrderSysId)
    : AsterExecOrderAction()
{
    setNativeInstrumentCode(nativeInstrumentCode);
    setExchangeCode(exchangeCode);
    setExecOrderSysId(execOrderSysId);
}

int AsterExecOrderAction::execOrderActionRef() const noexcept
{
    return m_execOrderActionRef;
}

void AsterExecOrderAction::setExecOrderActionRef(int execOrderActionRef) noexcept
{
    m_execOrderActionRef = execOrderActionRef;
}

const std::string& AsterExecOrderAction::execOrderRef() const noexcept
{
    return m_execOrderRef;
}

void AsterExecOrderAction::setExecOrderRef(const std::string& execOrderRef)
{
    m_execOrderRef = execOrderRef;
}

int AsterExecOrderAction::frontId() const noexcept
{
    return m_frontId;
}

void AsterExecOrderAction::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterExecOrderAction::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterExecOrderAction::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

const std::string& AsterExecOrderAction::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterExecOrderAction::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterExecOrderAction::execOrderSysId() const noexcept
{
    return m_execOrderSysId;
}

void AsterExecOrderAction::setExecOrderSysId(const std::string& execOrderSysId)
{
    m_execOrderSysId = execOrderSysId;
}

Aster::ActionFlag AsterExecOrderAction::actionFlag() const noexcept
{
    return m_actionFlag;
}

void AsterExecOrderAction::setActionFlag(Aster::ActionFlag actionFlag) noexcept
{
    m_actionFlag = actionFlag;
}

const std::string& AsterExecOrderAction::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterExecOrderAction::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterExecOrderAction::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterExecOrderAction::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterExecOrderAction::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterExecOrderAction::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterExecOrderAction::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterExecOrderAction::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

bool AsterExecOrderAction::isValid() const noexcept
{
    if (m_execOrderActionRef < 0)
    {
        return false;
    }
    if (!m_execOrderRef.empty() && !Aster::isValidCtpCode(m_execOrderRef, 12))
    {
        return false;
    }
    if (!m_exchangeCode.empty() && !Aster::isValidCtpCode(m_exchangeCode, 8))
    {
        return false;
    }
    if (m_execOrderSysId.size() > 20 || m_execOrderSysId.find('\0') != std::string::npos)
    {
        return false;
    }
    if (!m_execOrderSysId.empty() && m_execOrderSysId.find_first_not_of(" \t\r\n") == std::string::npos)
    {
        return false;
    }
    if (m_actionFlag != Aster::ActionFlag::Delete)
    {
        return false;
    }
    if (!m_investUnitId.empty() && !Aster::isValidCtpCode(m_investUnitId, 16))
    {
        return false;
    }
    if (!m_macAddress.empty() && !Aster::isValidCtpCode(m_macAddress, 20))
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_nativeInstrumentCode, 80))
    {
        return false;
    }
    if (!m_ipAddress.empty() && !Aster::isValidCtpCode(m_ipAddress, 32))
    {
        return false;
    }
    if ((m_frontId != 0 || m_sessionId != 0 || !m_execOrderRef.empty()) && !hasSessionTarget())
    {
        return false;
    }
    if (!m_execOrderSysId.empty() && !hasExchangeTarget())
    {
        return false;
    }
    return hasSessionTarget() || hasExchangeTarget();
}

bool AsterExecOrderAction::isEmpty() const noexcept
{
    return m_execOrderActionRef == 0 && m_execOrderRef.empty() &&
           m_frontId == 0 && m_sessionId == 0 && m_exchangeCode.empty() && m_execOrderSysId.empty() &&
           m_actionFlag == Aster::ActionFlag::Delete && m_investUnitId.empty() &&
           m_macAddress.empty() && m_nativeInstrumentCode.empty() && m_ipAddress.empty();
}

bool AsterExecOrderAction::hasSessionTarget() const noexcept
{
    return m_frontId != 0 && m_sessionId != 0 && Aster::isValidCtpCode(m_execOrderRef, 12);
}

bool AsterExecOrderAction::hasExchangeTarget() const noexcept
{
    return Aster::isValidCtpCode(m_exchangeCode, 8) && m_execOrderSysId.size() <= 20 &&
           m_execOrderSysId.find_first_not_of(" \t\r\n") != std::string::npos &&
           m_execOrderSysId.find('\0') == std::string::npos;
}

void AsterExecOrderAction::clear()
{
    *this = AsterExecOrderAction();
}
