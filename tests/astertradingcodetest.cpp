#include <iostream>

#include "astertradingcode.h"

/**
 * @brief 验证投资者在交易所的交易编码的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterTradingCode item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    item.setBrokerId("B");
    item.setInvestorId("I");
    item.setExchangeCode("EX");
    item.setClientId("C");
    item.setClientType(AsterTradingCode::ClientType::Hedge);
    item.setActive(true);
    if (!item.isValid() ||
        item.isEmpty() ||
        item.brokerId() != "B" ||
        item.investorId() != "I" ||
        item.exchangeCode() != "EX" ||
        item.clientId() != "C" ||
        item.clientType() != AsterTradingCode::ClientType::Hedge ||
        item.isActive() != true)
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterTradingCode original = item;
    item.setClientId("");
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
