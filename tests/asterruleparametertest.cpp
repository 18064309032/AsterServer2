#include <iostream>
#include <limits>

#include "asterruleparameter.h"

/**
 * @brief 检查RULE 合约、品种内及跨品种参数的字段、有效性与重置行为。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    {
        AsterRuleParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterRuleParameter::Kind::Instrument);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setNativeInstrumentCode("X4");
        item.setInstrumentClass(AsterRuleParameter::InstrumentClass::Usual);
        item.setStandardInstrumentCode("X6");
        item.setBuySpeculationRatio(7.125);
        item.setSellSpeculationRatio(8.125);
        item.setBuyHedgeRatio(9.125);
        item.setSellHedgeRatio(10.125);
        item.setBuyAddOnMargin(11.125);
        item.setSellAddOnMargin(12.125);
        item.setCommodityGroupId(0);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterRuleParameter::Kind::Instrument ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.nativeInstrumentCode() != "X4" ||
            item.instrumentClass() != AsterRuleParameter::InstrumentClass::Usual ||
            item.standardInstrumentCode() != "X6" ||
            item.buySpeculationRatio() != 7.125 ||
            item.sellSpeculationRatio() != 8.125 ||
            item.buyHedgeRatio() != 9.125 ||
            item.sellHedgeRatio() != 10.125 ||
            item.buyAddOnMargin() != 11.125 ||
            item.sellAddOnMargin() != 12.125 ||
            item.commodityGroupId() != 0)
        {
            std::cerr << "RULE 合约、品种内及跨品种参数字段错误（151）\n";
            return 1;
        }
        const AsterRuleParameter original = item;
        item.setBuyHedgeRatio(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setStandardInstrumentMargin(0.0);
        if (item.isValid())
        {
            std::cerr << "不应接受其他分支残留的零值\n";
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
    {
        AsterRuleParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterRuleParameter::Kind::Intra);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setStandardInstrumentCode("X4");
        item.setProductFamilyCode("X5");
        item.setStandardInstrumentMargin(6.125);
        item.setUsualIntraRate(7.125);
        item.setDeliveryIntraRate(8.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterRuleParameter::Kind::Intra ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.standardInstrumentCode() != "X4" ||
            item.productFamilyCode() != "X5" ||
            item.standardInstrumentMargin() != 6.125 ||
            item.usualIntraRate() != 7.125 ||
            item.deliveryIntraRate() != 8.125)
        {
            std::cerr << "RULE 合约、品种内及跨品种参数字段错误（152）\n";
            return 1;
        }
        const AsterRuleParameter original = item;
        item.setStandardInstrumentMargin(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setBuySpeculationRatio(0.0);
        if (item.isValid())
        {
            std::cerr << "不应接受其他分支残留的零值\n";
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
    {
        AsterRuleParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterRuleParameter::Kind::Inter);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setCommodityGroupId(0);
        item.setSpreadId(0);
        item.setInterRate(6.125);
        item.setFirstProductFamilyCode("X7");
        item.setSecondProductFamilyCode("X8");
        item.setFirstLegFactor(9);
        item.setSecondLegFactor(10);
        item.setCommodityGroupName("X11");
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterRuleParameter::Kind::Inter ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.commodityGroupId() != 0 ||
            item.spreadId() != 0 ||
            item.interRate() != 6.125 ||
            item.firstProductFamilyCode() != "X7" ||
            item.secondProductFamilyCode() != "X8" ||
            item.firstLegFactor() != 9 ||
            item.secondLegFactor() != 10 ||
            item.commodityGroupName() != "X11")
        {
            std::cerr << "RULE 合约、品种内及跨品种参数字段错误（153）\n";
            return 1;
        }
        const AsterRuleParameter original = item;
        item.setInterRate(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setBuySpeculationRatio(0.0);
        if (item.isValid())
        {
            std::cerr << "不应接受其他分支残留的零值\n";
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
