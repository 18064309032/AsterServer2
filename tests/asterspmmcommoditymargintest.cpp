#include <iostream>
#include <limits>

#include "asterspmmcommoditymargin.h"

/**
 * @brief 检查SPMM 投资者商品组风险及保证金的字段、有效性与重置行为。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    {
        AsterSpmmCommodityMargin item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setExchangeCode("X1");
        item.setBrokerId("X2");
        item.setInvestorId("X3");
        item.setCommodityId("X4");
        item.setMarginBeforeDiscount(5.125);
        item.setMarginNoDiscount(6.125);
        item.setLongPositionRisk(7.125);
        item.setLongOpenFrozenRisk(8.125);
        item.setLongCloseFrozenRisk(9.125);
        item.setShortPositionRisk(10.125);
        item.setShortOpenFrozenRisk(11.125);
        item.setShortCloseFrozenRisk(12.125);
        item.setIntraCommodityRate(13.125);
        item.setOptionDiscountRate(14.125);
        item.setPositionDiscount(15.125);
        item.setOpenFrozenDiscount(16.125);
        item.setNetRisk(-0.25);
        item.setCloseFrozenMargin(18.125);
        item.setFrozenCommission(19.125);
        item.setCommission(20.125);
        item.setFrozenCash(21.125);
        item.setCashIn(-0.25);
        item.setStrikeFrozenMargin(23.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.exchangeCode() != "X1" ||
            item.brokerId() != "X2" ||
            item.investorId() != "X3" ||
            item.commodityId() != "X4" ||
            item.marginBeforeDiscount() != 5.125 ||
            item.marginNoDiscount() != 6.125 ||
            item.longPositionRisk() != 7.125 ||
            item.longOpenFrozenRisk() != 8.125 ||
            item.longCloseFrozenRisk() != 9.125 ||
            item.shortPositionRisk() != 10.125 ||
            item.shortOpenFrozenRisk() != 11.125 ||
            item.shortCloseFrozenRisk() != 12.125 ||
            item.intraCommodityRate() != 13.125 ||
            item.optionDiscountRate() != 14.125 ||
            item.positionDiscount() != 15.125 ||
            item.openFrozenDiscount() != 16.125 ||
            item.netRisk() != -0.25 ||
            item.closeFrozenMargin() != 18.125 ||
            item.frozenCommission() != 19.125 ||
            item.commission() != 20.125 ||
            item.frozenCash() != 21.125 ||
            item.cashIn() != -0.25 ||
            item.strikeFrozenMargin() != 23.125)
        {
            std::cerr << "SPMM 投资者商品组风险及保证金字段错误（139）\n";
            return 1;
        }
        const AsterSpmmCommodityMargin original = item;
        item.setNetRisk(std::numeric_limits<double>::infinity());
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
