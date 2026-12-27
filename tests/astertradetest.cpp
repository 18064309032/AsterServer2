#include <cmath>
#include <iostream>
#include <limits>

#include "astertrade.h"

/**
 * @brief 检查成交回报字段、委托关联、开平标志及夜盘时间。
 *
 * @return 全部通过返回零，失败时输出具体场景并返回一。
 */
int main()
{
    AsterTrade trade;
    if (!trade.isEmpty() || trade.isValid() || !std::isnan(trade.price()) || trade.volume() != 0 ||
        trade.isBuy() || trade.isSell() || trade.isOpen() || trade.isClose() ||
        trade.isCloseToday() || trade.isCloseYesterday())
    {
        std::cerr << "默认成交状态错误\n";
        return 1;
    }
    const AsterDate date(2027, 1, 5);
    const AsterDateTime time(date.addDays(-1), AsterTime(21, 5), AsterTimeZone("Asia/Shanghai"));
    trade.setBrokerId("9999");
    trade.setInvestorId("100001");
    trade.setUserId("user");
    trade.setInvestUnitId("unit");
    trade.setExchangeCode("CZCE");
    trade.setInstrumentCode("MA2705");
    trade.setNativeInstrumentCode("MA705");
    trade.setTradeId("000001");
    trade.setOrderRef("000012");
    trade.setOrderSysId(" 100086");
    trade.setOrderLocalId("L002");
    trade.setBrokerOrderSequence(123);
    trade.setSequence(456);
    trade.setSettlementId(1);
    trade.setDirection(Aster::Direction::Buy);
    trade.setOffsetFlag(Aster::OffsetFlag::Open);
    trade.setHedgeFlag(Aster::HedgeFlag::Speculation);
    trade.setPrice(2500.5);
    trade.setVolume(3);
    trade.setType(Aster::TradeType::Common);
    trade.setPriceSource(AsterTrade::PriceSource::LastPrice);
    trade.setSource(AsterTrade::Source::Normal);
    trade.setTradingRole(AsterTrade::TradingRole::Broker);
    trade.setTradingDate(date);
    trade.setTradeTime(time);
    {
        AsterTrade extra = trade;
        extra.setExchangeInstrumentCode("X1");
        extra.setClientId("X1");
        extra.setBusinessUnit("X1");
        extra.setParticipantId("X1");
        extra.setClearingParticipantId("X1");
        extra.setTraderId("X1");
        if (!extra.isValid() ||
            extra.exchangeInstrumentCode() != "X1" ||
            extra.clientId() != "X1" ||
            extra.businessUnit() != "X1" ||
            extra.participantId() != "X1" ||
            extra.clearingParticipantId() != "X1" ||
            extra.traderId() != "X1")
        {
            std::cerr << "AsterTrade 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.clear();
        if (!extra.isEmpty())
        {
            std::cerr << "AsterTrade 重置后仍有扩展字段\n";
            return 1;
        }
    }
    if (!trade.isValid() || trade.isEmpty() || !trade.isBuy() || trade.isSell() ||
        !trade.isOpen() || trade.isClose() ||
        trade.brokerId() != "9999" ||
        trade.investorId() != "100001" ||
        trade.userId() != "user" ||
        trade.investUnitId() != "unit" ||
        trade.exchangeCode() != "CZCE" ||
        trade.instrumentCode() != "MA2705" ||
        trade.nativeInstrumentCode() != "MA705" ||
        trade.tradeId() != "000001" ||
        trade.orderRef() != "000012" ||
        trade.orderSysId() != " 100086" ||
        trade.orderLocalId() != "L002" ||
        trade.brokerOrderSequence() != 123 ||
        trade.sequence() != 456 ||
        trade.settlementId() != 1 ||
        trade.direction() != Aster::Direction::Buy ||
        trade.offsetFlag() != Aster::OffsetFlag::Open ||
        trade.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        trade.price() != 2500.5 ||
        trade.volume() != 3 ||
        trade.type() != Aster::TradeType::Common ||
        trade.priceSource() != AsterTrade::PriceSource::LastPrice ||
        trade.source() != AsterTrade::Source::Normal ||
        trade.tradingRole() != AsterTrade::TradingRole::Broker ||
        trade.tradingDate() != date ||
        trade.tradeTime() != time)
    {
        std::cerr << "夜盘成交字段读写错误\n";
        return 1;
    }
    const AsterTrade first = trade;
    trade.setTradeId("000002");
    trade.setVolume(7);
    trade.setPrice(2501.0);
    if (!trade.isValid() || first.tradeId() == trade.tradeId() || first.orderSysId() != trade.orderSysId() ||
        first.volume() != 3 || first.price() != 2500.5 || trade.volume() != 7)
    {
        std::cerr << "同一委托的多笔成交未独立保存\n";
        return 1;
    }
    trade = first;
    trade.setSource(AsterTrade::Source::Query);
    trade.setOrderRef("");
    trade.setOrderLocalId("");
    trade.setUserId("");
    trade.setInvestUnitId("");
    trade.setPriceSource(AsterTrade::PriceSource::Unknown);
    trade.setTradingRole(AsterTrade::TradingRole::Unknown);
    if (!trade.isValid() || trade.source() != AsterTrade::Source::Query || first.tradeId() != trade.tradeId())
    {
        std::cerr << "查询回报的缺省字段或成交编号错误\n";
        return 1;
    }
    trade.setDirection(Aster::Direction::Sell);
    for (const Aster::OffsetFlag flag : {Aster::OffsetFlag::Close, Aster::OffsetFlag::CloseToday,
                                         Aster::OffsetFlag::CloseYesterday, Aster::OffsetFlag::ForceClose,
                                         Aster::OffsetFlag::ForceOff, Aster::OffsetFlag::LocalForceClose})
    {
        trade.setOffsetFlag(flag);
        if (!trade.isValid() || !trade.isSell() || trade.isBuy() || trade.isOpen() || !trade.isClose() ||
            trade.isCloseToday() != (flag == Aster::OffsetFlag::CloseToday) ||
            trade.isCloseYesterday() != (flag == Aster::OffsetFlag::CloseYesterday))
        {
            std::cerr << "卖出平仓分类错误\n";
            return 1;
        }
    }
    for (const double price : {0.0, -1.0, std::numeric_limits<double>::quiet_NaN(),
                               std::numeric_limits<double>::infinity()})
    {
        trade.setPrice(price);
        if (trade.isValid())
        {
            std::cerr << "无效成交价未被识别\n";
            return 1;
        }
    }
    trade = first;
    trade.setTradeId("   ");
    if (trade.isValid())
    {
        std::cerr << "异常字段 TradeId 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setTradeId(std::string("A\0B", 3));
    if (trade.isValid())
    {
        std::cerr << "异常字段 TradeId 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setNativeInstrumentCode("");
    if (!trade.isValid())
    {
        std::cerr << "原生合约编码缺省时应允许使用标准编码\n";
        return 1;
    }
    trade.setNativeInstrumentCode("MA 705");
    if (trade.isValid())
    {
        std::cerr << "未识别含空格的原生合约编码\n";
        return 1;
    }
    trade.setNativeInstrumentCode("MA705");
    trade.setInstrumentCode("MA 2705");
    if (trade.isValid())
    {
        std::cerr << "异常字段 InstrumentCode 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setExchangeCode("");
    if (trade.isValid())
    {
        std::cerr << "异常字段 ExchangeCode 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setDirection(Aster::Direction::Unknown);
    if (trade.isValid())
    {
        std::cerr << "异常字段 Direction 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setOffsetFlag(static_cast<Aster::OffsetFlag>(255));
    if (trade.isValid())
    {
        std::cerr << "异常字段 OffsetFlag 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setVolume(0);
    if (trade.isValid())
    {
        std::cerr << "异常字段 Volume 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setVolume(-1);
    if (trade.isValid())
    {
        std::cerr << "异常字段 Volume 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setSource(static_cast<AsterTrade::Source>(255));
    if (trade.isValid())
    {
        std::cerr << "异常字段 Source 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setTradeTime(AsterDateTime());
    if (trade.isValid())
    {
        std::cerr << "异常字段 TradeTime 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setTradingDate(AsterDate());
    if (trade.isValid())
    {
        std::cerr << "异常字段 TradingDate 未被识别\n";
        return 1;
    }
    trade = first;
    trade.setTradingRole(static_cast<AsterTrade::TradingRole>(-1));
    if (trade.isValid())
    {
        std::cerr << "未拒绝负值枚举 AsterTrade::TradingRole\n";
        return 1;
    }
    trade = first;
    trade.clear();
    if (!trade.isEmpty() || trade.isValid() || !std::isnan(trade.price()) || !trade.tradeId().empty() ||
        !trade.tradeTime().isNull() || trade.source() != AsterTrade::Source::Unknown || !first.isValid())
    {
        std::cerr << "清空成交或副本独立性错误\n";
        return 1;
    }

    trade.setNativeInstrumentCode("MA705");
    if (trade.isEmpty() || trade.isValid())
    {
        std::cerr << "仅设置 nativeInstrumentCode 时应非空且不完整\n";
        return 1;
    }
    trade.clear();
    if (!trade.isEmpty())
    {
        std::cerr << "清空后仍有回报字段残留\n";
        return 1;
    }
    return 0;
}
