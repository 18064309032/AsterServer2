#include <stdexcept>

#include <drogon/utils/Utilities.h>

#include "asterserverconfig.h"

AsterServerConfig::AsterServerConfig()
    : m_environment(Environment::Server)
    , m_activeAccountId(0)
    , m_mdFlowPath()
    , m_mdUseUdp(false)
    , m_mdMulticast(false)
    , m_tdFlowPath()
    , m_tdPrivateTopic(TopicMode::None)
    , m_tdPublicTopic(TopicMode::None)
    , m_interfaceProductInfo()
    , m_protocolInfo()
    , m_loginRemark()
{
}

AsterServerConfig::AsterServerConfig(const Json::Value& custom, const std::filesystem::path& baseDirectory)
    : AsterServerConfig()
{
    if (!custom.isObject())
    {
        throw std::invalid_argument("custom_config 必须为对象");
    }
    if (!baseDirectory.is_absolute())
    {
        throw std::invalid_argument("配置基准目录必须是绝对路径");
    }

    const std::string environment = requireField(custom, "environment", Json::stringValue, "custom_config").asString();
    if (environment == "server")
    {
        m_environment = Environment::Server;
    }
    else if (environment == "test")
    {
        m_environment = Environment::Test;
    }
    else
    {
        throw std::invalid_argument("custom_config.environment 只允许 server 或 test");
    }

    const Json::Value& accountId = custom["activeAccountId"];
    if ((accountId.type() != Json::intValue && accountId.type() != Json::uintValue) ||
        !accountId.isInt64() || accountId.asInt64() < 0)
    {
        throw std::invalid_argument("custom_config.activeAccountId 必须为非负的 64 位有符号整数");
    }
    m_activeAccountId = accountId.asInt64();
    if (m_environment == Environment::Test)
    {
        if (m_activeAccountId != 0 || requireField(custom, "trading", Json::booleanValue, "custom_config").asBool())
        {
            throw std::invalid_argument("离线测试配置禁止选用交易账户或启用交易");
        }
        if (requireField(custom, "database", Json::stringValue, "custom_config").asString() != "asterserver_test")
        {
            throw std::invalid_argument("离线测试配置必须指定独立测试库 asterserver_test");
        }
    }

    const Json::Value& ctp = requireField(custom, "ctp", Json::objectValue, "custom_config");
    const Json::Value& market = requireField(ctp, "market", Json::objectValue, "custom_config.ctp");
    const Json::Value& trade = requireField(ctp, "trade", Json::objectValue, "custom_config.ctp");
    m_mdFlowPath = readFlowPath(market, "custom_config.ctp.market", baseDirectory);
    m_mdUseUdp = requireField(market, "useUdp", Json::booleanValue, "custom_config.ctp.market").asBool();
    m_mdMulticast = requireField(market, "multicast", Json::booleanValue, "custom_config.ctp.market").asBool();
    m_tdFlowPath = readFlowPath(trade, "custom_config.ctp.trade", baseDirectory);
    m_tdPrivateTopic = readTopic(trade, "privateTopic");
    m_tdPublicTopic = readTopic(trade, "publicTopic");
    m_interfaceProductInfo = requireField(ctp, "interfaceProductInfo", Json::stringValue, "custom_config.ctp").asString();
    m_protocolInfo = requireField(ctp, "protocolInfo", Json::stringValue, "custom_config.ctp").asString();
    m_loginRemark = requireField(ctp, "loginRemark", Json::stringValue, "custom_config.ctp").asString();
}

AsterServerConfig::Environment AsterServerConfig::environment() const noexcept
{
    return m_environment;
}

std::int64_t AsterServerConfig::activeAccountId() const noexcept
{
    return m_activeAccountId;
}

const std::filesystem::path& AsterServerConfig::mdFlowPath() const noexcept
{
    return m_mdFlowPath;
}

bool AsterServerConfig::mdUseUdp() const noexcept
{
    return m_mdUseUdp;
}

bool AsterServerConfig::mdMulticast() const noexcept
{
    return m_mdMulticast;
}

const std::filesystem::path& AsterServerConfig::tdFlowPath() const noexcept
{
    return m_tdFlowPath;
}

AsterServerConfig::TopicMode AsterServerConfig::tdPrivateTopic() const noexcept
{
    return m_tdPrivateTopic;
}

AsterServerConfig::TopicMode AsterServerConfig::tdPublicTopic() const noexcept
{
    return m_tdPublicTopic;
}

const std::string& AsterServerConfig::interfaceProductInfo() const noexcept
{
    return m_interfaceProductInfo;
}

const std::string& AsterServerConfig::protocolInfo() const noexcept
{
    return m_protocolInfo;
}

const std::string& AsterServerConfig::loginRemark() const noexcept
{
    return m_loginRemark;
}

const Json::Value& AsterServerConfig::requireField(const Json::Value& parent, const char* key, Json::ValueType type, const char* section)
{
    const Json::Value& field = parent[key];
    if (field.type() != type)
    {
        throw std::invalid_argument(std::string(section) + "." + key + " 缺失或配置类型错误");
    }
    if (type == Json::stringValue && field.asString().find('\0') != std::string::npos)
    {
        throw std::invalid_argument(std::string(section) + "." + key + " 包含空字符");
    }
    return field;
}

std::filesystem::path AsterServerConfig::readFlowPath(const Json::Value& section, const char* name, const std::filesystem::path& baseDirectory)
{
    const std::string path = requireField(section, "flowPath", Json::stringValue, name).asString();
    if (path.find_first_not_of(" \t\r\n") == std::string::npos)
    {
        throw std::invalid_argument(std::string(name) + ".flowPath 不能为空");
    }
    const std::filesystem::path directory(drogon::utils::toWidePath(path));
    if (directory.empty() || (!directory.is_absolute() && directory.has_root_path()))
    {
        throw std::invalid_argument(std::string(name) + ".flowPath 必须为完整绝对路径或普通相对路径");
    }
    return (baseDirectory / directory).lexically_normal();
}

AsterServerConfig::TopicMode AsterServerConfig::readTopic(const Json::Value& trade, const char* key)
{
    const std::string mode = requireField(trade, key, Json::stringValue, "custom_config.ctp.trade").asString();
    if (mode == "restart")
    {
        return TopicMode::Restart;
    }
    if (mode == "resume")
    {
        return TopicMode::Resume;
    }
    if (mode == "quick")
    {
        return TopicMode::Quick;
    }
    if (mode == "none")
    {
        return TopicMode::None;
    }
    throw std::invalid_argument(std::string("custom_config.ctp.trade.") + key + " 只允许 restart、resume、quick 或 none");
}
