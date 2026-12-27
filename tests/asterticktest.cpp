#include <cmath>
#include <iostream>
#include <limits>

#include "astertick.h"

/**
 * @brief 验证夜盘日期、独立五档、空值、整体清空及行情计算。
 *
 * @return 全部通过返回零，失败时输出场景并返回一。
 */
int main()
{
    AsterTick tick;
    if (!tick.isEmpty() || tick.isValid() || tick.hasBid() || tick.hasAsk() ||
        tick.isAtUpperLimit() || tick.isAtLowerLimit() || !std::isnan(tick.spread()) ||
        !std::isnan(tick.midPrice()) || !std::isnan(tick.priceChange()) || !std::isnan(tick.changeRate()) ||
        !std::isnan(tick.amplitude()) || !std::isnan(tick.openInterestChange()))
    {
        std::cerr << "默认快照和缺失值处理错误\n";
        return 1;
    }
    const AsterDate tradingDate(2027, 1, 5);
    const AsterDateTime eventTime(AsterDate(2027, 1, 4), AsterTime(21, 0, 0, 500), AsterTimeZone("Asia/Shanghai"));
    const AsterDateTime received = eventTime.addMSecs(8);
    tick.setInstrumentCode("MA2705");
    tick.setTradingDate(tradingDate);
    tick.setDateTime(eventTime);
    tick.setReceiveTime(received);
    tick.setLastPrice(104.5);
    tick.setOpenPrice(105.5);
    tick.setHighPrice(106.5);
    tick.setLowPrice(107.5);
    tick.setClosePrice(108.5);
    tick.setSettlementPrice(109.5);
    tick.setAveragePrice(110.5);
    tick.setUpperLimitPrice(111.5);
    tick.setLowerLimitPrice(112.5);
    tick.setPreviousClosePrice(113.5);
    tick.setPreviousSettlementPrice(114.5);
    tick.setVolume(5000000000LL);
    tick.setTurnover(116.5);
    tick.setOpenInterest(117.5);
    tick.setPreviousOpenInterest(118.5);
    tick.setBid1(AsterPriceLevel(219.5, 19));
    tick.setBid2(AsterPriceLevel(220.5, 20));
    tick.setBid3(AsterPriceLevel(221.5, 21));
    tick.setBid4(AsterPriceLevel(222.5, 22));
    tick.setBid5(AsterPriceLevel(223.5, 23));
    tick.setAsk1(AsterPriceLevel(224.5, 24));
    tick.setAsk2(AsterPriceLevel(225.5, 25));
    tick.setAsk3(AsterPriceLevel(226.5, 26));
    tick.setAsk4(AsterPriceLevel(227.5, 27));
    tick.setAsk5(AsterPriceLevel(228.5, 28));
    {
        AsterTick extra = tick;
        extra.setExchangeCode("X1");
        extra.setExchangeInstrumentCode("X1");
        extra.setPreviousDelta(0.5);
        extra.setCurrentDelta(0.5);
        extra.setBandingUpperPrice(0.5);
        extra.setBandingLowerPrice(0.5);
        if (!extra.isValid() ||
            extra.exchangeCode() != "X1" ||
            extra.exchangeInstrumentCode() != "X1" ||
            extra.previousDelta() != 0.5 ||
            extra.currentDelta() != 0.5 ||
            extra.bandingUpperPrice() != 0.5 ||
            extra.bandingLowerPrice() != 0.5)
        {
            std::cerr << "AsterTick 扩展资料读取或校验失败\n";
            return 1;
        }
        extra.setBandingUpperPrice(-1.0);
        if (extra.isValid())
        {
            std::cerr << "AsterTick 未拒绝无效扩展资料\n";
            return 1;
        }
        extra.clear();
        if (!extra.isEmpty())
        {
            std::cerr << "AsterTick 重置后仍有扩展字段\n";
            return 1;
        }
    }
    if (!tick.isValid() || tick.isEmpty() ||
        tick.instrumentCode() != "MA2705" ||
        tick.tradingDate() != tradingDate ||
        tick.dateTime() != eventTime ||
        tick.receiveTime() != received ||
        tick.lastPrice() != 104.5 ||
        tick.openPrice() != 105.5 ||
        tick.highPrice() != 106.5 ||
        tick.lowPrice() != 107.5 ||
        tick.closePrice() != 108.5 ||
        tick.settlementPrice() != 109.5 ||
        tick.averagePrice() != 110.5 ||
        tick.upperLimitPrice() != 111.5 ||
        tick.lowerLimitPrice() != 112.5 ||
        tick.previousClosePrice() != 113.5 ||
        tick.previousSettlementPrice() != 114.5 ||
        tick.volume() != 5000000000LL ||
        tick.turnover() != 116.5 ||
        tick.openInterest() != 117.5 ||
        tick.previousOpenInterest() != 118.5 ||
        tick.bid1() != AsterPriceLevel(219.5, 19) ||
        tick.bid2() != AsterPriceLevel(220.5, 20) ||
        tick.bid3() != AsterPriceLevel(221.5, 21) ||
        tick.bid4() != AsterPriceLevel(222.5, 22) ||
        tick.bid5() != AsterPriceLevel(223.5, 23) ||
        tick.ask1() != AsterPriceLevel(224.5, 24) ||
        tick.ask2() != AsterPriceLevel(225.5, 25) ||
        tick.ask3() != AsterPriceLevel(226.5, 26) ||
        tick.ask4() != AsterPriceLevel(227.5, 27) ||
        tick.ask5() != AsterPriceLevel(228.5, 28))
    {
        std::cerr << "快照字段读写或五档独立性错误\n";
        return 1;
    }
    tick.setInstrumentCode(std::string());
    if (tick.isValid())
    {
        std::cerr << "缺少两种合约编码时快照不应有效\n";
        return 1;
    }
    tick.setNativeInstrumentCode("MA705");
    if (!tick.isValid() || !tick.instrumentCode().empty() || tick.nativeInstrumentCode() != "MA705")
    {
        std::cerr << "仅含原生编码的快照错误\n";
        return 1;
    }
    tick.setInstrumentCode("MA 2705");
    if (tick.isValid())
    {
        std::cerr << "原生编码不能掩盖无效标准编码\n";
        return 1;
    }
    tick.setInstrumentCode("MA2705");
    tick.setNativeInstrumentCode(std::string("MA\0X", 4));
    if (tick.isValid())
    {
        std::cerr << "标准编码不能掩盖无效原生编码\n";
        return 1;
    }
    tick.setNativeInstrumentCode("MA705");
    const AsterTick copy = tick;
    tick.clear();
    if (!tick.isEmpty() || !copy.isValid() || tick.isValid())
    {
        std::cerr << "清空快照影响了副本\n";
        return 1;
    }
    if (!tick.instrumentCode().empty() || !tick.nativeInstrumentCode().empty() ||
        copy.instrumentCode() != "MA2705" || copy.nativeInstrumentCode() != "MA705")
    {
        std::cerr << "合约编码复制或清空失败\n";
        return 1;
    }
    if (tick.tradingDate() != AsterDate())
    {
        std::cerr << "交易日清空失败\n";
        return 1;
    }
    if (tick.dateTime() != AsterDateTime())
    {
        std::cerr << "行情发生时间清空失败\n";
        return 1;
    }
    if (tick.receiveTime() != AsterDateTime())
    {
        std::cerr << "本地接收时间清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.lastPrice()))
    {
        std::cerr << "最新价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.openPrice()))
    {
        std::cerr << "开盘价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.highPrice()))
    {
        std::cerr << "最高价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.lowPrice()))
    {
        std::cerr << "最低价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.closePrice()))
    {
        std::cerr << "收盘价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.settlementPrice()))
    {
        std::cerr << "结算价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.averagePrice()))
    {
        std::cerr << "平均价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.upperLimitPrice()))
    {
        std::cerr << "涨停价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.lowerLimitPrice()))
    {
        std::cerr << "跌停价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.previousClosePrice()))
    {
        std::cerr << "昨收盘价清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.previousSettlementPrice()))
    {
        std::cerr << "昨结算价清空失败\n";
        return 1;
    }
    if (tick.volume() != std::int64_t())
    {
        std::cerr << "累计成交量清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.turnover()))
    {
        std::cerr << "累计成交额清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.openInterest()))
    {
        std::cerr << "当前持仓量清空失败\n";
        return 1;
    }
    if (!std::isnan(tick.previousOpenInterest()))
    {
        std::cerr << "昨持仓量清空失败\n";
        return 1;
    }
    if (!tick.bid1().isEmpty())
    {
        std::cerr << "买一档清空失败\n";
        return 1;
    }
    if (!tick.bid2().isEmpty())
    {
        std::cerr << "买二档清空失败\n";
        return 1;
    }
    if (!tick.bid3().isEmpty())
    {
        std::cerr << "买三档清空失败\n";
        return 1;
    }
    if (!tick.bid4().isEmpty())
    {
        std::cerr << "买四档清空失败\n";
        return 1;
    }
    if (!tick.bid5().isEmpty())
    {
        std::cerr << "买五档清空失败\n";
        return 1;
    }
    if (!tick.ask1().isEmpty())
    {
        std::cerr << "卖一档清空失败\n";
        return 1;
    }
    if (!tick.ask2().isEmpty())
    {
        std::cerr << "卖二档清空失败\n";
        return 1;
    }
    if (!tick.ask3().isEmpty())
    {
        std::cerr << "卖三档清空失败\n";
        return 1;
    }
    if (!tick.ask4().isEmpty())
    {
        std::cerr << "卖四档清空失败\n";
        return 1;
    }
    if (!tick.ask5().isEmpty())
    {
        std::cerr << "卖五档清空失败\n";
        return 1;
    }
    tick.setNativeInstrumentCode("MA705");
    if (tick.isEmpty() || tick.isValid())
    {
        std::cerr << "仅设置原生编码时快照应非空且尚未有效\n";
        return 1;
    }
    tick.clear();
    tick.setAsk1(AsterPriceLevel(99.0, 10));
    if (tick.isEmpty() || tick.isValid() || !tick.hasAsk() || tick.hasBid() || !std::isnan(tick.midPrice()))
    {
        std::cerr << "未关联的单边盘口状态错误\n";
        return 1;
    }
    tick.setInstrumentCode("MA2705");
    tick.setTradingDate(tradingDate);
    tick.setDateTime(eventTime);
    if (!tick.isValid() || !std::isnan(tick.spread()))
    {
        std::cerr << "无成交的单边行情处理错误\n";
        return 1;
    }
    tick.setAsk1(AsterPriceLevel());
    tick.setBid1(AsterPriceLevel(97.0, 12));
    if (!tick.isValid() || tick.hasAsk() || !tick.hasBid())
    {
        std::cerr << "仅买盘时快照无效\n";
        return 1;
    }
    tick.setAsk1(AsterPriceLevel(99.0, 10));
    tick.setLastPrice(95.0);
    tick.setPreviousSettlementPrice(100.0);
    tick.setPreviousClosePrice(99.0);
    tick.setHighPrice(105.0);
    tick.setLowPrice(95.0);
    tick.setUpperLimitPrice(105.0);
    tick.setLowerLimitPrice(95.0);
    tick.setOpenInterest(0.0);
    tick.setPreviousOpenInterest(20.0);
    if (tick.spread() != 2.0 || tick.midPrice() != 98.0 || tick.priceChange() != -5.0 ||
        tick.changeRate() != -0.05 || tick.amplitude() != 0.1 || tick.openInterestChange() != -20.0 ||
        !tick.isAtLowerLimit() || tick.isAtUpperLimit())
    {
        std::cerr << "盘口、昨结算价基准或持仓变化计算错误\n";
        return 1;
    }
    tick.setLastPrice(105.0);
    tick.setBid1(AsterPriceLevel());
    tick.setAsk1(AsterPriceLevel());
    if (!tick.isValid() || !tick.isAtUpperLimit() || tick.isAtLowerLimit())
    {
        std::cerr << "仅有成交价的涨停快照错误\n";
        return 1;
    }
    tick.setPreviousSettlementPrice(0.0);
    tick.setOpenInterest(-1.0);
    if (tick.isValid() || !std::isnan(tick.changeRate()) || !std::isnan(tick.amplitude()) ||
        !std::isnan(tick.openInterestChange()))
    {
        std::cerr << "零基准价或负持仓量未识别\n";
        return 1;
    }
    tick = copy;
    tick.setBid5(AsterPriceLevel(99.0, 0));
    if (tick.isValid())
    {
        std::cerr << "无效买五未识别\n";
        return 1;
    }
    tick = copy;
    tick.setLastPrice(std::numeric_limits<double>::infinity());
    if (tick.isValid() || tick.isAtUpperLimit() || !std::isnan(tick.priceChange()))
    {
        std::cerr << "无穷价格未识别\n";
        return 1;
    }
    tick = copy;
    tick.setInstrumentCode("MA 2705");
    if (tick.isValid())
    {
        std::cerr << "无效编码未识别\n";
        return 1;
    }
    return 0;
}
