#include "asterctpfields.h"

#include "asterquoteaction.h"

AsterQuoteAction::AsterQuoteAction()
    : m_quoteActionRef(0)
    , m_quoteRef()
    , m_frontId(0)
    , m_sessionId(0)
    , m_exchangeCode()
    , m_quoteSysId()
    , m_actionFlag(Aster::ActionFlag::Delete)
    , m_investUnitId()
    , m_clientId()
    , m_macAddress()
    , m_nativeInstrumentCode()
    , m_ipAddress()
    , m_memo()
    , m_sessionRequestSequence(0)
{
}

AsterQuoteAction::AsterQuoteAction(
    const std::string& nativeInstrumentCode,
    const std::string& exchangeCode,
    const std::string& quoteSysId)
    : AsterQuoteAction()
{
    setNativeInstrumentCode(nativeInstrumentCode);
    setExchangeCode(exchangeCode);
    setQuoteSysId(quoteSysId);
}

int AsterQuoteAction::quoteActionRef() const noexcept
{
    return m_quoteActionRef;
}

void AsterQuoteAction::setQuoteActionRef(int quoteActionRef) noexcept
{
    m_quoteActionRef = quoteActionRef;
}

const std::string& AsterQuoteAction::quoteRef() const noexcept
{
    return m_quoteRef;
}

void AsterQuoteAction::setQuoteRef(const std::string& quoteRef)
{
    m_quoteRef = quoteRef;
}

int AsterQuoteAction::frontId() const noexcept
{
    return m_frontId;
}

void AsterQuoteAction::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterQuoteAction::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterQuoteAction::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

const std::string& AsterQuoteAction::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterQuoteAction::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterQuoteAction::quoteSysId() const noexcept
{
    return m_quoteSysId;
}

void AsterQuoteAction::setQuoteSysId(const std::string& quoteSysId)
{
    m_quoteSysId = quoteSysId;
}

Aster::ActionFlag AsterQuoteAction::actionFlag() const noexcept
{
    return m_actionFlag;
}

void AsterQuoteAction::setActionFlag(Aster::ActionFlag actionFlag) noexcept
{
    m_actionFlag = actionFlag;
}

const std::string& AsterQuoteAction::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterQuoteAction::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterQuoteAction::clientId() const noexcept
{
    return m_clientId;
}

void AsterQuoteAction::setClientId(const std::string& clientId)
{
    m_clientId = clientId;
}

const std::string& AsterQuoteAction::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterQuoteAction::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterQuoteAction::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterQuoteAction::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterQuoteAction::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterQuoteAction::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

const std::string& AsterQuoteAction::memo() const noexcept
{
    return m_memo;
}

void AsterQuoteAction::setMemo(const std::string& memo)
{
    m_memo = memo;
}

int AsterQuoteAction::sessionRequestSequence() const noexcept
{
    return m_sessionRequestSequence;
}

void AsterQuoteAction::setSessionRequestSequence(int sessionRequestSequence) noexcept
{
    m_sessionRequestSequence = sessionRequestSequence;
}

bool AsterQuoteAction::isValid() const noexcept
{
    if (m_sessionRequestSequence < 0)
    {
        return false;
    }
    if (m_quoteActionRef < 0)
    {
        return false;
    }
    if (!m_quoteRef.empty() && !Aster::isValidCtpCode(m_quoteRef, 12))
    {
        return false;
    }
    if (!m_exchangeCode.empty() && !Aster::isValidCtpCode(m_exchangeCode, 8))
    {
        return false;
    }
    if (m_quoteSysId.size() > 20 || m_quoteSysId.find('\0') != std::string::npos)
    {
        return false;
    }
    if (!m_quoteSysId.empty() && m_quoteSysId.find_first_not_of(" \t\r\n") == std::string::npos)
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
    if (!m_clientId.empty() && !Aster::isValidCtpCode(m_clientId, 10))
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
    if (m_memo.size() > 12 || m_memo.find('\0') != std::string::npos)
    {
        return false;
    }
    if ((m_frontId != 0 || m_sessionId != 0 || !m_quoteRef.empty()) && !hasSessionTarget())
    {
        return false;
    }
    if (!m_quoteSysId.empty() && !hasExchangeTarget())
    {
        return false;
    }
    return hasSessionTarget() || hasExchangeTarget();
}

bool AsterQuoteAction::isEmpty() const noexcept
{
    return m_quoteActionRef == 0 && m_quoteRef.empty() &&
           m_frontId == 0 && m_sessionId == 0 && m_exchangeCode.empty() && m_quoteSysId.empty() &&
           m_actionFlag == Aster::ActionFlag::Delete && m_investUnitId.empty() &&
           m_clientId.empty() && m_macAddress.empty() && m_nativeInstrumentCode.empty() && m_ipAddress.empty() &&
           m_memo.empty() &&
           m_sessionRequestSequence == 0;
}

bool AsterQuoteAction::hasSessionTarget() const noexcept
{
    return m_frontId != 0 && m_sessionId != 0 && Aster::isValidCtpCode(m_quoteRef, 12);
}

bool AsterQuoteAction::hasExchangeTarget() const noexcept
{
    return Aster::isValidCtpCode(m_exchangeCode, 8) && m_quoteSysId.size() <= 20 &&
           m_quoteSysId.find_first_not_of(" \t\r\n") != std::string::npos &&
           m_quoteSysId.find('\0') == std::string::npos;
}

void AsterQuoteAction::clear()
{
    *this = AsterQuoteAction();
}
