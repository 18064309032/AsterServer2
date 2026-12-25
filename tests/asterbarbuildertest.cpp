#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

#include "asterbarbuilder.h"

/**
 * @brief 验证自然周期边界、累计增量、封闭周期和交易日切换。
 *
 * @return 成功返回零，失败时输出具体场景并返回一。
 */
int main()
{
    const AsterDate date(2027, 1, 5);
    const AsterTimeZone zone("Asia/Shanghai");
    const AsterDateTime start(date, AsterTime(9, 0), zone);
    const AsterInterval minute = AsterInterval::minutes(1);
    AsterTick tick;
    tick.setInstrumentCode("MA2705");
    tick.setTradingDate(date);
    tick.setDateTime(start.addMSecs(500));
    tick.setLastPrice(3500);
    tick.setVolume(100);
    tick.setTurnover(3500000);
    tick.setPreviousClosePrice(3210);
    tick.setPreviousSettlementPrice(3300);
    tick.setOpenInterest(1200);

    AsterBarBuilder builder;
    if (builder.status() != AsterBarBuilder::Status::Ignored || builder.isValid() || !builder.isEmpty() || builder.finish() ||
        builder.update(tick) != AsterBarBuilder::Status::Rejected || builder.setInterval(AsterInterval::days(0)) ||
        builder.setInterval(AsterInterval::hours(25)) || builder.setInstrumentCode("MA 2705") ||
        !builder.setInterval(minute) || !builder.isValid() || builder.hasCompletedBar())
    {
        std::cerr << "初始状态或参数校验错误\n";
        return 1;
    }
    if (builder.update(tick) != AsterBarBuilder::Status::Started || builder.status() != AsterBarBuilder::Status::Started ||
        builder.instrumentCode() != "MA2705" ||
        builder.startTime() != start || builder.endTime() != start.addSecs(60) ||
        !builder.contains(start) || builder.contains(start.addSecs(60)) ||
        !builder.currentBar().isValid() || builder.currentBar().isCompleted() ||
        builder.currentBar().volume() != 0 || builder.currentBar().turnover() != 0 ||
        !std::isnan(builder.currentBar().previousClosePrice()) ||
        builder.update(tick) != AsterBarBuilder::Status::Ignored || builder.status() != AsterBarBuilder::Status::Ignored ||
        builder.setInterval(AsterInterval::hours(1)) ||
        builder.setInstrumentCode("MA2709") || builder.setPreviousTick(tick))
    {
        std::cerr << "自动绑定、日内对齐或首笔基准错误\n";
        return 1;
    }

    AsterTick invalid = tick;
    invalid.setInstrumentCode("MA2709");
    if (builder.update(invalid) != AsterBarBuilder::Status::Rejected || builder.status() != AsterBarBuilder::Status::Rejected)
    {
        std::cerr << "接受了其他合约的行情\n";
        return 1;
    }
    invalid = tick;
    invalid.setDateTime(start);
    if (builder.update(invalid) != AsterBarBuilder::Status::Rejected)
    {
        std::cerr << "接受了乱序行情\n";
        return 1;
    }
    invalid.setDateTime(start.addSecs(60));
    invalid.setVolume(99);
    if (builder.update(invalid) != AsterBarBuilder::Status::Rejected || builder.hasCompletedBar())
    {
        std::cerr << "成交量回退导致错误切换周期\n";
        return 1;
    }
    invalid.setVolume(110);
    invalid.setTurnover(3400000);
    if (builder.update(invalid) != AsterBarBuilder::Status::Rejected || builder.hasCompletedBar())
    {
        std::cerr << "成交额回退导致错误切换周期\n";
        return 1;
    }

    tick.setLastPrice(3505);
    tick.setVolume(120);
    tick.setTurnover(4200000);
    if (builder.update(tick) != AsterBarBuilder::Status::Updated || builder.status() != AsterBarBuilder::Status::Updated)
    {
        std::cerr << "同一毫秒内的新成交被忽略\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(30));
    tick.setLastPrice(3498);
    tick.setVolume(150);
    tick.setTurnover(5250000);
    builder.update(tick);
    tick.setDateTime(start.addMSecs(59999));
    tick.setLastPrice(3502);
    tick.setVolume(180);
    tick.setTurnover(6300000);
    tick.setOpenInterest(1300);
    builder.update(tick);
    tick.setDateTime(start.addSecs(60));
    tick.setLastPrice(3503);
    tick.setVolume(200);
    tick.setTurnover(7000000);
    tick.setOpenInterest(1320);
    if (builder.update(tick) != AsterBarBuilder::Status::Completed || builder.status() != AsterBarBuilder::Status::Completed ||
        !builder.hasCompletedBar() || !builder.hasCurrentBar())
    {
        std::cerr << "边界行情未完成上一根 K 线\n";
        return 1;
    }
    const AsterBar completed = builder.completedBar();
    const AsterBar current = builder.currentBar();
    if (!completed.isCompleted() || !completed.isValid() || completed.openPrice() != 3500 ||
        completed.highPrice() != 3505 || completed.lowPrice() != 3498 || completed.closePrice() != 3502 ||
        completed.volume() != 80 || completed.turnover() != 2800000 || completed.openInterest() != 1300 ||
        current.startTime() != completed.endTime() || current.openPrice() != 3503 || current.volume() != 20 ||
        current.turnover() != 700000 || current.previousClosePrice() != 3502 ||
        current.previousOpenInterest() != 1300 || current.previousSettlementPrice() != 3300)
    {
        std::cerr << "价格、增量或上根 K 线字段错误\n";
        return 1;
    }
    if (builder.finish(AsterDateTime()) || builder.finish(start.addSecs(119)) ||
        builder.status() != AsterBarBuilder::Status::Ignored || !builder.finish(start.addSecs(120)) ||
        builder.status() != AsterBarBuilder::Status::Completed || builder.hasCurrentBar() || !builder.hasCompletedBar() ||
        builder.finish() || builder.status() != AsterBarBuilder::Status::Ignored ||
        builder.hasCompletedBar() || !builder.hasLastBar() || !builder.currentBar().isEmpty())
    {
        std::cerr << "按时结束或重复结束错误\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(100));
    tick.setVolume(202);
    if (builder.update(tick) != AsterBarBuilder::Status::Ignored || builder.hasCurrentBar() ||
        builder.previousTick().volume() != 202 || !builder.completedBar().isEmpty())
    {
        std::cerr << "已完成周期被重新打开\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(301));
    tick.setVolume(210);
    if (builder.update(tick) != AsterBarBuilder::Status::Started || builder.currentBar().volume() != 8 ||
        builder.startTime() != start.addSecs(300) || builder.lastBar().startTime() != current.startTime() ||
        !builder.finish() || builder.finish())
    {
        std::cerr << "跳空周期、累计基准或手动结束错误\n";
        return 1;
    }

    builder.reset();
    if (builder.status() != AsterBarBuilder::Status::Ignored)
    {
        std::cerr << "重置后仍保留上一次合成状态\n";
        return 1;
    }
    if (!builder.isEmpty() || !builder.isValid() || builder.hasCompletedBar() ||
        builder.interval() != minute || builder.instrumentCode() != "MA2705" ||
        !builder.setInterval(AsterInterval::seconds(5)) || !builder.setPreviousTick(tick))
    {
        std::cerr << "重置或回放基准错误\n";
        return 1;
    }
    tick.setDateTime(start.addMSecs(307250));
    tick.setVolume(215);
    tick.setTurnover(std::numeric_limits<double>::quiet_NaN());
    if (builder.update(tick) != AsterBarBuilder::Status::Started || builder.currentBar().volume() != 5 ||
        builder.startTime() != start.addSecs(305) || builder.endTime() != start.addSecs(310) ||
        !std::isnan(builder.currentBar().turnover()) || builder.update(tick) != AsterBarBuilder::Status::Ignored)
    {
        std::cerr << "秒线对齐或缺失成交额处理错误\n";
        return 1;
    }
    builder.clear();
    if (builder.isValid() || !builder.instrumentCode().empty() || !builder.isEmpty())
    {
        std::cerr << "未完全清除配置\n";
        return 1;
    }

    AsterInstrument instrument;
    instrument.setProductCode("MA");
    instrument.setDelivery(2027, 5);
    AsterBarBuilder hourly(instrument, AsterInterval::hours(5));
    const AsterDateTime midnight(date, AsterTime(0, 0), zone);
    tick.setDateTime(midnight.addSecs(-1));
    if (hourly.update(tick) != AsterBarBuilder::Status::Started || hourly.startTime() != midnight.addSecs(-14400) ||
        hourly.endTime() != midnight || hourly.tradingDate() != date)
    {
        std::cerr << "日末不足周期未截断\n";
        return 1;
    }
    tick.setDateTime(midnight);
    tick.setVolume(230);
    if (hourly.update(tick) != AsterBarBuilder::Status::Completed || hourly.currentBar().volume() != 15)
    {
        std::cerr << "跨自然日错误重置了累计基准\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(43200));
    tick.setTradingDate(date.addDays(1));
    tick.setVolume(3);
    tick.setTurnover(105000);
    if (hourly.update(tick) != AsterBarBuilder::Status::Completed || hourly.currentBar().volume() != 0 ||
        hourly.currentBar().turnover() != 0 || hourly.completedBar().tradingDate() != date ||
        hourly.tradingDate() != date.addDays(1))
    {
        std::cerr << "换交易日未重建累计基准\n";
        return 1;
    }
    const AsterDate friday(2027, 1, 8);
    const AsterDate monday(2027, 1, 11);
    const AsterDate tuesday = monday.addDays(1);
    const AsterDateTime nightOpen(friday, AsterTime(21, 0), zone);
    const AsterDateTime morning(monday, AsterTime(9, 0), zone);
    const AsterDateTime close(monday, AsterTime(15, 0), zone);
    const AsterTimeRange first(AsterTime(9, 0), AsterTime(10, 15));
    const AsterTimeRange secondSession(AsterTime(10, 30), AsterTime(11, 30));
    const AsterTimeRange afternoon(AsterTime(13, 30), AsterTime(15, 0));
    const AsterTimeRange night(AsterTime(21, 0), AsterTime(2, 30));
    const AsterTradingHours hours(std::vector<AsterTimeRange>{afternoon, first, secondSession}, std::vector<AsterTimeRange>{night});
    const AsterTradingCalendar calendar(friday, tuesday,
        std::vector<AsterTradingDay>{AsterTradingDay(friday), AsterTradingDay(monday, friday), AsterTradingDay(tuesday)});
    const AsterInterval daily = AsterInterval::days(1);
    tick.setTradingDate(monday);
    tick.setDateTime(nightOpen);
    tick.setLastPrice(100);
    tick.setVolume(500);
    tick.setTurnover(50000);
    AsterBarBuilder day("MA2705", daily);
    if (day.isValid() || day.setTradingHours(AsterTradingHours()) || day.setTradingCalendar(AsterTradingCalendar()) ||
        !day.setTradingCalendar(calendar) || !day.setTradingHours(hours) || !day.isValid() ||
        day.update(tick) != AsterBarBuilder::Status::Started || day.startTime() != nightOpen ||
        day.endTime() != close || day.setTradingHours(hours) || day.setTradingCalendar(calendar))
    {
        std::cerr << "日线配置、夜盘开盘时间或配置锁定错误\n";
        return 1;
    }
    tick.setDateTime(nightOpen.addSecs(4 * 3600));
    tick.setLastPrice(105);
    tick.setVolume(520);
    if (day.update(tick) != AsterBarBuilder::Status::Updated || day.tradingDate() != monday ||
        !day.contains(tick.dateTime()) || day.finish(tick.dateTime()) ||
        day.contains(morning.addSecs(3 * 3600)) || day.contains(close))
    {
        std::cerr << "跨午夜日线、休市或收盘边界错误\n";
        return 1;
    }
    tick.setDateTime(nightOpen.addDays(2));
    if (day.update(tick) != AsterBarBuilder::Status::Rejected || day.previousTick().volume() != 520)
    {
        std::cerr << "周日错误夜盘被接受\n";
        return 1;
    }
    tick.setDateTime(morning);
    tick.setLastPrice(95);
    tick.setVolume(540);
    if (day.update(tick) != AsterBarBuilder::Status::Updated || day.currentBar().volume() != 40 ||
        day.currentBar().openPrice() != 100 || day.currentBar().highPrice() != 105 ||
        day.currentBar().lowPrice() != 95 || day.currentBar().closePrice() != 95)
    {
        std::cerr << "夜盘与日盘未合为同一交易日\n";
        return 1;
    }
    tick.setDateTime(morning.addSecs(3 * 3600));
    if (day.update(tick) != AsterBarBuilder::Status::Rejected || day.finish(close.addMSecs(-1)) || !day.finish(close))
    {
        std::cerr << "午休行情或日盘定时结束错误\n";
        return 1;
    }
    tick.setTradingDate(tuesday);
    tick.setDateTime(close.addSecs(6 * 3600));
    if (day.update(tick) != AsterBarBuilder::Status::Rejected || !day.hasLastBar())
    {
        std::cerr << "日历未安排的夜盘被接受\n";
        return 1;
    }
    tick.setDateTime(morning.addDays(1));
    tick.setVolume(3);
    if (day.update(tick) != AsterBarBuilder::Status::Started || day.startTime() != morning.addDays(1) ||
        day.endTime() != close.addDays(1) || day.currentBar().volume() != 0 ||
        day.currentBar().previousClosePrice() != 95)
    {
        std::cerr << "无夜盘交易日边界或累计基准错误\n";
        return 1;
    }
    day.reset();
    tick.setTradingDate(monday);
    tick.setDateTime(morning);
    if (day.tradingHours() != hours || day.tradingCalendar() != calendar ||
        day.update(tick) != AsterBarBuilder::Status::Started || day.startTime() != nightOpen)
    {
        std::cerr << "日盘启动未还原日历指定的夜盘起点\n";
        return 1;
    }
    day.clear();
    if (day.tradingHours().isValid() || day.tradingCalendar().isValid())
    {
        std::cerr << "清除后仍然保留了交易时段或日历\n";
        return 1;
    }

    AsterBarBuilder session("MA2705", AsterInterval::hours(2));
    tick.setDateTime(nightOpen.addSecs(3 * 3600 + 60));
    if (!session.setTradingHours(hours) || !session.setTradingCalendar(calendar) ||
        session.update(tick) != AsterBarBuilder::Status::Started || session.startTime() != nightOpen.addSecs(7200) ||
        session.endTime() != nightOpen.addSecs(14400))
    {
        std::cerr << "跨午夜日内线未按夜盘起点对齐\n";
        return 1;
    }
    tick.setDateTime(morning);
    if (session.update(tick) != AsterBarBuilder::Status::Completed ||
        session.endTime() != morning.addSecs(75 * 60))
    {
        std::cerr << "早盘末尾未按休市截断\n";
        return 1;
    }
    tick.setDateTime(session.endTime());
    if (session.update(tick) != AsterBarBuilder::Status::Rejected || !session.finish(tick.dateTime()))
    {
        std::cerr << "休市边界应排除结束时刻\n";
        return 1;
    }
    tick.setDateTime(morning.addSecs(95 * 60));
    if (session.update(tick) != AsterBarBuilder::Status::Started ||
        session.startTime() != morning.addSecs(90 * 60) || session.endTime() != morning.addSecs(150 * 60))
    {
        std::cerr << "休市后未从重新开盘时刻对齐\n";
        return 1;
    }

    AsterBarBuilder split(daily);
    const AsterTradingHours splitHours(std::vector<AsterTimeRange>{first}, std::vector<AsterTimeRange>{
        AsterTimeRange(AsterTime(0, 0), AsterTime(2, 30)), AsterTimeRange(AsterTime(21, 0), AsterTime(0, 0))});
    tick.setDateTime(nightOpen.addSecs(4 * 3600));
    if (!split.setTradingHours(splitHours) || split.update(tick) != AsterBarBuilder::Status::Started ||
        split.startTime() != nightOpen || split.endTime() != morning.addSecs(75 * 60))
    {
        std::cerr << "未配置日历时的分段夜盘定位错误\n";
        return 1;
    }
    const AsterInterval five = AsterInterval::minutes(5);
    AsterBarBuilder direct(instrument, five);
    AsterBarBuilder layered(instrument, five);
    AsterBarBuilder base(instrument, minute);
    tick.setTradingDate(date);
    tick.setDateTime(start.addSecs(-1));
    tick.setVolume(20);
    tick.setTurnover(2000);
    if (!base.setPreviousTick(tick) || !direct.setPreviousTick(tick))
    {
        std::cerr << "无法设置对照行情基准\n";
        return 1;
    }
    const double prices[] = {100, 125, 90, 115, 110};
    for (int i = 0; i < 5; ++i)
    {
        tick.setDateTime(start.addSecs(i * 60 + 1));
        tick.setLastPrice(prices[i]);
        tick.setOpenInterest(1000 + i);
        tick.setVolume(21 + i);
        tick.setTurnover(tick.turnover() + prices[i]);
        if (direct.update(tick) == AsterBarBuilder::Status::Rejected || base.update(tick) == AsterBarBuilder::Status::Rejected ||
            layered.update(base.currentBar()) != AsterBarBuilder::Status::Rejected || !base.finish())
        {
            std::cerr << "未完成源线或基础行情校验错误\n";
            return 1;
        }
        const AsterBarBuilder::Status expected = i == 0 ? AsterBarBuilder::Status::Started :
                                         (i == 4 ? AsterBarBuilder::Status::Completed : AsterBarBuilder::Status::Updated);
        if (layered.update(base.completedBar()) != expected || layered.status() != expected)
        {
            std::cerr << "分钟线合成状态错误\n";
            return 1;
        }
    }
    base.clearCompletedBar();
    if (base.status() != AsterBarBuilder::Status::Ignored || !base.completedBar().isEmpty() || !base.hasLastBar())
    {
        std::cerr << "清除完成状态后最近完成线丢失或状态残留\n";
        return 1;
    }
    direct.finish();
    const AsterBar a = direct.completedBar();
    const AsterBar b = layered.completedBar();
    if (layered.hasCurrentBar() || !b.isCompleted() || b.startTime() != a.startTime() || b.endTime() != a.endTime() ||
        b.openPrice() != a.openPrice() || b.highPrice() != a.highPrice() || b.lowPrice() != a.lowPrice() ||
        b.closePrice() != a.closePrice() || b.volume() != 5 || b.volume() != a.volume() ||
        b.turnover() != a.turnover() || b.openInterest() != a.openInterest() || layered.hasPreviousTick() ||
        layered.isEmpty() || layered.tradingDate() != date || layered.setInterval(minute) ||
        layered.update(base.lastBar()) != AsterBarBuilder::Status::Ignored || layered.hasCompletedBar() ||
        layered.status() != AsterBarBuilder::Status::Ignored ||
        layered.update(tick) != AsterBarBuilder::Status::Rejected || direct.update(base.lastBar()) != AsterBarBuilder::Status::Rejected)
    {
        std::cerr << "直接与分层合成不一致，或重复和混用输入处理错误\n";
        return 1;
    }
    layered.reset();
    AsterBar bad = base.lastBar();
    bad.setEndTime(bad.endTime().addSecs(1));
    if (layered.update(bad) != AsterBarBuilder::Status::Rejected || !layered.isEmpty() ||
        layered.update(tick) != AsterBarBuilder::Status::Started)
    {
        std::cerr << "跨界源线或重置后的模式切换错误\n";
        return 1;
    }
    AsterBarBuilder pair(instrument, AsterInterval::days(2));
    pair.setTradingHours(hours);
    pair.setTradingCalendar(calendar);
    tick.setTradingDate(friday);
    tick.setDateTime(AsterDateTime(friday, AsterTime(9, 0), zone));
    tick.setVolume(100);
    tick.setTurnover(1000);
    if (pair.update(tick) != AsterBarBuilder::Status::Started || pair.endTime() != close)
    {
        std::cerr << "两个交易日未跳过周末\n";
        return 1;
    }
    tick.setTradingDate(monday);
    tick.setDateTime(nightOpen);
    tick.setVolume(10);
    tick.setTurnover(100);
    if (pair.update(tick) != AsterBarBuilder::Status::Updated || pair.tradingDate() != monday ||
        pair.currentBar().volume() != 0 || !pair.contains(nightOpen) || pair.contains(nightOpen.addDays(1)))
    {
        std::cerr << "多日线夜盘归属错误\n";
        return 1;
    }
    tick.setTradingDate(tuesday);
    tick.setDateTime(morning.addDays(1));
    if (pair.update(tick) != AsterBarBuilder::Status::Completed || pair.completedBar().endTime() != close)
    {
        std::cerr << "多日线切换失败\n";
        return 1;
    }
    AsterBarBuilder seasonal(instrument, AsterInterval::quarters(1));
    AsterBar monthly = a;
    monthly.setInterval(AsterInterval::months(1));
    for (int monthIndex = 1; monthIndex <= 3; ++monthIndex)
    {
        const AsterDate monthStart(2028, monthIndex, 1);
        monthly.setStartTime(AsterDateTime(monthStart, AsterTime(0, 0), zone));
        monthly.setEndTime(AsterDateTime(monthStart.addMonths(1), AsterTime(0, 0), zone));
        monthly.setTradingDate(monthStart.endOfMonth());
        if (seasonal.update(monthly) == AsterBarBuilder::Status::Rejected)
        {
            std::cerr << "闰年月份校验错误\n";
            return 1;
        }
    }
    if (!seasonal.hasCompletedBar() || seasonal.lastBar().volume() != 15 ||
        seasonal.lastBar().startTime().date() != AsterDate(2028, 1, 1) ||
        seasonal.lastBar().endTime().date() != AsterDate(2028, 4, 1))
    {
        std::cerr << "月线合成季线错误\n";
        return 1;
    }
    AsterBarBuilder limit(instrument, AsterInterval::minutes(10));
    AsterBar huge = a;
    huge.setVolume(std::numeric_limits<std::int64_t>::max());
    if (limit.update(huge) != AsterBarBuilder::Status::Started)
    {
        std::cerr << "未接受有效的大成交量\n";
        return 1;
    }
    huge.setStartTime(start.addSecs(300));
    huge.setEndTime(start.addSecs(600));
    huge.setVolume(1);
    if (limit.update(huge) != AsterBarBuilder::Status::Rejected || limit.hasCompletedBar() ||
        limit.currentBar().volume() != std::numeric_limits<std::int64_t>::max())
    {
        std::cerr << "成交量溢出损坏合成进度\n";
        return 1;
    }
    return 0;
}
