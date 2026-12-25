#include <iostream>
#include <string>

#include "asterfensuserinfo.h"

/**
 * @brief 检查 FENS 注册字段、登录模式和编码字节边界。
 *
 * @return 全部通过返回零，失败时输出场景并返回一。
 */
int main()
{
    AsterFensUserInfo item;
    if (!item.isEmpty() || !item.isValid() || item.loginMode() != AsterFensUserInfo::LoginMode::Trade)
    {
        std::cerr << "FENS 默认状态错误\n";
        return 1;
    }
    item.setLoginMode(AsterFensUserInfo::LoginMode::Transfer);
    if (item.isEmpty() || item.loginMode() != AsterFensUserInfo::LoginMode::Transfer)
    {
        std::cerr << "FENS 登录模式设置错误\n";
        return 1;
    }
    item.setBrokerId("9999");
    item.setUserId("user");
    if (!item.isValid() || item.brokerId() != "9999" || item.userId() != "user")
    {
        std::cerr << "FENS 编码设置错误\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty() || !item.brokerId().empty() || !item.userId().empty() || item.loginMode() != AsterFensUserInfo::LoginMode::Trade)
    {
        std::cerr << "FENS 清空后未恢复默认状态\n";
        return 1;
    }

    const AsterFensUserInfo user("9999", "user");
    if (user.isEmpty() || !user.isValid() || user.brokerId() != "9999" || user.userId() != "user" ||
        user.loginMode() != AsterFensUserInfo::LoginMode::Trade)
    {
        std::cerr << "FENS 交易用户字段错误\n";
        return 1;
    }

    const AsterFensUserInfo limit(std::string(10, 'a'), std::string(15, 'b'), AsterFensUserInfo::LoginMode::Transfer);
    if (!limit.isValid() || limit.loginMode() != AsterFensUserInfo::LoginMode::Transfer ||
        !AsterFensUserInfo("", "", AsterFensUserInfo::LoginMode::Trade).isValid())
    {
        std::cerr << "FENS 编码边界或转账模式错误\n";
        return 1;
    }

    if (AsterFensUserInfo(std::string(11, 'a'), "user", AsterFensUserInfo::LoginMode::Trade).isValid() ||
        AsterFensUserInfo("9999", std::string(16, 'b'), AsterFensUserInfo::LoginMode::Trade).isValid() ||
        AsterFensUserInfo(std::string("a\0b", 3), "user", AsterFensUserInfo::LoginMode::Trade).isValid() ||
        AsterFensUserInfo("9999", std::string("a\0b", 3), AsterFensUserInfo::LoginMode::Trade).isValid() ||
        AsterFensUserInfo("9999", "user", static_cast<AsterFensUserInfo::LoginMode>(2)).isValid())
    {
        std::cerr << "FENS 无效字段未被拒绝\n";
        return 1;
    }
    return 0;
}
