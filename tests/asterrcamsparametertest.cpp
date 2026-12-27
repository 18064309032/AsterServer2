#include <iostream>
#include <limits>

#include "asterrcamsparameter.h"

/**
 * @brief 检查RCAMS 产品、组合产品、跨品种及空头期权调整参数的字段、有效性与重置行为。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    {
        AsterRcamsParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterRcamsParameter::Kind::Instrument);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setProductCode("X4");
        item.setHedgeRate(5.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterRcamsParameter::Kind::Instrument ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.productCode() != "X4" ||
            item.hedgeRate() != 5.125)
        {
            std::cerr << "RCAMS 产品、组合产品、跨品种及空头期权调整参数字段错误（145）\n";
            return 1;
        }
        const AsterRcamsParameter original = item;
        item.setHedgeRate(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setCreditRate(0.0);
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
        AsterRcamsParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterRcamsParameter::Kind::Intra);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setHedgeRate(4.125);
        item.setCombinationProductCode("X5");
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterRcamsParameter::Kind::Intra ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.hedgeRate() != 4.125 ||
            item.combinationProductCode() != "X5")
        {
            std::cerr << "RCAMS 产品、组合产品、跨品种及空头期权调整参数字段错误（146）\n";
            return 1;
        }
        const AsterRcamsParameter original = item;
        item.setHedgeRate(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setCreditRate(0.0);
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
        AsterRcamsParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterRcamsParameter::Kind::Inter);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setProductGroupId("X4");
        item.setPriority(0);
        item.setCreditRate(6.125);
        item.setFirstCombinationProductCode("X7");
        item.setSecondCombinationProductCode("X8");
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterRcamsParameter::Kind::Inter ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.productGroupId() != "X4" ||
            item.priority() != 0 ||
            item.creditRate() != 6.125 ||
            item.firstCombinationProductCode() != "X7" ||
            item.secondCombinationProductCode() != "X8")
        {
            std::cerr << "RCAMS 产品、组合产品、跨品种及空头期权调整参数字段错误（147）\n";
            return 1;
        }
        const AsterRcamsParameter original = item;
        item.setCreditRate(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setHedgeRate(0.0);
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
        AsterRcamsParameter item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setKind(AsterRcamsParameter::Kind::ShortOptionAdjustment);
        item.setTradingDate(AsterDate(2026, 12, 25));
        item.setExchangeCode("X3");
        item.setCombinationProductCode("X4");
        item.setHedgeFlag(Aster::HedgeFlag::Hedge);
        item.setAdjustment(6.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.kind() != AsterRcamsParameter::Kind::ShortOptionAdjustment ||
            item.tradingDate() != AsterDate(2026, 12, 25) ||
            item.exchangeCode() != "X3" ||
            item.combinationProductCode() != "X4" ||
            item.hedgeFlag() != Aster::HedgeFlag::Hedge ||
            item.adjustment() != 6.125)
        {
            std::cerr << "RCAMS 产品、组合产品、跨品种及空头期权调整参数字段错误（148）\n";
            return 1;
        }
        const AsterRcamsParameter original = item;
        item.setAdjustment(std::numeric_limits<double>::infinity());
        if (item.isValid() ||
            !original.isValid())
        {
            std::cerr << "非有限数值校验或副本隔离失败\n";
            return 1;
        }
        item = original;
        item.setHedgeRate(0.0);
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
