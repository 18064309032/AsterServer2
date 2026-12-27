#include <iostream>
#include <limits>

#include "asterrcamscombinationposition.h"

/**
 * @brief 检查RCAMS 策略组合单腿持仓的字段、有效性与重置行为。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    {
        AsterRcamsCombinationPosition item;
        if (!item.isEmpty() ||
            item.isValid())
        {
            std::cerr << "默认对象状态错误\n";
            return 1;
        }
        item.setExchangeCode("X1");
        item.setBrokerId("X2");
        item.setInvestorId("X3");
        item.setNativeInstrumentCode("X4");
        item.setHedgeFlag(Aster::HedgeFlag::Hedge);
        item.setPositionDirection(Aster::PositionDirection::Long);
        item.setCombinationInstrumentCode("X7");
        item.setLegId(8);
        item.setExchangeCombinationInstrumentCode("X9");
        item.setVolume(10);
        item.setExchangeMargin(11.125);
        item.setMargin(12.125);
        if (item.isEmpty() ||
            !item.isValid() ||
            item.exchangeCode() != "X1" ||
            item.brokerId() != "X2" ||
            item.investorId() != "X3" ||
            item.nativeInstrumentCode() != "X4" ||
            item.hedgeFlag() != Aster::HedgeFlag::Hedge ||
            item.positionDirection() != Aster::PositionDirection::Long ||
            item.combinationInstrumentCode() != "X7" ||
            item.legId() != 8 ||
            item.exchangeCombinationInstrumentCode() != "X9" ||
            item.volume() != 10 ||
            item.exchangeMargin() != 11.125 ||
            item.margin() != 12.125)
        {
            std::cerr << "RCAMS 策略组合单腿持仓字段错误（149）\n";
            return 1;
        }
        const AsterRcamsCombinationPosition original = item;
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
