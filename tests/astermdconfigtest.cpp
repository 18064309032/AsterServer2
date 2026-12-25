#include <iostream>
#include <string>
#include <vector>

#include "astermdconfig.h"

/**
 * @brief 验证行情启动参数的组合约束、值复制及清空行为。
 *
 * @return 全部通过返回零，失败时输出具体场景并返回一。
 */
int main()
{
    const AsterCtpAddress first("tcp://localhost:1001");
    const AsterCtpAddress second("tcp://localhost:1002");
    const AsterCtpAddress udp("udp://localhost:1003");
    AsterMdConfig config;
    if (!config.isEmpty() || config.isValid() || config.isUdp() || config.isMulticast())
    {
        std::cerr << "行情配置默认状态错误\n";
        return 1;
    }

    config.addAddress(second);
    config.addAddress(first);
    config.addAddress(second);
    const std::vector<AsterCtpAddress> expected{second, first};
    if (config.validate() || config.isEmpty() || config.isUdp() || config.addresses() != expected)
    {
        std::cerr << "行情前置顺序或去重错误\n";
        return 1;
    }
    config.addAddress(udp);
    if (config.isValid() || AsterMdConfig(AsterCtpAddress("invalid")).isValid())
    {
        std::cerr << "未拒绝混合协议或无效前置\n";
        return 1;
    }

    config.setAddresses(std::vector<AsterCtpAddress>{udp, udp});
    config.setAddresses(config.addresses());
    config.setMulticast(true);
    config.setFlowPath("flow/md/");
    if (!config.isValid() || !config.isUdp() || !config.isMulticast() || config.flowPath() != "flow/md/" ||
        config.addresses().size() != 1 || config.addresses().front() != udp)
    {
        std::cerr << "组播配置或批量替换错误\n";
        return 1;
    }

    AsterFensUserInfo user("9999", "user");
    config.setFensUserInfo(user);
    user.clear();
    if (config.isValid())
    {
        std::cerr << "缺少名字服务器时接受了 FENS 信息\n";
        return 1;
    }
    config.setNameServer(AsterCtpAddress("invalid"));
    if (config.isValid())
    {
        std::cerr << "未拒绝无效名字服务器\n";
        return 1;
    }
    config.setNameServer(first);
    if (config.validate() || !config.isUdp() || !config.nameServer() || *config.nameServer() != first ||
        !config.fensUserInfo() || config.fensUserInfo()->userId() != "user")
    {
        std::cerr << "名字服务器配置或 FENS 用户复制错误\n";
        return 1;
    }
    config.setFensUserInfo(AsterFensUserInfo(std::string(11, 'a'), "user"));
    if (config.isValid())
    {
        std::cerr << "未拒绝无效 FENS 信息\n";
        return 1;
    }
    config.clearFensUserInfo();
    config.clearNameServer();
    if (!config.isValid() || config.nameServer() || config.fensUserInfo())
    {
        std::cerr << "清除名字服务器或 FENS 信息失败\n";
        return 1;
    }
    config.setFlowPath(std::string("a\0b", 3));
    if (config.isValid())
    {
        std::cerr << "未拒绝含空字符的流文件目录\n";
        return 1;
    }
    config.clear();
    if (!config.isEmpty() || config.isValid() || !AsterMdConfig(first).isValid())
    {
        std::cerr << "清空配置或单前置构造错误\n";
        return 1;
    }
    return 0;
}
