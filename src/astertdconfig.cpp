#include "astertdconfig.h"

AsterTdConfig::AsterTdConfig() noexcept
    : AsterCtpConfig()
    , m_privateTopic(AsterTdConfig::ResumeType::Quick)
    , m_publicTopic(AsterTdConfig::ResumeType::Quick)
    , m_brokerId()
    , m_userId()
    , m_investorId()
    , m_appId()
    , m_authCode()
    , m_userProductInfo()
    , m_tradingDate()
    , m_interfaceProductInfo()
    , m_protocolInfo()
    , m_macAddress()
    , m_loginRemark()
    , m_clientPort(0)
    , m_clientIpAddress()
{
}

AsterTdConfig::AsterTdConfig(const AsterCtpAddress& address)
    : AsterTdConfig()
{
    addAddress(address);
}

AsterTdConfig::AsterTdConfig(const Json::Value& json)
    : AsterCtpConfig(json)
    , m_privateTopic(static_cast<ResumeType>(json["privateTopic"].asInt()))
    , m_publicTopic(static_cast<ResumeType>(json["publicTopic"].asInt()))
    , m_brokerId(json["brokerId"].asString())
    , m_userId(json["userId"].asString())
    , m_investorId(json["investorId"].asString())
    , m_appId(json["appId"].asString())
    , m_authCode(json["authCode"].asString())
    , m_userProductInfo(json["userProductInfo"].asString())
    , m_tradingDate(AsterDate::fromString(json["tradingDate"].asString(), "yyyyMMdd"))
    , m_interfaceProductInfo(json["interfaceProductInfo"].asString())
    , m_protocolInfo(json["protocolInfo"].asString())
    , m_macAddress(json["macAddress"].asString())
    , m_loginRemark(json["loginRemark"].asString())
    , m_clientPort(json["clientPort"].asInt())
    , m_clientIpAddress(json["clientIpAddress"].asString())
{
}

AsterTdConfig::ResumeType AsterTdConfig::privateTopic() const noexcept
{
    return m_privateTopic;
}

void AsterTdConfig::setPrivateTopic(AsterTdConfig::ResumeType type) noexcept
{
    m_privateTopic = type;
}

AsterTdConfig::ResumeType AsterTdConfig::publicTopic() const noexcept
{
    return m_publicTopic;
}

void AsterTdConfig::setPublicTopic(AsterTdConfig::ResumeType type) noexcept
{
    m_publicTopic = type;
}

const std::string& AsterTdConfig::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterTdConfig::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterTdConfig::userId() const noexcept
{
    return m_userId;
}

void AsterTdConfig::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::string& AsterTdConfig::investorId() const noexcept
{
    return m_investorId;
}

void AsterTdConfig::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterTdConfig::appId() const noexcept
{
    return m_appId;
}

void AsterTdConfig::setAppId(const std::string& appId)
{
    m_appId = appId;
}

const std::string& AsterTdConfig::authCode() const noexcept
{
    return m_authCode;
}

void AsterTdConfig::setAuthCode(const std::string& authCode)
{
    m_authCode = authCode;
}

const std::string& AsterTdConfig::userProductInfo() const noexcept
{
    return m_userProductInfo;
}

void AsterTdConfig::setUserProductInfo(const std::string& userProductInfo)
{
    m_userProductInfo = userProductInfo;
}

