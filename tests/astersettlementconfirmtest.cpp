#include <iostream>

#include "astersettlementconfirm.h"

/**
 * @brief 检查结算确认记录的字段读写、边界和副本独立性。
 *
 * @return 全部通过返回零，失败返回一。
 */
int main()
{
    AsterSettlementConfirm item;
    if (!item.isEmpty() || item.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    item.setBrokerId("9999");
    item.setInvestorId("INV01");
    item.setAccountId("A001");
    item.setCurrency("CNY");
    item.setSettlementId(7);
    item.setConfirmDate(AsterDate(2026, 12, 24));
    item.setConfirmTime(AsterTime(21, 5));
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "完整回报被拒绝\n";
        return 1;
    }
    if (item.brokerId() != "9999" || item.investorId() != "INV01" || item.accountId() != "A001" ||
        item.currency() != "CNY" || item.settlementId() != 7 ||
        item.confirmDate() != AsterDate(2026, 12, 24) ||
        item.confirmTime() != AsterTime(21, 5))
    {
        std::cerr << "字段回读错误\n";
        return 1;
    }
    const AsterSettlementConfirm copy = item;
    item.setConfirmTime(AsterTime());
    if (item.isValid())
    {
        std::cerr << "缺少确认时间校验错误\n";
        return 1;
    }
    item.setConfirmTime(AsterTime(0, 0));
    if (!item.isValid())
    {
        std::cerr << "午夜确认校验错误\n";
        return 1;
    }
    item.setCurrency("USDT");
    if (item.isValid())
    {
        std::cerr << "超长币种校验错误\n";
        return 1;
    }
    item.setCurrency("");
    if (!item.isValid())
    {
        std::cerr << "缺省币种校验错误\n";
        return 1;
    }
    item.setConfirmDate(AsterDate());
    if (item.isValid())
    {
        std::cerr << "缺少确认日期校验错误\n";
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
