#include <iostream>
#include <limits>

#include "asterrcamsproductmargin.h"

/**
 * @brief 检查RCAMS 投资者组合产品风险及保证金的字段、有效性与重置行为。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    {
        AsterRcamsProductMargin item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setExchangeCode("X1");
        item.setBrokerId("X2");
        item.setInvestorId("X3");
        item.setCombinationProductCode("X4");
        item.setHedgeFlag(Aster::HedgeFlag::Hedge);
        item.setProductGroupId("X6");
        item.setRiskBeforeDiscount(7.125);
        item.setIntraInstrumentRisk(8.125);
        item.setBuyPositionRisk(9.125);
        item.setSellPositionRisk(10.125);
        item.setIntraProductRisk(11.125);
        item.setNetRisk(-0.25);
        item.setInterProductRisk(13.125);
        item.setShortOptionRiskAdjustment(-0.25);
        item.setOptionRoyalty(15.125);
        item.setLargeSideCloseFrozenMargin(16.125);
        item.setCombinationCloseFrozenMargin(17.125);
        item.setCloseFrozenMargin(18.125);
        item.setLargeSideOpenFrozenMargin(19.125);
        item.setDeliveryOpenFrozenMargin(20.125);
        item.setOpenFrozenMargin(21.125);
        item.setFrozenMargin(22.125);
        item.setLargeSideExchangeMargin(23.125);
        item.setDeliveryExchangeMargin(24.125);
        item.setCombinationExchangeMargin(25.125);
        item.setExchangeMargin(26.125);
        item.setMargin(27.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.exchangeCode() != "X1" ||
            item.brokerId() != "X2" ||
            item.investorId() != "X3" ||
            item.combinationProductCode() != "X4" ||
            item.hedgeFlag() != Aster::HedgeFlag::Hedge ||
            item.productGroupId() != "X6" ||
            item.riskBeforeDiscount() != 7.125 ||
            item.intraInstrumentRisk() != 8.125 ||
            item.buyPositionRisk() != 9.125 ||
            item.sellPositionRisk() != 10.125 ||
            item.intraProductRisk() != 11.125 ||
            item.netRisk() != -0.25 ||
            item.interProductRisk() != 13.125 ||
            item.shortOptionRiskAdjustment() != -0.25 ||
            item.optionRoyalty() != 15.125 ||
            item.largeSideCloseFrozenMargin() != 16.125 ||
            item.combinationCloseFrozenMargin() != 17.125 ||
            item.closeFrozenMargin() != 18.125 ||
            item.largeSideOpenFrozenMargin() != 19.125 ||
            item.deliveryOpenFrozenMargin() != 20.125 ||
            item.openFrozenMargin() != 21.125 ||
            item.frozenMargin() != 22.125 ||
            item.largeSideExchangeMargin() != 23.125 ||
            item.deliveryExchangeMargin() != 24.125 ||
            item.combinationExchangeMargin() != 25.125 ||
            item.exchangeMargin() != 26.125 ||
            item.margin() != 27.125)
        {
            std::cerr << "RCAMS 投资者组合产品风险及保证金字段错误（150）\n";
            return 1;
        }
        const AsterRcamsProductMargin original = item;
        item.setMargin(std::numeric_limits<double>::infinity());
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
