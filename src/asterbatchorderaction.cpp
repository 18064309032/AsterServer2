#include "asterctpfields.h"

#include "asterbatchorderaction.h"

AsterBatchOrderAction::AsterBatchOrderAction()
    : m_orderActionRef(0)
    , m_frontId(0)
    , m_sessionId(0)
    , m_exchangeCode()
    , m_investUnitId()
    , m_macAddress()
    , m_ipAddress()
{
}

AsterBatchOrderAction::AsterBatchOrderAction(const std::string& exchangeCode, int frontId, int sessionId)
    : AsterBatchOrderAction()
{
    setExchangeCode(exchangeCode);
    setFrontId(frontId);
    setSessionId(sessionId);
}

int AsterBatchOrderAction::orderActionRef() const noexcept
{
    return m_orderActionRef;
}

void AsterBatchOrderAction::setOrderActionRef(int orderActionRef) noexcept
{
    m_orderActionRef = orderActionRef;
}

int AsterBatchOrderAction::frontId() const noexcept
{
    return m_frontId;
}

void AsterBatchOrderAction::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterBatchOrderAction::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterBatchOrderAction::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

const std::string& AsterBatchOrderAction::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterBatchOrderAction::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterBatchOrderAction::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterBatchOrderAction::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterBatchOrderAction::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterBatchOrderAction::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterBatchOrderAction::ipAddress() const noexcept
{
    return m_ipAddress;
}

void AsterBatchOrderAction::setIpAddress(const std::string& ipAddress)
{
    m_ipAddress = ipAddress;
}

bool AsterBatchOrderAction::isValid() const noexcept
{
    if (m_orderActionRef < 0)
    {
        return false;
    }
    if (m_frontId == 0)
    {
        return false;
    }
    if (m_sessionId == 0)
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_exchangeCode, 8))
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
    if (!m_ipAddress.empty() && !Aster::isValidCtpCode(m_ipAddress, 32))
    {
        return false;
    }
    return true;
}

bool AsterBatchOrderAction::isEmpty() const noexcept
{
    return m_orderActionRef == 0 && m_frontId == 0 &&
           m_sessionId == 0 && m_exchangeCode.empty() && m_investUnitId.empty() &&
           m_macAddress.empty() && m_ipAddress.empty();
}

void AsterBatchOrderAction::clear()
{
    *this = AsterBatchOrderAction();
}