AsterDate AsterTdConfig::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterTdConfig::setTradingDate(AsterDate tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

const std::string& AsterTdConfig::interfaceProductInfo() const noexcept
{
    return m_interfaceProductInfo;
}

void AsterTdConfig::setInterfaceProductInfo(const std::string& interfaceProductInfo)
{
    m_interfaceProductInfo = interfaceProductInfo;
}

const std::string& AsterTdConfig::protocolInfo() const noexcept
{
    return m_protocolInfo;
}

void AsterTdConfig::setProtocolInfo(const std::string& protocolInfo)
{
    m_protocolInfo = protocolInfo;
}

const std::string& AsterTdConfig::macAddress() const noexcept
{
    return m_macAddress;
}

void AsterTdConfig::setMacAddress(const std::string& macAddress)
{
    m_macAddress = macAddress;
}

const std::string& AsterTdConfig::loginRemark() const noexcept
{
    return m_loginRemark;
}

void AsterTdConfig::setLoginRemark(const std::string& loginRemark)
{
    m_loginRemark = loginRemark;
}

int AsterTdConfig::clientPort() const noexcept
{
    return m_clientPort;
}

void AsterTdConfig::setClientPort(int clientPort) noexcept
{
    m_clientPort = clientPort;
}

const std::string& AsterTdConfig::clientIpAddress() const noexcept
{
    return m_clientIpAddress;
}

void AsterTdConfig::setClientIpAddress(const std::string& clientIpAddress)
{
    m_clientIpAddress = clientIpAddress;
}

AsterError AsterTdConfig::validate() const
{
    const AsterError error = validateConnection();
    if (error)
    {
        return error;
    }
    if (addresses().front().protocol() != "tcp")
    {
        return AsterError(-1, "交易前置仅支持 TCP");
    }
    if (nameServer() && nameServer()->protocol() != "tcp")
    {
        return AsterError(-1, "交易名字服务器仅支持 TCP");
    }
    if (m_privateTopic != AsterTdConfig::ResumeType::Restart && m_privateTopic != AsterTdConfig::ResumeType::Resume &&
        m_privateTopic != AsterTdConfig::ResumeType::Quick)
    {
        return AsterError(-1, "交易私有流重传方式无效");
    }
    if (m_publicTopic != AsterTdConfig::ResumeType::Restart && m_publicTopic != AsterTdConfig::ResumeType::Resume &&
        m_publicTopic != AsterTdConfig::ResumeType::Quick && m_publicTopic != AsterTdConfig::ResumeType::None)
    {
        return AsterError(-1, "交易公共流重传方式无效");
    }
    if (m_brokerId.size() > 10 || m_brokerId.find('\0') != std::string::npos)
    {
        return AsterError(-1, "经纪公司代码无效");
    }
    if (m_userId.size() > 15 || m_userId.find('\0') != std::string::npos)
    {
        return AsterError(-1, "用户代码无效");
    }
    if (m_investorId.size() > 12 || m_investorId.find('\0') != std::string::npos)
    {
        return AsterError(-1, "投资者代码无效");
    }
    if (m_appId.size() > 32 || m_appId.find('\0') != std::string::npos)
    {
        return AsterError(-1, "应用标识无效");
    }
    if (m_authCode.size() > 16 || m_authCode.find('\0') != std::string::npos)
    {
        return AsterError(-1, "客户端认证码无效");
    }
    if (m_userProductInfo.size() > 10 || m_userProductInfo.find('\0') != std::string::npos)
    {
        return AsterError(-1, "用户端产品信息无效");
    }
    if (!m_tradingDate.isNull() && !m_tradingDate.isValid())
    {
        return AsterError(-1, "交易日无效");
    }
    if (m_interfaceProductInfo.size() > 10 || m_interfaceProductInfo.find('\0') != std::string::npos)
    {
        return AsterError(-1, "接口端产品信息无效");
    }
    if (m_protocolInfo.size() > 10 || m_protocolInfo.find('\0') != std::string::npos)
    {
        return AsterError(-1, "协议信息无效");
    }
    if (m_macAddress.size() > 20 || m_macAddress.find('\0') != std::string::npos)
    {
        return AsterError(-1, "网卡地址无效");
    }
    if (m_loginRemark.size() > 35 || m_loginRemark.find('\0') != std::string::npos)
    {
        return AsterError(-1, "登录备注无效");
    }
    if (m_clientPort < 0 || m_clientPort > 65535)
    {
        return AsterError(-1, "客户端端口无效");
    }
    if (m_clientIpAddress.size() > 32 || m_clientIpAddress.find('\0') != std::string::npos)
    {
        return AsterError(-1, "客户端 IP 地址无效");
    }
    return AsterError();
}

bool AsterTdConfig::isValid() const
{
    return !validate();
}

bool AsterTdConfig::isEmpty() const noexcept
{
    return isConnectionEmpty() && m_privateTopic == AsterTdConfig::ResumeType::Quick && m_publicTopic == AsterTdConfig::ResumeType::Quick &&
           m_brokerId.empty() && m_userId.empty() && m_investorId.empty() && m_appId.empty() &&
           m_authCode.empty() && m_userProductInfo.empty() && m_tradingDate.isNull() &&
           m_interfaceProductInfo.empty() && m_protocolInfo.empty() && m_macAddress.empty() &&
           m_loginRemark.empty() && m_clientPort == 0 && m_clientIpAddress.empty();
}

void AsterTdConfig::clear() noexcept
{
    *this = AsterTdConfig();
}
