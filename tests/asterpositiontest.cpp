#include <cmath>
#include <iostream>
#include <limits>

#include "asterposition.h"

/**
 * @brief 验证单条持仓回报的字段、冻结方向、成本、盈亏以及零持仓行为。
 *
 * @return 成功返回零，失败时输出错误场景并返回一。
 */
int main()
{
    AsterPosition position;
    if (!position.isEmpty() || position.isValid() || position.hasPosition() || position.hasFrozen() ||
        !std::isnan(position.openPrice(10)) || !std::isnan(position.totalProfit()))
    {
        std::cerr << "空持仓状态错误\n";
        return 1;
    }
    position.setBrokerId("9999");
    position.setInvestorId("100001");
    position.setExchangeCode("CZCE");
    position.setInstrumentCode("MA2705");
    position.setNativeInstrumentCode("MA705");
    position.setInvestUnitId("unit");
    position.setDirection(Aster::PositionDirection::Long);
    position.setHedgeFlag(Aster::HedgeFlag::Speculation);
    position.setPositionDate(AsterPosition::DateType::Today);
    position.setVolume(10);
    position.setYesterdayVolume(8);
    position.setTodayVolume(5);
    position.setOpenVolume(5);
    position.setCloseVolume(3);
    position.setLongFrozen(2);
    position.setShortFrozen(3);
    position.setLongFrozenAmount(120.0);
    position.setShortFrozenAmount(130.0);
    position.setFrozenMargin(40.0);
    position.setFrozenCash(50.0);
    position.setFrozenCommission(1.5);
    position.setOpenAmount(125000.0);
    position.setCloseAmount(75000.0);
    position.setOpenCost(250000.0);
    position.setPositionCost(251000.0);
    position.setPositionCostOffset(-1000.0);
    position.setPreviousMargin(8000.0);
    position.setMargin(10000.0);
    position.setExchangeMargin(9000.0);
    position.setMarginRateByMoney(0.04);
    position.setMarginRateByVolume(0.0);
    position.setCashIn(-2.0);
    position.setCommission(16.0);
    position.setCloseProfit(-500.0);
    position.setPositionProfit(300.0);
    position.setCloseProfitByDate(-510.0);
    position.setCloseProfitByTrade(-490.0);
    position.setPreviousSettlementPrice(2500.0);
    position.setSettlementPrice(2510.0);
    position.setTradingDate(AsterDate(2027, 1, 5));
    position.setSettlementId(1);
    {
        AsterPosition extra = position;
        extra.setCombinationVolume(2);
        extra.setCombinationLongFrozen(2);
        extra.setCombinationShortFrozen(2);
        extra.setStrikeFrozen(2);
        extra.setStrikeFrozenAmount(0.5);
        extra.setAbandonFrozen(2);
        extra.setYesterdayStrikeFrozen(2);
        extra.setTasVolume(2);
        extra.setTasPositionCost(0.5);
        if (!extra.isValid() ||
            extra.combinationVolume() != 2 ||
            extra.combinationLongFrozen() != 2 ||
            extra.combinationShortFrozen() != 2 ||
            extra.strikeFrozen() != 2 ||
            extra.strikeFrozenAmount() != 0.5 ||
            extra.abandonFrozen() != 2 ||
            extra.yesterdayStrikeFrozen() != 2 ||
            extra.tasVolume() != 2 ||
            extra.tasPositionCost() != 0.5)
        {
            std::cerr << "AsterPosition 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setStrikeFrozen(-1);
        if (extra.isValid())
        {
            std::cerr << "AsterPosition 未拒绝无效扩展资料\n";
            return 1;
        }
        extra.clear();
        if (!extra.isEmpty())
        {
            std::cerr << "AsterPosition 重置后仍有扩展字段\n";
            return 1;
        }
    }
    if (!position.isValid() || position.isEmpty() ||
        position.brokerId() != "9999" ||
        position.investorId() != "100001" ||
        position.exchangeCode() != "CZCE" ||
        position.instrumentCode() != "MA2705" ||
        position.nativeInstrumentCode() != "MA705" ||
        position.investUnitId() != "unit" ||
        position.direction() != Aster::PositionDirection::Long ||
        position.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        position.positionDate() != AsterPosition::DateType::Today ||
        position.volume() != 10 ||
        position.yesterdayVolume() != 8 ||
        position.todayVolume() != 5 ||
        position.openVolume() != 5 ||
        position.closeVolume() != 3 ||
        position.longFrozen() != 2 ||
        position.shortFrozen() != 3 ||
        position.longFrozenAmount() != 120.0 ||
        position.shortFrozenAmount() != 130.0 ||
        position.frozenMargin() != 40.0 ||
        position.frozenCash() != 50.0 ||
        position.frozenCommission() != 1.5 ||
        position.openAmount() != 125000.0 ||
        position.closeAmount() != 75000.0 ||
        position.openCost() != 250000.0 ||
        position.positionCost() != 251000.0 ||
        position.positionCostOffset() != -1000.0 ||
        position.previousMargin() != 8000.0 ||
        position.margin() != 10000.0 ||
        position.exchangeMargin() != 9000.0 ||
        position.marginRateByMoney() != 0.04 ||
        position.marginRateByVolume() != 0.0 ||
        position.cashIn() != -2.0 ||
        position.commission() != 16.0 ||
        position.closeProfit() != -500.0 ||
        position.positionProfit() != 300.0 ||
        position.closeProfitByDate() != -510.0 ||
        position.closeProfitByTrade() != -490.0 ||
        position.previousSettlementPrice() != 2500.0 ||
        position.settlementPrice() != 2510.0 ||
        position.tradingDate() != AsterDate(2027, 1, 5) ||
        position.settlementId() != 1)
    {
        std::cerr << "持仓回报字段读写错误\n";
        return 1;
    }
    const AsterPosition original = position;
    if (!position.isLong() || position.isShort() || position.isNet() || !position.isToday() ||
        !position.isSpeculation() || !position.hasPosition() || !position.hasFrozen() ||
        position.frozenVolume() != 3 || position.availableVolume() != 7 ||
        position.openPrice(10) != 2500.0 || position.positionPrice(10) != 2510.0 ||
        position.totalProfit() != -200.0 || !std::isnan(position.openPrice(0)) ||
        !std::isnan(position.positionPrice(-1)))
    {
        std::cerr << "多头冻结量、均价或盈亏错误\n";
        return 1;
    }
    position.setDirection(Aster::PositionDirection::Short);
    position.setPositionDate(AsterPosition::DateType::History);
    position.setTodayVolume(0);
    position.setHedgeFlag(Aster::HedgeFlag::Hedge);
    if (!position.isValid() || !position.isShort() || !position.isHistory() || position.isToday() ||
        !position.isHedge() || position.frozenVolume() != 2 || position.availableVolume() != 8)
    {
        std::cerr << "空头历史仓判断错误\n";
        return 1;
    }
    position.setDirection(Aster::PositionDirection::Net);
    position.setHedgeFlag(Aster::HedgeFlag::Arbitrage);
    if (!position.isValid() || !position.isNet() || !position.isArbitrage() ||
        position.frozenVolume() != -1 || position.availableVolume() != -1)
    {
        std::cerr << "净持仓不应套用多空冻结规则\n";
        return 1;
    }
    position = original;
    position.setVolume(0);
    position.setTodayVolume(0);
    position.setLongFrozen(0);
    position.setShortFrozen(0);
    position.setPositionProfit(0.0);
    if (!position.isValid() || position.isEmpty() || position.hasPosition() || position.hasFrozen() ||
        position.availableVolume() != 0 || !std::isnan(position.positionPrice(10)) ||
        !std::isnan(position.openPrice(10)) || position.totalProfit() != -500.0)
    {
        std::cerr << "已平仓记录应保留盈亏\n";
        return 1;
    }
    position = original;
    position.setVolume(std::numeric_limits<int>::max());
    position.setOpenCost(4294967294.0);
    if (position.openPrice(2) != 1.0)
    {
        std::cerr << "计算均价发生整数溢出\n";
        return 1;
    }
    position = original;
    position.setDirection(static_cast<Aster::PositionDirection>(-1));
    if (position.isValid())
    {
        std::cerr << "异常字段 Direction 未识别\n";
        return 1;
    }
    position = original;
    position.setPositionDate(AsterPosition::DateType::Unknown);
    if (position.isValid())
    {
        std::cerr << "异常字段 AsterPosition::DateType 未识别\n";
        return 1;
    }
    position = original;
    position.setHedgeFlag(static_cast<Aster::HedgeFlag>(255));
    if (position.isValid())
    {
        std::cerr << "异常字段 HedgeFlag 未识别\n";
        return 1;
    }
    position = original;
    position.setTradingDate(AsterDate());
    if (position.isValid())
    {
        std::cerr << "异常字段 TradingDate 未识别\n";
        return 1;
    }
    position = original;
    position.setInvestorId("");
    if (position.isValid())
    {
        std::cerr << "异常字段 InvestorId 未识别\n";
        return 1;
    }
    position = original;
    position.setNativeInstrumentCode("");
    if (!position.isValid())
    {
        std::cerr << "原生合约编码缺省时应允许使用标准编码\n";
        return 1;
    }
    position.setNativeInstrumentCode("MA 705");
    if (position.isValid())
    {
        std::cerr << "未识别含空格的原生合约编码\n";
        return 1;
    }
    position.setNativeInstrumentCode("MA705");
    position.setInstrumentCode("MA 2705");
    if (position.isValid())
    {
        std::cerr << "异常字段 InstrumentCode 未识别\n";
        return 1;
    }
    position = original;
    position.setVolume(-1);
    if (position.isValid())
    {
        std::cerr << "异常字段 Volume 未识别\n";
        return 1;
    }
    position = original;
    position.setTodayVolume(11);
    if (position.isValid())
    {
        std::cerr << "异常字段 TodayVolume 未识别\n";
        return 1;
    }
    position = original;
    position.setShortFrozen(11);
    if (position.isValid())
    {
        std::cerr << "异常字段 ShortFrozen 未识别\n";
        return 1;
    }
    position = original;
    position.setLongFrozen(-1);
    if (position.isValid())
    {
        std::cerr << "异常字段 LongFrozen 未识别\n";
        return 1;
    }
    position = original;
    position.setMarginRateByMoney(-0.1);
    if (position.isValid())
    {
        std::cerr << "异常字段 MarginRateByMoney 未识别\n";
        return 1;
    }
    position = original;
    position.setPositionProfit(std::numeric_limits<double>::infinity());
    if (position.isValid())
    {
        std::cerr << "异常字段 PositionProfit 未识别\n";
        return 1;
    }
    position.clear();
    if (!position.isEmpty() || position.isValid() || !original.isValid() || !std::isnan(position.margin()))
    {
        std::cerr << "持仓清空或副本独立性错误\n";
        return 1;
    }

    position.setNativeInstrumentCode("MA705");
    if (position.isEmpty() || position.isValid())
    {
        std::cerr << "仅设置 nativeInstrumentCode 时应非空且不完整\n";
        return 1;
    }
    position.clear();
    if (!position.isEmpty())
    {
        std::cerr << "清空后仍有回报字段残留\n";
        return 1;
    }
    return 0;
}
