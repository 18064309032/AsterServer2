#include <fstream>
#include <stdexcept>
#include <string>

#include <json/json.h>

#include "astermdconfig.h"
#include "astertdconfig.h"

/**
 * @brief 验证 JSON 格式错误能定位到具体字段。
 *
 * @param json 错误配置。
 * @param field 预期的字段名称。
 *
 * @return 构造失败且错误包含字段名时返回真。
 */
template<typename Config>
static bool rejects(const Json::Value& json, const std::string& field)
{
    try
    {
        const Config config(json);
        return false;
    }
    catch (const std::invalid_argument& error)
    {
        return std::string(error.what()).find(field) != std::string::npos;
    }
}

/**
 * @brief 离线验证配置模板、默认值、嵌套字段、快照独立性及错误输入。
 *
 * @param argc 启动参数数量。
 * @param argv 第一个参数指定配置文件。
 *
 * @return 全部通过返回零，否则返回失败的检查编号。
 */
int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        return 1;
    }
    std::ifstream file(argv[1]);
    Json::Value root;
    if (!file || !(file >> root))
    {
        return 2;
    }
    const Json::Value& custom = root["custom_config"];
    if (!AsterMdConfig(custom["market"]).isValid() || !AsterTdConfig(custom["trade"]).isValid())
    {
        return 3;
    }

    Json::Value connection(Json::objectValue);
    connection["addresses"].append("tcp://localhost:1001");
    const AsterMdConfig mdDefaults(connection);
    Json::Value trade(connection);
    trade["privateTopic"] = 2;
    trade["publicTopic"] = 2;
    const AsterTdConfig tdDefaults(trade);
    if (mdDefaults.isMulticast() || mdDefaults.nameServer() || mdDefaults.fensUserInfo() ||
        !mdDefaults.flowPath().empty() || tdDefaults.privateTopic() != AsterTdConfig::ResumeType::Quick ||
        tdDefaults.publicTopic() != AsterTdConfig::ResumeType::Quick || !tdDefaults.tradingDate().isNull() ||
        tdDefaults.clientPort() != 0)
    {
        return 4;
    }

    Json::Value market(connection);
    market["addresses"].append("tcp://localhost:1002");
    market["addresses"].append("tcp://localhost:1001");
    market["flowPath"] = "./md/";
    market["nameServer"] = "tcp://localhost:1234";
    market["multicast"] = true;
    Json::Value& fens = market["fensUserInfo"];
    fens["brokerId"] = "9999";
    fens["userId"] = "0001";
    if (AsterFensUserInfo(fens).loginMode() != AsterFensUserInfo::LoginMode::Trade)
    {
        return 5;
    }
    fens["loginMode"] = "Transfer";
    const AsterMdConfig md(market);
    fens["userId"] = "changed";
    if (!md.isValid() || md.addresses().size() != 2 || md.addresses()[1] != AsterCtpAddress("tcp://localhost:1002") ||
        !md.isMulticast() || md.flowPath() != "./md/" || !md.nameServer() ||
        *md.nameServer() != AsterCtpAddress("tcp://localhost:1234") || !md.fensUserInfo() ||
        md.fensUserInfo()->brokerId() != "9999" || md.fensUserInfo()->userId() != "0001" ||
        md.fensUserInfo()->loginMode() != AsterFensUserInfo::LoginMode::Transfer)
    {
        return 6;
    }

    trade["privateTopic"] = 1;
    trade["publicTopic"] = 3;
    trade["brokerId"] = "9999";
    trade["userId"] = "0002";
    trade["investorId"] = "0003";
    trade["appId"] = "example";
    trade["authCode"] = "test";
    trade["tradingDate"] = "20240229";
    trade["userProductInfo"] = "product";
    trade["interfaceProductInfo"] = "interface";
    trade["protocolInfo"] = "protocol";
    trade["macAddress"] = "00:11:22:33:44:55";
    trade["loginRemark"] = "remark";
    trade["clientPort"] = 1234;
    trade["clientIpAddress"] = "127.0.0.1";
    const AsterTdConfig td(trade);
    if (!td.isValid() || td.privateTopic() != AsterTdConfig::ResumeType::Resume ||
        td.publicTopic() != AsterTdConfig::ResumeType::None || td.brokerId() != "9999" ||
        td.userId() != "0002" || td.investorId() != "0003" || td.appId() != "example" ||
        td.authCode() != "test" || td.tradingDate() != AsterDate(2024, 2, 29) ||
        td.userProductInfo() != "product" || td.interfaceProductInfo() != "interface" ||
        td.protocolInfo() != "protocol" || td.macAddress() != "00:11:22:33:44:55" ||
        td.loginRemark() != "remark" || td.clientPort() != 1234 || td.clientIpAddress() != "127.0.0.1")
    {
        return 7;
    }
    trade["privateTopic"] = 3;
    if (AsterTdConfig(trade).isValid())
    {
        return 8;
    }
    trade["privateTopic"] = 0;
    if (AsterTdConfig(trade).privateTopic() != AsterTdConfig::ResumeType::Restart)
    {
        return 9;
    }
    trade["tradingDate"] = "20250229";
    fens["loginMode"] = "invalid";
    if (AsterTdConfig(trade).tradingDate().isValid() || !rejects<AsterMdConfig>(market, "loginMode"))
    {
        return 10;
    }
    trade["tradingDate"] = "";
    market = connection;
    market["multicast"] = "false";
    if (!rejects<AsterMdConfig>(market, "multicast"))
    {
        return 11;
    }
    trade["publicTopic"] = 4;
    if (AsterTdConfig(trade).isValid())
    {
        return 14;
    }
    trade["publicTopic"] = 2;
    trade["clientPort"] = 65536;
    connection["addresses"] = "tcp://localhost:1001";
    return !AsterTdConfig(trade).isValid() && rejects<AsterMdConfig>(connection, "addresses") ? 0 : 12;
}
