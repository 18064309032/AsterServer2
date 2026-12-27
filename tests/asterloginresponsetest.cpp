#include <iostream>

#include "asterloginresponse.h"

/**
 * @brief 检查交易登录响应的字段读写、边界和副本独立性。
 *
 * @return 全部通过返回零，失败返回一。
 */
int main()
{
    AsterLoginResponse item;
    if (!item.isEmpty() || item.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    item.setTradingDate(AsterDate(2026, 12, 25));
    item.setLoginTime(AsterTime(20, 59));
    item.setBrokerId("9999");
    item.setUserId("USER01");
    item.setSystemName("CTP");
    item.setSystemVersion("6.7");
    item.setFrontId(3);
    item.setSessionId(-21);
    item.setMaxOrderRef("00000123");
    item.setShfeTime(AsterTime(21, 0, 0));
    item.setDceTime(AsterTime(21, 0, 1));
    item.setCzceTime(AsterTime(21, 0, 2));
    item.setFfexTime(AsterTime(21, 0, 3));
    item.setIneTime(AsterTime(21, 0, 4));
    item.setGfexTime(AsterTime(21, 0, 5));
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "完整回报被拒绝\n";
        return 1;
    }
    if (item.tradingDate() != AsterDate(2026, 12, 25) || item.loginTime() != AsterTime(20, 59) ||
        item.brokerId() != "9999" || item.userId() != "USER01" || item.systemName() != "CTP" ||
        item.systemVersion() != "6.7" || item.frontId() != 3 || item.sessionId() != -21 ||
        item.maxOrderRef() != "00000123" || item.shfeTime() != AsterTime(21, 0, 0) ||
        item.dceTime() != AsterTime(21, 0, 1) || item.czceTime() != AsterTime(21, 0, 2) ||
        item.ffexTime() != AsterTime(21, 0, 3) || item.ineTime() != AsterTime(21, 0, 4) ||
        item.gfexTime() != AsterTime(21, 0, 5))
    {
        std::cerr << "字段回读错误\n";
        return 1;
    }
    const AsterLoginResponse copy = item;
    item.setMaxOrderRef("1234567890123");
    if (item.isValid())
    {
        std::cerr << "超长报单引用校验错误\n";
        return 1;
    }
    item.setMaxOrderRef("");
    if (!item.isValid())
    {
        std::cerr << "缺省报单引用校验错误\n";
        return 1;
    }
    item.setSessionId(0);
    if (item.isValid())
    {
        std::cerr << "缺失会话编号校验错误\n";
        return 1;
    }
    item.setSessionId(21);
    if (!item.isValid())
    {
        std::cerr << "恢复会话编号校验错误\n";
        return 1;
    }
    item.setTradingDate(AsterDate());
    if (item.isValid())
    {
        std::cerr << "缺失交易日校验错误\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty() || item.isValid() || !copy.isValid())
    {
        std::cerr << "清空或副本独立性错误\n";
        return 1;
    }
    return 0;
}
