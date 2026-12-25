#include "asterctpfields.h"

#include "asteroptionselfcloseaction.h"

AsterOptionSelfCloseAction::AsterOptionSelfCloseAction()
    : m_optionSelfCloseActionRef(0)
    , m_optionSelfCloseRef()
    , m_frontId(0)
    , m_sessionId(0)
    , m_exchangeCode()
    , m_optionSelfCloseSysId()
    , m_actionFlag(Aster::ActionFlag::Delete)
    , m_investUnitId()
    , m_macAddress()
    , m_nativeInstrumentCode()
    , m_ipAddress()
{
}

AsterOptionSelfCloseAction::AsterOptionSelfCloseAction(
    const std::string& nativeInstrumentCode,
    const std::string& exchangeCode,
    const std::string& optionSelfCloseSysId)
    : AsterOptionSelfCloseAction()
{
    setNativeInstrumentCode(nativeInstrumentCode);
    setExchangeCode(exchangeCode);
    setOptionSelfCloseSysId(optionSelfCloseSysId);
}

int AsterOptionSelfCloseAction::optionSelfCloseActionRef() const noexcept
{
    return m_optionSelfCloseActionRef;
}

void AsterOptionSelfCloseAction::setOptionSelfCloseActionRef(int optionSelfCloseActionRef) noexcept
{
    m_optionSelfCloseActionRef = optionSelfCloseActionRef;
}

const std::string& AsterOptionSelfCloseAction::optionSelfCloseRef() const noexcept
{
    return m_optionSelfCloseRef;
}

void AsterOptionSelfCloseAction::setOptionSelfCloseRef(const std::string& optionSelfCloseRef)
{
    m_optionSelfCloseRef = optionSelfCloseRef;
}

int AsterOptionSelfCloseAction::frontId() const noexcept
{
    return m_frontId;
}

void AsterOptionSelfCloseAction::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterOptionSelfCloseAction::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterOptionSelfCloseAction::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

const std::string& AsterOptionSelfCloseAction::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterOptionSelfCloseAction::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterOptionSelfCloseAction::optionSelfCloseSysId() const noexcept
{
    return m_optionSelfCloseSysId;
}

void AsterOptionSelfCloseAction::setOptionSelfCloseSysId(const std::string& optionSelfCloseSysId)
{
    m_optionSelfCloseSysId = optionSelfCloseSysId;
}

Aster::ActionFlag AsterOptionSelfCloseAction::actionFlag() const noexcept
{
    return m_actionFlag;
}

void AsterOptionSelfCloseAction::setActionFlag(Aster::ActionFlag actionFlag) noexcept
{
    m_actionFlag = actionFlag;
}

const std::string& AsterOptionSelfCloseAction::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterOptionSelfCloseAction::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterOptionSelfCloseAction::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterOptionSelfCloseAction::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterOptionSelfCloseAction::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterOptionSelfCloseAction::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterOptionSelfCloseAction::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterOptionSelfCloseAction::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

bool AsterOptionSelfCloseAction::isValid() const noexcept
{
    if (m_optionSelfCloseActionRef < 0)
    {
        return false;
    }
    if (!m_optionSelfCloseRef.empty() && !Aster::isValidCtpCode(m_optionSelfCloseRef, 12))
    {
        return false;
    }
    if (!m_exchangeCode.empty() && !Aster::isValidCtpCode(m_exchangeCode, 8))
    {
        return false;
    }
    if (m_optionSelfCloseSysId.size() > 20 || m_optionSelfCloseSysId.find('\0') != std::string::npos)
    {
        return false;
    }
    if (!m_optionSelfCloseSysId.empty() && m_optionSelfCloseSysId.find_first_not_of(" \t\r\n") == std::string::npos)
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
    if ((m_frontId != 0 || m_sessionId != 0 || !m_optionSelfCloseRef.empty()) && !hasSessionTarget())
    {
        return false;
    }
    if (!m_optionSelfCloseSysId.empty() && !hasExchangeTarget())
    {
        return false;
    }
    return hasSessionTarget() || hasExchangeTarget();
}

bool AsterOptionSelfCloseAction::isEmpty() const noexcept
{
    return m_optionSelfCloseActionRef == 0 &&
           m_optionSelfCloseRef.empty() && m_frontId == 0 && m_sessionId == 0 && m_exchangeCode.empty() &&
           m_optionSelfCloseSysId.empty() && m_actionFlag == Aster::ActionFlag::Delete && m_investUnitId.empty() && m_macAddress.empty() && m_nativeInstrumentCode.empty() && m_ipAddress.empty();
}

bool AsterOptionSelfCloseAction::hasSessionTarget() const noexcept
{
    return m_frontId != 0 && m_sessionId != 0 && Aster::isValidCtpCode(m_optionSelfCloseRef, 12);
}

bool AsterOptionSelfCloseAction::hasExchangeTarget() const noexcept
{
    return Aster::isValidCtpCode(m_exchangeCode, 8) && m_optionSelfCloseSysId.size() <= 20 &&
           m_optionSelfCloseSysId.find_first_not_of(" \t\r\n") != std::string::npos &&
           m_optionSelfCloseSysId.find('\0') == std::string::npos;
}

void AsterOptionSelfCloseAction::clear()
{
    *this = AsterOptionSelfCloseAction();
}
