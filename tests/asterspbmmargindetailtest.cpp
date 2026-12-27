#include <iostream>
#include <limits>

#include "asterspbmmargindetail.h"

/**
 * @brief 检查SPBM 投资者产品族保证金明细的字段、有效性与重置行为。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    {
        AsterSpbmMarginDetail item;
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
        item.setIntraInstrumentMargin(5.125);
        item.setBuyCollectingMargin(6.125);
        item.setSellCollectingMargin(7.125);
        item.setIntraProductMargin(8.125);
        item.setNetMargin(9.125);
        item.setInterProductMargin(10.125);
        item.setSingleMargin(11.125);
        item.setAddOnMargin(12.125);
        item.setDeliveryMargin(13.125);
        item.setCallOptionMinRisk(14.125);
        item.setPutOptionMinRisk(15.125);
        item.setOptionMinRisk(16.125);
        item.setOptionValueOffset(17.125);
        item.setOptionRoyalty(18.125);
        item.setRealOptionValueOffset(19.125);
        item.setMargin(20.125);
        item.setExchangeMargin(21.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.exchangeCode() != "X1" ||
            item.brokerId() != "X2" ||
            item.investorId() != "X3" ||
            item.productFamilyCode() != "X4" ||
            item.intraInstrumentMargin() != 5.125 ||
            item.buyCollectingMargin() != 6.125 ||
            item.sellCollectingMargin() != 7.125 ||
            item.intraProductMargin() != 8.125 ||
            item.netMargin() != 9.125 ||
            item.interProductMargin() != 10.125 ||
            item.singleMargin() != 11.125 ||
            item.addOnMargin() != 12.125 ||
            item.deliveryMargin() != 13.125 ||
            item.callOptionMinRisk() != 14.125 ||
            item.putOptionMinRisk() != 15.125 ||
            item.optionMinRisk() != 16.125 ||
            item.optionValueOffset() != 17.125 ||
            item.optionRoyalty() != 18.125 ||
            item.realOptionValueOffset() != 19.125 ||
            item.margin() != 20.125 ||
            item.exchangeMargin() != 21.125)
        {
            std::cerr << "SPBM 投资者产品族保证金明细字段错误（138）\n";
            return 1;
        }
        const AsterSpbmMarginDetail original = item;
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
