#include <iostream>
#include <limits>

#include "asterspmmgroupmargin.h"

/**
 * @brief 检查SPMM 投资者商品群风险及保证金的字段、有效性与重置行为。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    {
        AsterSpmmGroupMargin item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setExchangeCode("X1");
        item.setBrokerId("X2");
        item.setInvestorId("X3");
        item.setCommodityGroupId("X4");
        item.setMarginBeforeDiscount(5.125);
        item.setMarginNoDiscount(6.125);
        item.setLongRisk(7.125);
        item.setShortRisk(8.125);
        item.setCloseFrozenMargin(9.125);
        item.setInterCommodityRate(10.125);
        item.setMinimumMarginRatio(11.125);
        item.setAdjustRatio(12.125);
        item.setIntraCommodityDiscount(13.125);
        item.setInterCommodityDiscount(14.125);
        item.setExchangeMargin(15.125);
        item.setInvestorMargin(16.125);
        item.setFrozenCommission(17.125);
        item.setCommission(18.125);
        item.setFrozenCash(19.125);
        item.setCashIn(-0.25);
        item.setStrikeFrozenMargin(21.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.exchangeCode() != "X1" ||
            item.brokerId() != "X2" ||
            item.investorId() != "X3" ||
            item.commodityGroupId() != "X4" ||
            item.marginBeforeDiscount() != 5.125 ||
            item.marginNoDiscount() != 6.125 ||
            item.longRisk() != 7.125 ||
            item.shortRisk() != 8.125 ||
            item.closeFrozenMargin() != 9.125 ||
            item.interCommodityRate() != 10.125 ||
            item.minimumMarginRatio() != 11.125 ||
            item.adjustRatio() != 12.125 ||
            item.intraCommodityDiscount() != 13.125 ||
            item.interCommodityDiscount() != 14.125 ||
            item.exchangeMargin() != 15.125 ||
            item.investorMargin() != 16.125 ||
            item.frozenCommission() != 17.125 ||
            item.commission() != 18.125 ||
            item.frozenCash() != 19.125 ||
            item.cashIn() != -0.25 ||
            item.strikeFrozenMargin() != 21.125)
        {
            std::cerr << "SPMM 投资者商品群风险及保证金字段错误（140）\n";
            return 1;
        }
        const AsterSpmmGroupMargin original = item;
        item.setInvestorMargin(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setInvestorId("");
        if (item.isValid())
        {
            std::cerr << "缺少投资者标识\n";
            return 1;
        }
        item.clear();
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "清空后仍有数据\n";
            return 1;
        }
    }
    return 0;
}
