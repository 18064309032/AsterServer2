#include <cmath>
#include <iostream>
#include <limits>

#include "asterpositiondetail.h"

/**
 * @brief 验证明细回报、方向映射、两种盈亏口径及开仓成本。
 *
 * @return 成功返回零，失败时报告场景并返回一。
 */
int main()
{
    AsterPositionDetail detail;
    if (!detail.isEmpty() || detail.isValid() || detail.hasPosition() || detail.isLong() || detail.isShort() ||
        detail.positionDirection() != Aster::PositionDirection::Unknown || !std::isnan(detail.openCost(10)) ||
        !std::isnan(detail.totalProfitByDate()) || !std::isnan(detail.totalProfitByTrade()))
    {
        std::cerr << "空明细或缺失值错误\n";
        return 1;
    }
    detail.setBrokerId("9999");
    detail.setInvestorId("100001");
    detail.setExchangeCode("CZCE");
    detail.setInstrumentCode("MA2705");
    detail.setNativeInstrumentCode("MA705");
    detail.setInvestUnitId("unit");
    detail.setCombinationInstrumentCode("SPD MA705&MA709");
    detail.setTradeId(" 000001");
    detail.setDirection(Aster::Direction::Buy);
    detail.setHedgeFlag(Aster::HedgeFlag::Speculation);
    detail.setTradeType(Aster::TradeType::CombinationDerived);
    detail.setSpecialPositionType(AsterPositionDetail::SpecialType::Common);
    detail.setOpenDate(AsterDate(2027, 1, 4));
    detail.setOpenPrice(2500.0);
    detail.setVolume(10);
    detail.setCloseVolume(3);
    detail.setCloseAmount(75000.0);
    detail.setTimeFirstVolume(7);
    detail.setCloseProfitByDate(-25.0);
    detail.setCloseProfitByTrade(15.0);
    detail.setPositionProfitByDate(10.0);
    detail.setPositionProfitByTrade(20.0);
    detail.setMargin(25000.0);
    detail.setExchangeMargin(20000.0);
    detail.setMarginRateByMoney(0.1);
    detail.setMarginRateByVolume(0.0);
    detail.setPreviousSettlementPrice(2490.0);
    detail.setSettlementPrice(2510.0);
    detail.setTradingDate(AsterDate(2027, 1, 5));
    detail.setSettlementId(1);
    if (!detail.isValid() || detail.isEmpty() || !detail.isCombination() || detail.isTas() ||
        detail.brokerId() != "9999" ||
        detail.investorId() != "100001" ||
        detail.exchangeCode() != "CZCE" ||
        detail.instrumentCode() != "MA2705" ||
        detail.nativeInstrumentCode() != "MA705" ||
        detail.investUnitId() != "unit" ||
        detail.combinationInstrumentCode() != "SPD MA705&MA709" ||
        detail.tradeId() != " 000001" ||
        detail.direction() != Aster::Direction::Buy ||
        detail.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        detail.tradeType() != Aster::TradeType::CombinationDerived ||
        detail.specialPositionType() != AsterPositionDetail::SpecialType::Common ||
        detail.openDate() != AsterDate(2027, 1, 4) ||
        detail.openPrice() != 2500.0 ||
        detail.volume() != 10 ||
        detail.closeVolume() != 3 ||
        detail.closeAmount() != 75000.0 ||
        detail.timeFirstVolume() != 7 ||
        detail.closeProfitByDate() != -25.0 ||
        detail.closeProfitByTrade() != 15.0 ||
        detail.positionProfitByDate() != 10.0 ||
        detail.positionProfitByTrade() != 20.0 ||
        detail.margin() != 25000.0 ||
        detail.exchangeMargin() != 20000.0 ||
        detail.marginRateByMoney() != 0.1 ||
        detail.marginRateByVolume() != 0.0 ||
        detail.previousSettlementPrice() != 2490.0 ||
        detail.settlementPrice() != 2510.0 ||
        detail.tradingDate() != AsterDate(2027, 1, 5) ||
        detail.settlementId() != 1)
    {
        std::cerr << "明细回报字段读写错误\n";
        return 1;
    }
    detail.setCombinationInstrumentCode("");
    detail.setTradeType(Aster::TradeType::Common);
    detail.setInvestUnitId("");
    const AsterPositionDetail original = detail;
    if (!detail.isValid() || !detail.isLong() || detail.isShort() || !detail.isSpeculation() ||
        !detail.hasPosition() || detail.isCombination() || detail.positionDirection() != Aster::PositionDirection::Long ||
        detail.openCost(10) != 250000.0 || !std::isnan(detail.openCost(0)) || !std::isnan(detail.openCost(-1)) ||
        detail.totalProfitByDate() != -15.0 || detail.totalProfitByTrade() != 35.0)
    {
        std::cerr << "多头持仓、开仓成本或盈亏口径错误\n";
        return 1;
    }
    detail.setDirection(Aster::Direction::Sell);
    detail.setHedgeFlag(Aster::HedgeFlag::Hedge);
    detail.setSpecialPositionType(AsterPositionDetail::SpecialType::TAS);
    if (!detail.isValid() || !detail.isTas() || !detail.isShort() || detail.isLong() || !detail.isHedge() ||
        detail.positionDirection() != Aster::PositionDirection::Short)
    {
        std::cerr << "空头方向或特殊持仓标志错误\n";
        return 1;
    }
    detail.setHedgeFlag(Aster::HedgeFlag::Arbitrage);
    detail.setVolume(0);
    detail.setTimeFirstVolume(0);
    detail.setPositionProfitByDate(0.0);
    detail.setPositionProfitByTrade(0.0);
    if (!detail.isValid() || !detail.isArbitrage() || detail.hasPosition() || detail.isEmpty() ||
        detail.openCost(10) != 0.0 || detail.totalProfitByDate() != -25.0 || detail.totalProfitByTrade() != 15.0)
    {
        std::cerr << "已平仓明细未保留平仓盈亏\n";
        return 1;
    }
    detail = original;
    detail.setCloseProfitByDate(std::numeric_limits<double>::quiet_NaN());
    if (!detail.isValid() || !std::isnan(detail.totalProfitByDate()) || detail.totalProfitByTrade() != 35.0)
    {
        std::cerr << "两种盈亏口径未独立处理\n";
        return 1;
    }
    detail.setOpenPrice(std::numeric_limits<double>::max());
    if (!std::isnan(detail.openCost(10)))
    {
        std::cerr << "开仓成本溢出未识别\n";
        return 1;
    }
    detail = original;
    detail.setTradeId("   ");
    if (detail.isValid())
    {
        std::cerr << "异常字段 TradeId 未识别\n";
        return 1;
    }
    detail = original;
    detail.setNativeInstrumentCode("");
    if (!detail.isValid())
    {
        std::cerr << "原生合约编码缺省时应允许使用标准编码\n";
        return 1;
    }
    detail.setNativeInstrumentCode("MA 705");
    if (detail.isValid())
    {
        std::cerr << "未识别含空格的原生合约编码\n";
        return 1;
    }
    detail.setNativeInstrumentCode("MA705");
    detail.setInstrumentCode("MA 2705");
    if (detail.isValid())
    {
        std::cerr << "异常字段 InstrumentCode 未识别\n";
        return 1;
    }
    detail = original;
    detail.setDirection(Aster::Direction::Unknown);
    if (detail.isValid())
    {
        std::cerr << "异常字段 Direction 未识别\n";
        return 1;
    }
    detail = original;
    detail.setSpecialPositionType(static_cast<AsterPositionDetail::SpecialType>(-1));
    if (detail.isValid())
    {
        std::cerr << "异常字段 AsterPositionDetail::SpecialType 未识别\n";
        return 1;
    }
    detail = original;
    detail.setTradeType(static_cast<Aster::TradeType>(999));
    if (detail.isValid())
    {
        std::cerr << "异常字段 TradeType 未识别\n";
        return 1;
    }
    detail = original;
    detail.setOpenDate(AsterDate(2027, 1, 6));
    if (detail.isValid())
    {
        std::cerr << "异常字段 OpenDate 未识别\n";
        return 1;
    }
    detail = original;
    detail.setTradingDate(AsterDate());
    if (detail.isValid())
    {
        std::cerr << "异常字段 TradingDate 未识别\n";
        return 1;
    }
    detail = original;
    detail.setOpenPrice(0.0);
    if (detail.isValid())
    {
        std::cerr << "异常字段 OpenPrice 未识别\n";
        return 1;
    }
    detail = original;
    detail.setVolume(-1);
    if (detail.isValid())
    {
        std::cerr << "异常字段 Volume 未识别\n";
        return 1;
    }
    detail = original;
    detail.setCloseVolume(-1);
    if (detail.isValid())
    {
        std::cerr << "异常字段 CloseVolume 未识别\n";
        return 1;
    }
    detail = original;
    detail.setTimeFirstVolume(-1);
    if (detail.isValid())
    {
        std::cerr << "异常字段 TimeFirstVolume 未识别\n";
        return 1;
    }
    detail = original;
    detail.setMargin(-1.0);
    if (detail.isValid())
    {
        std::cerr << "异常字段 Margin 未识别\n";
        return 1;
    }
    detail = original;
    detail.setCloseProfitByTrade(std::numeric_limits<double>::infinity());
    if (detail.isValid())
    {
        std::cerr << "异常字段 CloseProfitByTrade 未识别\n";
        return 1;
    }
    detail.clear();
    if (!detail.isEmpty() || detail.isValid() || !std::isnan(detail.margin()) || !original.isValid())
    {
        std::cerr << "明细清空或副本独立性错误\n";
        return 1;
    }

    detail.setNativeInstrumentCode("MA705");
    if (detail.isEmpty() || detail.isValid())
    {
        std::cerr << "仅设置 nativeInstrumentCode 时应非空且不完整\n";
        return 1;
    }
    detail.clear();
    if (!detail.isEmpty())
    {
        std::cerr << "清空后仍有回报字段残留\n";
        return 1;
    }
    return 0;
}
