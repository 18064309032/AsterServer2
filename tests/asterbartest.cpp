#include <cmath>
#include <iostream>
#include <limits>

#include "asterbar.h"

/**
 * @brief 验证跨夜边界、字段校验、形态计算及缺失数据处理。
 *
 * @return 全部通过返回零，失败时输出场景并返回一。
 */
int main()
{
    AsterBar bar;
    if (bar.isValid() || !bar.isEmpty() || bar.isCompleted() || bar.isDoji() || bar.isBullish() ||
        bar.isBearish() || !std::isnan(bar.priceChange()) || !std::isnan(bar.changeRate()) ||
        !std::isnan(bar.amplitude()) || !std::isnan(bar.range()) || !std::isnan(bar.bodySize()) ||
        !std::isnan(bar.upperShadow()) || !std::isnan(bar.lowerShadow()) || !std::isnan(bar.openInterestChange()))
    {
        std::cerr << "默认状态或缺失值错误\n";
        return 1;
    }
    const AsterDate date(2027, 1, 5);
    const AsterDateTime start(date.addDays(-1), AsterTime(23, 0), AsterTimeZone("Asia/Shanghai"));
    const AsterDateTime end = start.addSecs(7200);
    bar.setInstrumentCode("MA2705");
    bar.setInterval(AsterInterval::hours(2));
    bar.setTradingDate(date);
    bar.setStartTime(start);
    bar.setEndTime(end);
    bar.setOpenPrice(100.0);
    bar.setHighPrice(120.0);
    bar.setLowPrice(95.0);
    bar.setClosePrice(110.0);
    if (!bar.isValid() || bar.isEmpty() || bar.isCompleted() || bar.tradingDate() != date ||
        bar.startTime() != start || bar.endTime() != end || !bar.contains(start) ||
        !bar.contains(end.addMSecs(-1)) || bar.contains(start.addMSecs(-1)) || bar.contains(end) ||
        bar.contains(AsterDateTime()) || !std::isnan(bar.changeRate()) || !std::isnan(bar.amplitude()))
    {
        std::cerr << "跨夜区间、未完成状态或可选字段错误\n";
        return 1;
    }
    bar.setPreviousClosePrice(100.0);
    bar.setPreviousSettlementPrice(98.0);
    bar.setSettlementPrice(109.0);
    bar.setVolume(5000000000LL);
    bar.setTurnover(500000000000.0);
    bar.setOpenInterest(0.0);
    bar.setPreviousOpenInterest(50.0);
    bar.setCompleted(true);
    if (!bar.isValid() || !bar.isCompleted() || bar.instrumentCode() != "MA2705" ||
        bar.interval() != AsterInterval::hours(2) || bar.volume() != 5000000000LL ||
        bar.turnover() != 500000000000.0 || bar.openInterestChange() != -50.0 ||
        bar.settlementPrice() != 109.0 || bar.previousSettlementPrice() != 98.0 ||
        !bar.isBullish() || bar.isBearish() || bar.isDoji() || bar.priceChange() != 10.0 ||
        bar.changeRate() != 0.1 || bar.amplitude() != 0.25 || bar.range() != 25.0 ||
        bar.bodySize() != 10.0 || bar.upperShadow() != 10.0 || bar.lowerShadow() != 5.0)
    {
        std::cerr << "阳线、涨跌基准或成交统计错误\n";
        return 1;
    }
    const AsterBar original = bar;
    bar.setOpenPrice(115.0);
    if (!bar.isBearish() || bar.isBullish() || bar.isDoji() || bar.upperShadow() != 5.0 ||
        bar.lowerShadow() != 15.0 || bar.bodySize() != 5.0)
    {
        std::cerr << "阴线影线错误\n";
        return 1;
    }
    bar.setOpenPrice(110.0);
    if (!bar.isDoji() || bar.isBearish() || bar.isBullish() || bar.bodySize() != 0.0)
    {
        std::cerr << "十字线判断错误\n";
        return 1;
    }
    bar.setOpenPrice(std::nextafter(110.0, 120.0));
    if (bar.isDoji() || !bar.isBearish())
    {
        std::cerr << "十字线应严格比较开收盘价\n";
        return 1;
    }
    const double infinity = std::numeric_limits<double>::infinity();
    bar = original;
    bar.setInstrumentCode("MA 2705");
    if (bar.isValid())
    {
        std::cerr << "标准合约编码异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setInterval(AsterInterval());
    if (bar.isValid())
    {
        std::cerr << "K线周期异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setTradingDate(AsterDate());
    if (bar.isValid())
    {
        std::cerr << "交易日异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setStartTime(end);
    if (bar.isValid())
    {
        std::cerr << "开始时间（含）异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setEndTime(start);
    if (bar.isValid())
    {
        std::cerr << "结束时间（不含）异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setOpenPrice(0.0);
    if (bar.isValid())
    {
        std::cerr << "开盘价异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setHighPrice(109.0);
    if (bar.isValid())
    {
        std::cerr << "最高价异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setLowPrice(101.0);
    if (bar.isValid())
    {
        std::cerr << "最低价异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setClosePrice(infinity);
    if (bar.isValid())
    {
        std::cerr << "收盘价异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setPreviousClosePrice(0.0);
    if (bar.isValid() || !std::isnan(bar.changeRate()) || !std::isnan(bar.amplitude()))
    {
        std::cerr << "上一根K线收盘价异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setSettlementPrice(-1.0);
    if (bar.isValid())
    {
        std::cerr << "结算价异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setPreviousSettlementPrice(infinity);
    if (bar.isValid())
    {
        std::cerr << "上一交易日结算价异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setVolume(-1);
    if (bar.isValid())
    {
        std::cerr << "本周期成交量异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setTurnover(-1.0);
    if (bar.isValid())
    {
        std::cerr << "本周期成交额异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setOpenInterest(infinity);
    if (bar.isValid())
    {
        std::cerr << "期末持仓量异常未识别\n";
        return 1;
    }
    bar = original;
    bar.setPreviousOpenInterest(-1.0);
    if (bar.isValid())
    {
        std::cerr << "上一根K线期末持仓量异常未识别\n";
        return 1;
    }
    bar = original;
    bar.clear();
    if (!bar.isEmpty() || bar.isValid() || bar.isCompleted() || !original.isValid() ||
        !bar.instrumentCode().empty() || bar.interval().isValid() || bar.tradingDate().isValid() ||
        !bar.startTime().isNull() || !bar.endTime().isNull() || bar.volume() != 0 ||
        !std::isnan(bar.openPrice()) ||
        !std::isnan(bar.highPrice()) ||
        !std::isnan(bar.lowPrice()) ||
        !std::isnan(bar.closePrice()) ||
        !std::isnan(bar.previousClosePrice()) ||
        !std::isnan(bar.settlementPrice()) ||
        !std::isnan(bar.previousSettlementPrice()) ||
        !std::isnan(bar.turnover()) ||
        !std::isnan(bar.openInterest()) ||
        !std::isnan(bar.previousOpenInterest()))
    {
        std::cerr << "清空或副本独立性错误\n";
        return 1;
    }
    return 0;
}
