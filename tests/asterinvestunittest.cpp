#include <iostream>

#include "asterinvestunit.h"

/**
 * @brief 验证投资者的投资单元及资金和费率归属的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterInvestUnit item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    item.setBrokerId("B");
    item.setInvestorId("I");
    item.setInvestUnitId("U");
    item.setAccountId("A");
    item.setCurrency("CNY");
    if (!item.isValid() ||
        item.isEmpty() ||
        item.brokerId() != "B" ||
        item.investorId() != "I" ||
        item.investUnitId() != "U" ||
        item.accountId() != "A" ||
        item.currency() != "CNY")
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterInvestUnit original = item;
    item.setInvestUnitId("");
    if (item.isValid() ||
        !original.isValid())
    {
        std::cerr << "异常输入校验或副本隔离失败\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "重置后仍有数据\n";
        return 1;
    }
    return 0;
}
