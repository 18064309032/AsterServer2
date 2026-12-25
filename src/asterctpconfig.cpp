#include <algorithm>
#include <stdexcept>

#include "asterctpconfig.h"

AsterCtpConfig::AsterCtpConfig() noexcept
    : m_addresses()
    , m_nameServer()
    , m_flowPath()
    , m_fensUserInfo()
{
}

AsterCtpConfig::AsterCtpConfig(const Json::Value& json)
    : AsterCtpConfig()
{
    if (!json.isObject())
    {
        throw std::invalid_argument("CTP 配置必须是对象");
    }
    if (!json["addresses"].isArray())
    {
        throw std::invalid_argument("addresses 必须是数组");
    }
    for (const Json::Value& address : json["addresses"])
    {
        if (!address.isString())
        {
            throw std::invalid_argument("addresses 中的前置地址必须是字符串");
        }
        addAddress(AsterCtpAddress(address.asString()));
    }
    if (json.isMember("nameServer"))
    {
        if (!json["nameServer"].isString())
        {
            throw std::invalid_argument("nameServer 必须是字符串");
        }
        setNameServer(AsterCtpAddress(json["nameServer"].asString()));
    }
    if (json.isMember("fensUserInfo"))
    {
        setFensUserInfo(AsterFensUserInfo(json["fensUserInfo"]));
    }
    if (json.isMember("flowPath"))
    {
        if (!json["flowPath"].isString())
        {
            throw std::invalid_argument("flowPath 必须是字符串");
        }
        setFlowPath(json["flowPath"].asString());
    }
}

const std::vector<AsterCtpAddress>& AsterCtpConfig::addresses() const noexcept
{
    return m_addresses;
}

void AsterCtpConfig::addAddress(const AsterCtpAddress& address)
{
    if (std::find(m_addresses.begin(), m_addresses.end(), address) == m_addresses.end())
    {
        m_addresses.push_back(address);
    }
}

void AsterCtpConfig::setAddresses(const std::vector<AsterCtpAddress>& addresses)
{
    std::vector<AsterCtpAddress> selected;
    selected.reserve(addresses.size());
    for (const AsterCtpAddress& address : addresses)
    {
        if (std::find(selected.begin(), selected.end(), address) == selected.end())
        {
            selected.push_back(address);
        }
    }
    m_addresses.swap(selected);
}

const AsterCtpAddress* AsterCtpConfig::nameServer() const noexcept
{
    return m_nameServer ? &*m_nameServer : nullptr;
}

void AsterCtpConfig::setNameServer(const AsterCtpAddress& nameServer)
{
    m_nameServer = nameServer;
}

void AsterCtpConfig::clearNameServer() noexcept
{
    m_nameServer.reset();
}

const AsterFensUserInfo* AsterCtpConfig::fensUserInfo() const noexcept
{
    return m_fensUserInfo ? &*m_fensUserInfo : nullptr;
}

void AsterCtpConfig::setFensUserInfo(const AsterFensUserInfo& fensUserInfo)
{
    m_fensUserInfo = fensUserInfo;
}

void AsterCtpConfig::clearFensUserInfo() noexcept
{
    m_fensUserInfo.reset();
}

const std::string& AsterCtpConfig::flowPath() const noexcept
{
    return m_flowPath;
}

void AsterCtpConfig::setFlowPath(const std::string& flowPath)
{
    m_flowPath = flowPath;
}

AsterError AsterCtpConfig::validateConnection() const
{
    if (m_addresses.empty())
    {
        return AsterError(-1, "缺少CTP 前置地址");
    }
    for (const AsterCtpAddress& address : m_addresses)
    {
        if (!address.isValid())
        {
            return AsterError(-1, "CTP 前置地址无效");
        }
        if (address.protocol() != m_addresses.front().protocol())
        {
            return AsterError(-1, "CTP 前置地址不能混用 TCP 和 UDP");
        }
    }
    if (m_nameServer && !m_nameServer->isValid())
    {
        return AsterError(-1, "CTP 名字服务器地址无效");
    }
    if (m_fensUserInfo && !m_nameServer)
    {
        return AsterError(-1, "配置 FENS 用户信息时需要指定名字服务器");
    }
    if (m_fensUserInfo && !m_fensUserInfo->isValid())
    {
        return AsterError(-1, "CTP FENS 用户信息无效");
    }
    if (m_flowPath.find('\0') != std::string::npos)
    {
        return AsterError(-1, "CTP 流文件目录包含空字符");
    }
    return AsterError();
}

bool AsterCtpConfig::isConnectionEmpty() const noexcept
{
    return m_addresses.empty() && !m_nameServer && m_flowPath.empty() && !m_fensUserInfo;
}
