#include <iostream>
#include <string>

#include "astersettlementinfo.h"

/**
 * @brief 检查结算单的一个原始字节片段的字段读写、边界和副本独立性。
 *
 * @return 全部通过返回零，失败返回一。
 */
int main()
{
    AsterSettlementInfo item;
    if (!item.isEmpty() || item.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    item.setTradingDate(AsterDate(2026, 12, 25));
    item.setBrokerId("9999");
    item.setInvestorId("INV01");
    item.setAccountId("A001");
    item.setCurrency("CNY");
    item.setSettlementId(7);
    item.setSequence(2);
    item.setContent(std::string("a\x81", 2));
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "完整回报被拒绝\n";
        return 1;
    }
    if (item.tradingDate() != AsterDate(2026, 12, 25) || item.brokerId() != "9999" ||
        item.investorId() != "INV01" || item.accountId() != "A001" ||
        item.currency() != "CNY" || item.settlementId() != 7 || item.sequence() != 2 ||
        item.content() != std::string("a\x81", 2))
    {
        std::cerr << "字段回读错误\n";
        return 1;
    }
    const AsterSettlementInfo copy = item;
    item.setContent("");
    if (item.isValid())
    {
        std::cerr << "空片段校验错误\n";
        return 1;
    }
    item.setContent("first");
    if (!item.isValid())
    {
        std::cerr << "恢复片段校验错误\n";
        return 1;
    }
    item.setSequence(-1);
    if (item.isValid())
    {
        std::cerr << "负序号校验错误\n";
        return 1;
    }
    item.setSequence(0);
    if (!item.isValid())
    {
        std::cerr << "零序号校验错误\n";
        return 1;
    }
    item.setSettlementId(-1);
    if (item.isValid())
    {
        std::cerr << "负结算编号校验错误\n";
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
