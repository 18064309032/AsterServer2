#include "asterctpfields.h"

#include "asterloginrequest.h"

AsterLoginRequest::AsterLoginRequest()
    : m_tradingDate()
    , m_brokerId()
    , m_userId()
    , m_password()
    , m_userProductInfo()
    , m_interfaceProductInfo()
    , m_protocolInfo()
    , m_macAddress()
    , m_loginRemark()
    , m_clientPort(0)
    , m_clientIpAddress()
{
}

AsterLoginRequest::AsterLoginRequest(const std::string& brokerId, const std::string& userId, const std::string& password)
    : AsterLoginRequest()
{
    setBrokerId(brokerId);
    setUserId(userId);
    setPassword(password);
}

AsterLoginRequest::~AsterLoginRequest()
{
    Aster::eraseCtpPassword(m_password);
}

AsterDate AsterLoginRequest::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterLoginRequest::setTradingDate(AsterDate tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

const std::string& AsterLoginRequest::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterLoginRequest::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterLoginRequest::userId() const noexcept
{
    return m_userId;
}

void AsterLoginRequest::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::string& AsterLoginRequest::password() const noexcept
{
    return m_password;
}

void AsterLoginRequest::setPassword(const std::string& password)
{
    if (&password == &m_password)
    {
        return;
    }
    Aster::eraseCtpPassword(m_password);
    m_password = password;
}

const std::string& AsterLoginRequest::userProductInfo() const noexcept
{
    return m_userProductInfo;
}

void AsterLoginRequest::setUserProductInfo(const std::string& userProductInfo)
{
    m_userProductInfo = userProductInfo;
}

const std::string& AsterLoginRequest::interfaceProductInfo() const noexcept
{
    return m_interfaceProductInfo;
}

void AsterLoginRequest::setInterfaceProductInfo(const std::string& interfaceProductInfo)
{
    m_interfaceProductInfo = interfaceProductInfo;
}

const std::string& AsterLoginRequest::protocolInfo() const noexcept
{
    return m_protocolInfo;
}

void AsterLoginRequest::setProtocolInfo(const std::string& protocolInfo)
{
    m_protocolInfo = protocolInfo;
}

const std::string& AsterLoginRequest::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterLoginRequest::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterLoginRequest::loginRemark() const noexcept
{
    return m_loginRemark;
}

void AsterLoginRequest::setLoginRemark(const std::string& loginRemark)
{
    m_loginRemark = loginRemark;
}

int AsterLoginRequest::clientPort() const noexcept
{
    return m_clientPort;
}

void AsterLoginRequest::setClientPort(int clientPort) noexcept
{
    m_clientPort = clientPort;
}

const std::string& AsterLoginRequest::clientIpAddress() const noexcept
{
    return m_clientIpAddress;
}

void AsterLoginRequest::setClientIpAddress(const std::string& clientIpAddress)
{
    m_clientIpAddress = clientIpAddress;
}

bool AsterLoginRequest::isValid() const noexcept
{
    if (!m_tradingDate.isNull() && !m_tradingDate.isValid())
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_brokerId, 10))
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_userId, 15))
    {
        return false;
    }
    if (m_password.empty() || m_password.size() > 40 || m_password.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_userProductInfo.size() > 10 || m_userProductInfo.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_interfaceProductInfo.size() > 10 || m_interfaceProductInfo.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_protocolInfo.size() > 10 || m_protocolInfo.find('\0') != std::string::npos)
    {
        return false;
    }
    if (!m_macAddress.empty() && !Aster::isValidCtpCode(m_macAddress, 20))
    {
        return false;
    }
    if (m_loginRemark.size() > 35 || m_loginRemark.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_clientPort < 0 || m_clientPort > 65535)
    {
        return false;
    }
    if (!m_clientIpAddress.empty() && !Aster::isValidCtpCode(m_clientIpAddress, 32))
    {
        return false;
    }
    return true;
}

bool AsterLoginRequest::isEmpty() const noexcept
{
    return m_tradingDate.isNull() && m_brokerId.empty() && m_userId.empty() && m_password.empty() &&
           m_userProductInfo.empty() && m_interfaceProductInfo.empty() && m_protocolInfo.empty() &&
           m_macAddress.empty() && m_loginRemark.empty() && m_clientPort == 0 && m_clientIpAddress.empty();
}

void AsterLoginRequest::clear()
{
    m_tradingDate = AsterDate();
    m_brokerId.clear();
    m_userId.clear();
    Aster::eraseCtpPassword(m_password);
    m_userProductInfo.clear();
    m_interfaceProductInfo.clear();
    m_protocolInfo.clear();
    m_macAddress.clear();
    m_loginRemark.clear();
    m_clientPort = 0;
    m_clientIpAddress.clear();
}
