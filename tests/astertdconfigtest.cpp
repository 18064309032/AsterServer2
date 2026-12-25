#include <iostream>
#include <string>
#include <vector>

#include "astertdconfig.h"

/**
 * @brief 检查交易接入共享参数、TCP 限制、流模式及副本独立性。
 *
 * @return 全部通过返回零，失败时报告具体场景并返回一。
 */
int main()
{
    const AsterCtpAddress first("tcp://localhost:1001");
    const AsterCtpAddress second("tcp://localhost:1002");
    const AsterCtpAddress udp("udp://localhost:1003");
    AsterTdConfig config;
    if (!config.isEmpty() || config.isValid() || config.privateTopic() != AsterTdConfig::ResumeType::Quick ||
        config.publicTopic() != AsterTdConfig::ResumeType::Quick)
    {
        std::cerr << "交易配置默认状态错误\n";
        return 1;
    }
    config.setPublicTopic(AsterTdConfig::ResumeType::None);
    if (config.isEmpty() || AsterTdConfig(udp).isValid() || !AsterTdConfig(first).isValid())
    {
        std::cerr << "交易前置协议或空配置判断错误\n";
        return 1;
    }
    config.setAddresses(std::vector<AsterCtpAddress>{second, first, second});
    config.addAddress(first);
    const std::vector<AsterCtpAddress> expected{second, first};
    if (config.validate() || config.addresses() != expected)
    {
        std::cerr << "交易前置去重或公共流取消配置错误\n";
        return 1;
    }
    config.setPrivateTopic(AsterTdConfig::ResumeType::None);
    if (config.isValid())
    {
        std::cerr << "交易私有流不能取消\n";
        return 1;
    }
    config.setPrivateTopic(AsterTdConfig::ResumeType::Restart);
    config.setPublicTopic(static_cast<AsterTdConfig::ResumeType>(99));
    if (config.isValid())
    {
        std::cerr << "未拒绝未知公共流模式\n";
        return 1;
    }
    config.setPublicTopic(AsterTdConfig::ResumeType::Resume);
    config.setFensUserInfo(AsterFensUserInfo("9999", "user"));
    if (config.isValid())
    {
        std::cerr << "缺少名字服务器时接受了 FENS 配置\n";
        return 1;
    }
    config.setNameServer(udp);
    if (config.isValid())
    {
        std::cerr << "未拒绝 UDP 交易名字服务器\n";
        return 1;
    }
    config.setNameServer(first);
    config.setFlowPath("flow/td/");
    config.setBrokerId("9999");
    config.setUserId("demo");
    config.setInvestorId(std::string(13, 'x'));
    if (config.isValid())
    {
        std::cerr << "未拒绝超长投资者代码\n";
        return 1;
    }
    config.setInvestorId("123456789012");
    config.setAppId("test");
    config.setAuthCode(std::string(17, 'x'));
    if (config.isValid())
    {
        std::cerr << "未拒绝超长认证码\n";
        return 1;
    }
    config.setAuthCode(std::string(16, 'x'));
    config.setTradingDate(AsterDate(2027, 1, 5));
    config.setUserProductInfo("test");
    config.setInterfaceProductInfo("api");
    config.setProtocolInfo("ctp");
    config.setMacAddress("00:11:22:33:44:55");
    config.setLoginRemark("offline");
    config.setClientPort(65536);
    if (config.isValid())
    {
        std::cerr << "未拒绝超出范围的端口\n";
        return 1;
    }
    config.setClientPort(1234);
    config.setClientIpAddress("127.0.0.1");
    const AsterTdConfig copy(config);
    config.clear();
    if (copy.investorId() != "123456789012" ||
        copy.brokerId() != "9999" || copy.userId() != "demo" || copy.appId() != "test" ||
        copy.authCode() != std::string(16, 'x') || copy.tradingDate() != AsterDate(2027, 1, 5) ||
        copy.userProductInfo() != "test" || copy.interfaceProductInfo() != "api" ||
        copy.protocolInfo() != "ctp" || copy.macAddress() != "00:11:22:33:44:55" ||
        copy.loginRemark() != "offline" || copy.clientPort() != 1234 || copy.clientIpAddress() != "127.0.0.1")
    {
        std::cerr << "交易会话配置复制错误\n";
        return 1;
    }
    if (!config.isEmpty() || config.isValid() || !copy.isValid() || !copy.nameServer() || *copy.nameServer() != first ||
        !copy.fensUserInfo() || copy.fensUserInfo()->userId() != "user" || copy.flowPath() != "flow/td/" ||
        copy.privateTopic() != AsterTdConfig::ResumeType::Restart || copy.publicTopic() != AsterTdConfig::ResumeType::Resume)
    {
        std::cerr << "交易配置复制或清空错误\n";
        return 1;
    }
    return 0;
}
