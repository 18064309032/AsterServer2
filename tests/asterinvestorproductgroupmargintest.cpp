#include <iostream>

#include "asterinvestorproductgroupmargin.h"

/**
 * @brief 验证投资者品种组保证金、折抵和盈亏明细的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterInvestorProductGroupMargin item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    item.setBrokerId("B");
    item.setInvestorId("I");
    item.setExchangeCode("EX");
    item.setProductGroupId("PG");
    item.setHedgeFlag(Aster::HedgeFlag::Speculation);
    item.setTradingDate(AsterDate(2026, 6, 8));
    item.setMargin(125.0);
    item.setCloseProfit(-8.0);
    item.setLongOffsetAmount(4.0);
    if (!item.isValid() ||
        item.isEmpty() ||
        item.brokerId() != "B" ||
        item.investorId() != "I" ||
        item.exchangeCode() != "EX" ||
        item.productGroupId() != "PG" ||
        item.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        item.tradingDate() != AsterDate(2026, 6, 8) ||
        item.margin() != 125.0 ||
        item.closeProfit() != -8.0 ||
        item.longOffsetAmount() != 4.0)
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterInvestorProductGroupMargin original = item;
    item.setMargin(-1.0);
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
