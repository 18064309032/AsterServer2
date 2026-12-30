#include <stdexcept>
#include <Windows.h>

#include "asterloginrequest.h"

AsterLoginRequest::AsterLoginRequest(const std::string& brokerCode, const std::string& userId)
    : m_brokerCode(brokerCode),
      m_userId(userId),
      m_tradingDay(),
      m_password(),
      m_oneTimePassword(),
      m_productInfo(),
      m_interfaceProductInfo(),
      m_protocolInfo(),
      m_macAddress(),
      m_clientIpAddress(),
      m_clientIpPort(0),
      m_loginRemark()
{
}

AsterLoginRequest::~AsterLoginRequest()
{
    clearCredentials();
}

const std::string& AsterLoginRequest::brokerCode() const noexcept
{
    return m_brokerCode;
}

const std::string& AsterLoginRequest::userId() const noexcept
{
    return m_userId;
}

const AsterDate& AsterLoginRequest::tradingDay() const noexcept
{
    return m_tradingDay;
}

void AsterLoginRequest::setTradingDay(const AsterDate& tradingDay) noexcept
{
    m_tradingDay = tradingDay;
}

const std::string& AsterLoginRequest::password() const noexcept
{
    return m_password;
}

void AsterLoginRequest::setPassword(const std::string& password)
{
    if (&password != &m_password)
    {
        SecureZeroMemory(m_password.data(), m_password.size());
        m_password.clear();
        m_password = password;
    }
}

const std::string& AsterLoginRequest::oneTimePassword() const noexcept
{
    return m_oneTimePassword;
}

void AsterLoginRequest::setOneTimePassword(const std::string& oneTimePassword)
{
    if (&oneTimePassword != &m_oneTimePassword)
    {
        SecureZeroMemory(m_oneTimePassword.data(), m_oneTimePassword.size());
        m_oneTimePassword.clear();
        m_oneTimePassword = oneTimePassword;
    }
}

const std::string& AsterLoginRequest::productInfo() const noexcept
{
    return m_productInfo;
}

void AsterLoginRequest::setProductInfo(const std::string& productInfo)
{
    m_productInfo = productInfo;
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

const std::string& AsterLoginRequest::clientIpAddress() const noexcept
{
    return m_clientIpAddress;
}

void AsterLoginRequest::setClientIpAddress(const std::string& clientIpAddress)
{
    m_clientIpAddress = clientIpAddress;
}

int AsterLoginRequest::clientIpPort() const noexcept
{
    return m_clientIpPort;
}

void AsterLoginRequest::setClientIpPort(int clientIpPort)
{
    if (clientIpPort < 0 || clientIpPort > 65535)
    {
        throw std::invalid_argument("客户端端口超出范围");
    }
    m_clientIpPort = clientIpPort;
}

const std::string& AsterLoginRequest::loginRemark() const noexcept
{
    return m_loginRemark;
}

void AsterLoginRequest::setLoginRemark(const std::string& loginRemark)
{
    m_loginRemark = loginRemark;
}

void AsterLoginRequest::clearCredentials() noexcept
{
    SecureZeroMemory(m_password.data(), m_password.size());
    m_password.clear();
    SecureZeroMemory(m_oneTimePassword.data(), m_oneTimePassword.size());
    m_oneTimePassword.clear();
}
