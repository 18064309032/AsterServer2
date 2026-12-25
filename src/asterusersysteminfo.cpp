#include "asterctpfields.h"

#include "asterusersysteminfo.h"

AsterUserSystemInfo::AsterUserSystemInfo()
    : m_brokerId()
    , m_userId()
    , m_clientSystemInfo()
    , m_clientPort(0)
    , m_clientLoginTime()
    , m_clientAppId()
    , m_clientPublicIp()
    , m_clientLoginRemark()
{
}

AsterUserSystemInfo::AsterUserSystemInfo(
    const std::string& brokerId,
    const std::string& userId,
    const std::vector<std::uint8_t>& clientSystemInfo)
    : AsterUserSystemInfo()
{
    setBrokerId(brokerId);
    setUserId(userId);
    setClientSystemInfo(clientSystemInfo);
}

const std::string& AsterUserSystemInfo::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterUserSystemInfo::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterUserSystemInfo::userId() const noexcept
{
    return m_userId;
}

void AsterUserSystemInfo::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::vector<std::uint8_t>& AsterUserSystemInfo::clientSystemInfo() const noexcept
{
    return m_clientSystemInfo;
}

void AsterUserSystemInfo::setClientSystemInfo(const std::vector<std::uint8_t>& clientSystemInfo)
{
    m_clientSystemInfo = clientSystemInfo;
}

int AsterUserSystemInfo::clientPort() const noexcept
{
    return m_clientPort;
}

void AsterUserSystemInfo::setClientPort(int clientPort) noexcept
{
    m_clientPort = clientPort;
}

AsterTime AsterUserSystemInfo::clientLoginTime() const noexcept
{
    return m_clientLoginTime;
}

void AsterUserSystemInfo::setClientLoginTime(AsterTime clientLoginTime) noexcept
{
    m_clientLoginTime = clientLoginTime;
}

const std::string& AsterUserSystemInfo::clientAppId() const noexcept
{
    return m_clientAppId;
}

void AsterUserSystemInfo::setClientAppId(const std::string& clientAppId)
{
    m_clientAppId = clientAppId;
}

const std::string& AsterUserSystemInfo::clientPublicIp() const noexcept
{
    return m_clientPublicIp;
}

void AsterUserSystemInfo::setClientPublicIp(const std::string& clientPublicIp)
{
    m_clientPublicIp = clientPublicIp;
}

const std::string& AsterUserSystemInfo::clientLoginRemark() const noexcept
{
    return m_clientLoginRemark;
}

void AsterUserSystemInfo::setClientLoginRemark(const std::string& clientLoginRemark)
{
    m_clientLoginRemark = clientLoginRemark;
}

bool AsterUserSystemInfo::isValid() const noexcept
{
    if (!Aster::isValidCtpCode(m_brokerId, 10))
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_userId, 15))
    {
        return false;
    }
    if (m_clientSystemInfo.empty() || m_clientSystemInfo.size() > 273)
    {
        return false;
    }
    if (m_clientPort < 0 || m_clientPort > 65535)
    {
        return false;
    }
    if (!m_clientLoginTime.isNull() && !m_clientLoginTime.isValid())
    {
        return false;
    }
    if (!m_clientAppId.empty() && !Aster::isValidCtpCode(m_clientAppId, 32))
    {
        return false;
    }
    if (!m_clientPublicIp.empty() && !Aster::isValidCtpCode(m_clientPublicIp, 32))
    {
        return false;
    }
    if (m_clientLoginRemark.size() > 150 || m_clientLoginRemark.find('\0') != std::string::npos)
    {
        return false;
    }
    return true;
}

bool AsterUserSystemInfo::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_userId.empty() && m_clientSystemInfo.empty() && m_clientPort == 0 &&
           m_clientLoginTime.isNull() && m_clientAppId.empty() && m_clientPublicIp.empty() &&
           m_clientLoginRemark.empty();
}

void AsterUserSystemInfo::clear()
{
    *this = AsterUserSystemInfo();
}
