#include <iostream>
#include <limits>

#include "asterruleproductmargin.h"

/**
 * @brief 检查RULE 投资者产品族标准持仓及保证金的字段、有效性与重置行为。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    {
        AsterRuleProductMargin item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setExchangeCode("X1");
        item.setBrokerId("X2");
        item.setInvestorId("X3");
        item.setProductFamilyCode("X4");
        item.setInstrumentClass(AsterRuleParameter::InstrumentClass::NonCombination);
        item.setCommodityGroupId(0);
        item.setBuyStandardPosition(7.125);
        item.setSellStandardPosition(8.125);
        item.setBuyStandardOpenFrozen(9.125);
        item.setSellStandardOpenFrozen(10.125);
        item.setBuyStandardCloseFrozen(11.125);
        item.setSellStandardCloseFrozen(12.125);
        item.setIntraProductStandardPosition(13.125);
        item.setNetStandardPosition(-0.25);
        item.setInterProductStandardPosition(15.125);
        item.setSingleStandardPosition(16.125);
        item.setIntraProductMargin(17.125);
        item.setInterProductMargin(18.125);
        item.setSingleMargin(19.125);
        item.setNonCombinationMargin(20.125);
        item.setAddOnMargin(21.125);
        item.setExchangeMargin(22.125);
        item.setAddOnFrozenMargin(23.125);
        item.setOpenFrozenMargin(24.125);
        item.setCloseFrozenMargin(25.125);
        item.setMargin(26.125);
        item.setFrozenMargin(27.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.exchangeCode() != "X1" ||
            item.brokerId() != "X2" ||
            item.investorId() != "X3" ||
            item.productFamilyCode() != "X4" ||
            item.instrumentClass() != AsterRuleParameter::InstrumentClass::NonCombination ||
            item.commodityGroupId() != 0 ||
            item.buyStandardPosition() != 7.125 ||
            item.sellStandardPosition() != 8.125 ||
            item.buyStandardOpenFrozen() != 9.125 ||
            item.sellStandardOpenFrozen() != 10.125 ||
            item.buyStandardCloseFrozen() != 11.125 ||
            item.sellStandardCloseFrozen() != 12.125 ||
            item.intraProductStandardPosition() != 13.125 ||
            item.netStandardPosition() != -0.25 ||
            item.interProductStandardPosition() != 15.125 ||
            item.singleStandardPosition() != 16.125 ||
            item.intraProductMargin() != 17.125 ||
            item.interProductMargin() != 18.125 ||
            item.singleMargin() != 19.125 ||
            item.nonCombinationMargin() != 20.125 ||
            item.addOnMargin() != 21.125 ||
            item.exchangeMargin() != 22.125 ||
            item.addOnFrozenMargin() != 23.125 ||
            item.openFrozenMargin() != 24.125 ||
            item.closeFrozenMargin() != 25.125 ||
            item.margin() != 26.125 ||
            item.frozenMargin() != 27.125)
        {
            std::cerr << "RULE 投资者产品族标准持仓及保证金字段错误（154）\n";
            return 1;
        }
        const AsterRuleProductMargin original = item;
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
