#include <iostream>

#include "astercombinedpositiondetail.h"

/**
 * @brief 验证组合持仓的单腿成交明细的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterCombinedPositionDetail item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    item.setBrokerId("B");
    item.setInvestorId("I");
    item.setExchangeCode("EX");
    item.setNativeInstrumentCode("MA705");
    item.setCombinationInstrumentCode("MA-SP");
    item.setCombinationTradeId("G");
    item.setTradeId("T");
    item.setLegId(1);
    item.setLegMultiple(2);
    item.setVolume(4);
    item.setDirection(Aster::Direction::Buy);
    item.setHedgeFlag(Aster::HedgeFlag::Speculation);
    item.setTradingDate(AsterDate(2026, 6, 8));
    item.setOpenDate(AsterDate(2026, 6, 8));
    if (!item.isValid() ||
        item.isEmpty() ||
        item.brokerId() != "B" ||
        item.investorId() != "I" ||
        item.exchangeCode() != "EX" ||
        item.nativeInstrumentCode() != "MA705" ||
        item.combinationInstrumentCode() != "MA-SP" ||
        item.combinationTradeId() != "G" ||
        item.tradeId() != "T" ||
        item.legId() != 1 ||
        item.legMultiple() != 2 ||
        item.volume() != 4 ||
        item.direction() != Aster::Direction::Buy ||
        item.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        item.tradingDate() != AsterDate(2026, 6, 8) ||
        item.openDate() != AsterDate(2026, 6, 8))
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterCombinedPositionDetail original = item;
    item.setLegMultiple(0);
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
