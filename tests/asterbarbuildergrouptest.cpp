#include <cmath>
#include <iostream>
#include <limits>
#include <vector>

#include "asterbarbuildergroup.h"

/**
 * @brief 验证多周期合成、动态配置、单独结束与跨周期拒绝。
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

    AsterInstrument instrument;
    instrument.setProductCode("MA");
    instrument.setDelivery(2027, 5);
    AsterTick invalid = tick;
    invalid.setInstrumentCode("MA2709");
    const AsterInterval five = AsterInterval::minutes(5);
    const AsterInterval fifteen = AsterInterval::minutes(15);
    const AsterInterval hour = AsterInterval::hours(1);
    AsterBarBuilderGroup multi("MA2705", std::vector<AsterInterval>{fifteen, minute, five});
    if (!multi.isValid() || multi.intervalCount() != 3 ||
        multi.intervals() != std::vector<AsterInterval>{minute, five, fifteen} ||
        multi.addIntervals(std::vector<AsterInterval>{hour, five}) || multi.containsInterval(hour) ||
        multi.setIntervals(std::vector<AsterInterval>{five, five}) || multi.intervalCount() != 3 ||
        multi.currentBar(hour).isValid() || multi.lastBar(hour).isValid() || multi.hasPreviousTick())
    {
        std::cerr << "批量配置、排序或空查询错误\n";
        return 1;
    }
    tick.setTradingDate(date);
    tick.setDateTime(start);
    tick.setVolume(100);
    tick.setTurnover(1000);
    tick.setLastPrice(10);
    if (multi.update(tick) != AsterBarBuilder::Status::Started || multi.currentBars().size() != 3 ||
        !multi.hasCurrentBars() || multi.hasLastBars() || !multi.hasPreviousTick())
    {
        std::cerr << "多个周期未同步启动\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(60));
    tick.setVolume(110);
    tick.setTurnover(1110);
    tick.setLastPrice(11);
    if (multi.update(tick) != AsterBarBuilder::Status::Completed || multi.completedBarCount() != 1 ||
        multi.builder(minute)->status() != AsterBarBuilder::Status::Completed || !multi.hasCurrentBar(minute) ||
        multi.builder(five)->status() != AsterBarBuilder::Status::Updated ||
        multi.builder(fifteen)->status() != AsterBarBuilder::Status::Updated ||
        !multi.hasCompletedBar(minute) || multi.hasCompletedBar(five) || multi.currentBar(five).volume() != 10 ||
        multi.currentBar(fifteen).turnover() != 110 || multi.previousTick().volume() != 110)
    {
        std::cerr << "共享增量或独立周期切换错误\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(300));
    tick.setVolume(130);
    tick.setTurnover(1350);
    tick.setLastPrice(12);
    if (multi.update(tick) != AsterBarBuilder::Status::Completed || multi.completedBarCount() != 2 ||
        multi.completedBars().front().interval() != minute || multi.completedBars().back().interval() != five ||
        multi.lastBarCount() != 2 || multi.completedBar(five).openPrice() != 10 ||
        multi.completedBar(five).closePrice() != 11 || multi.currentBar(minute).previousClosePrice() != 11 ||
        multi.currentBar(five).volume() != 20 || multi.currentBar(fifteen).volume() != 30)
    {
        std::cerr << "多周期同时完成或成交增量分配错误\n";
        return 1;
    }
    const std::vector<AsterInterval> requested{five, hour, fifteen, five, minute, AsterInterval()};
    const std::vector<AsterBar> forming = multi.currentBars(requested);
    const std::vector<AsterBar> finished = multi.completedBars(requested);
    const std::vector<AsterBar> latest = multi.lastBars(std::vector<AsterInterval>{five, hour, fifteen, five, minute});
    if (forming.size() != 3 || forming[0].interval() != five || forming[1].interval() != fifteen ||
        forming[2].interval() != minute || forming[0].isCompleted() || forming[0].volume() != 20 ||
        finished.size() != 2 || finished[0].interval() != five || finished[1].interval() != minute ||
        !finished[0].isCompleted() || latest.size() != 2 || latest[0].interval() != five ||
        latest[1].interval() != minute || !latest[0].isCompleted())
    {
        std::cerr << "批量查询顺序、去重或缺失周期过滤错误\n";
        return 1;
    }
    if (!multi.currentBars(std::vector<AsterInterval>{}).empty() ||
        !multi.completedBars(std::vector<AsterInterval>{}).empty() ||
        !multi.lastBars(std::vector<AsterInterval>{}).empty() ||
        multi.currentBars().size() != 3 || multi.completedBars().size() != 2 || multi.lastBars().size() != 2)
    {
        std::cerr << "空周期集合与无参数查询语义混淆\n";
        return 1;
    }
    if (multi.update(tick) != AsterBarBuilder::Status::Ignored || multi.hasCompletedBars() ||
        multi.builder(minute)->status() != AsterBarBuilder::Status::Ignored ||
        multi.builder(five)->status() != AsterBarBuilder::Status::Ignored ||
        !multi.completedBar(five).isEmpty() || !multi.hasLastBar(five) || multi.lastBars().size() != 2)
    {
        std::cerr << "本次完成集合与最近完成快照混淆\n";
        return 1;
    }
    if (!multi.finish(minute) || multi.hasCurrentBar(minute) || !multi.hasCurrentBar(five) ||
        multi.builder(minute)->status() != AsterBarBuilder::Status::Completed ||
        multi.completedBarCount() != 1 || multi.update(invalid) != AsterBarBuilder::Status::Rejected ||
        multi.builder(minute)->status() != AsterBarBuilder::Status::Rejected ||
        multi.builder(five)->status() != AsterBarBuilder::Status::Rejected ||
        multi.hasCompletedBars() || !multi.lastBar(minute).isCompleted())
    {
        std::cerr << "单周期结束或拒绝输入后状态错误\n";
        return 1;
    }
    const std::vector<AsterBar> remaining = multi.currentBars(std::vector<AsterInterval>{minute, five, minute});
    if (remaining.size() != 1 || remaining.front().interval() != five || !multi.completedBars(requested).empty() ||
        multi.lastBars(requested).size() != 2 || finished.size() != 2 ||
        finished[1].startTime() == multi.lastBar(minute).startTime())
    {
        std::cerr << "批量查询的完成状态或快照生命周期错误\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(320));
    tick.setVolume(135);
    if (multi.update(tick) != AsterBarBuilder::Status::Updated || multi.hasCurrentBar(minute) ||
        multi.builder(minute)->status() != AsterBarBuilder::Status::Ignored ||
        multi.builder(five)->status() != AsterBarBuilder::Status::Updated ||
        multi.currentBar(five).volume() != 25 || multi.currentBar(fifteen).volume() != 35)
    {
        std::cerr << "已封闭周期干扰其他周期\n";
        return 1;
    }
    if (!multi.addInterval(hour) || multi.hasCurrentBar(hour) || !multi.removeInterval(fifteen) ||
        multi.removeInterval(fifteen) || !multi.setIntervals(std::vector<AsterInterval>{hour, five, minute}) ||
        multi.currentBar(five).volume() != 25 || multi.currentBarCount() != 1)
    {
        std::cerr << "动态配置破坏了保留周期\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(360));
    tick.setVolume(140);
    if (multi.update(tick) != AsterBarBuilder::Status::Started || multi.currentBar(hour).volume() != 5 ||
        multi.currentBar(minute).volume() != 5 || multi.currentBar(five).volume() != 30 ||
        multi.builder(minute)->status() != AsterBarBuilder::Status::Started ||
        multi.builder(five)->status() != AsterBarBuilder::Status::Updated ||
        multi.finish(five, start.addSecs(599)) || !multi.finish(five, start.addSecs(600)) ||
        multi.builder(five)->status() != AsterBarBuilder::Status::Completed || multi.hasCurrentBar(five) ||
        multi.builder(minute)->status() != AsterBarBuilder::Status::Ignored ||
        multi.completedBarCount() != 1 || !multi.finish() || multi.completedBarCount() != 2 ||
        multi.finish() || multi.hasCompletedBars() || multi.lastBarCount() != 3)
    {
        std::cerr << "新增周期或按时间结束指定周期错误\n";
        return 1;
    }
    const AsterInterval second = AsterInterval::seconds(1);
    if (!multi.setIntervals(std::vector<AsterInterval>{second, hour, five}) ||
        multi.hasLastBar(second) ||
        multi.hasLastBar(minute) ||
        multi.lastBar(five).volume() != 30 || multi.lastBar(hour).volume() != 5 ||
        multi.lastBarCount() != 2 || multi.hasCurrentBars())
    {
        std::cerr << "重排周期后最近完成的 K 线错位\n";
        return 1;
    }
    multi.reset();
    if (multi.update(tick) != AsterBarBuilder::Status::Started || !multi.finish(five) ||
        !multi.addInterval(minute) || multi.hasCurrentBar(minute) || multi.hasLastBar(minute) ||
        !multi.hasCompletedBar(five) || multi.completedBar(five).interval() != five ||
        multi.currentBars().size() != 2 || multi.currentBars().back().interval() != hour ||
        multi.setIntervals(std::vector<AsterInterval>{minute, minute}) || multi.completedBarCount() != 1 ||
        !multi.removeInterval(five) || multi.hasCompletedBars() || multi.hasLastBars() ||
        !multi.hasPreviousTick() || !multi.hasCurrentBar(second))
    {
        std::cerr << "增删周期时快照对应关系错误\n";
        return 1;
    }
    multi.clearIntervals();
    if (multi.isValid() || !multi.isEmpty() || multi.instrumentCode() != instrument.code() ||
        !multi.addIntervals(std::vector<AsterInterval>{hour, AsterInterval::minutes(60)}) || multi.intervalCount() != 2 ||
        multi.intervals().front() != hour || !multi.setIntervals(std::vector<AsterInterval>{}) || multi.intervalCount() != 0)
    {
        std::cerr << "清空周期或等长周期的单位区分错误\n";
        return 1;
    }
    AsterBarBuilderGroup group(instrument, std::vector<AsterInterval>{minute, five});
    const AsterBarBuilder* single = group.builder(minute);
    if (!single || group.builder(hour) || group.builders().size() != 2 || single->interval() != minute ||
        !group.setPreviousTick(tick) || group.setPreviousTick(tick) || group.setInstrumentCode("MA2709"))
    {
        std::cerr << "构建器访问或基准设置错误\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(390));
    tick.setVolume(150);
    if (group.update(tick) != AsterBarBuilder::Status::Started || single->currentBar().volume() != 10)
    {
        std::cerr << "单周期与组内行情基准不一致\n";
        return 1;
    }
    tick.setDateTime(start.addSecs(420));
    tick.setTradingDate(date.addDays(1));
    if (group.update(tick) != AsterBarBuilder::Status::Rejected || single->hasLastBar() ||
        single->status() != AsterBarBuilder::Status::Rejected || group.builder(five)->status() != AsterBarBuilder::Status::Rejected ||
        group.tradingDate() != date || group.currentBarCount() != 2 || group.hasCompletedBars())
    {
        std::cerr << "长周期拒绝输入后短周期不应提前切换\n";
        return 1;
    }
    tick.setTradingDate(date);
    if (group.update(tick) != AsterBarBuilder::Status::Completed || single != group.builder(minute) ||
        !single->hasCompletedBar() || !group.finish(five) || single->hasCompletedBar() ||
        !single->hasLastBar() || group.completedBarCount() != 1)
    {
        std::cerr << "单独完成周期后组与构建器状态不同步\n";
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
    AsterBarBuilderGroup scheduled(instrument, std::vector<AsterInterval>{daily, hour, minute});
    if (scheduled.isValid() || !scheduled.setTradingCalendar(calendar) || !scheduled.setTradingHours(hours) ||
        !scheduled.isValid() || scheduled.intervals() != std::vector<AsterInterval>{minute, hour, daily} ||
        scheduled.update(tick) != AsterBarBuilder::Status::Started || scheduled.setTradingCalendar(calendar) ||
        scheduled.setTradingHours(hours))
    {
        std::cerr << "组配置、日线排序或运行时配置保护错误\n";
        return 1;
    }
    tick.setDateTime(morning);
    tick.setVolume(550);
    if (scheduled.update(tick) != AsterBarBuilder::Status::Completed || scheduled.completedBarCount() != 2 ||
        scheduled.hasCompletedBar(daily) || scheduled.currentBar(daily).volume() != 50 ||
        scheduled.startTime(daily) != nightOpen || scheduled.endTime(daily) != close)
    {
        std::cerr << "日内线与日线切换不一致\n";
        return 1;
    }
    tick.setDateTime(morning.addSecs(3 * 3600));
    tick.setVolume(580);
    if (scheduled.update(tick) != AsterBarBuilder::Status::Rejected || scheduled.hasCompletedBars() ||
        scheduled.previousTick().volume() != 550 || scheduled.currentBar(daily).volume() != 50)
    {
        std::cerr << "午休输入影响了组内合成状态\n";
        return 1;
    }
    if (!scheduled.removeInterval(daily) || !scheduled.addInterval(daily) ||
        !scheduled.builder(daily) || scheduled.builder(daily)->tradingCalendar() != calendar ||
        scheduled.builder(daily)->tradingHours() != hours)
    {
        std::cerr << "新增日线未继承时间配置\n";
        return 1;
    }
    tick.setDateTime(close.addSecs(-60));
    if (scheduled.update(tick) != AsterBarBuilder::Status::Completed || scheduled.currentBar(daily).volume() != 30 ||
        scheduled.startTime(daily) != nightOpen || scheduled.endTime(hour) != close)
    {
        std::cerr << "动态新增日线的时间范围或累计基准错误\n";
        return 1;
    }
    tick.setTradingDate(tuesday);
    tick.setDateTime(morning.addDays(1));
    tick.setVolume(2);
    if (scheduled.update(tick) != AsterBarBuilder::Status::Completed || scheduled.completedBarCount() != 3 ||
        scheduled.completedBar(daily).tradingDate() != monday || scheduled.currentBar(daily).volume() != 0 ||
        scheduled.startTime(daily) != morning.addDays(1) || scheduled.tradingDate() != tuesday)
    {
        std::cerr << "自动跨交易日时未同时完成所有周期\n";
        return 1;
    }
    scheduled.clearIntervals();
    if (!scheduled.addInterval(daily) || !scheduled.isValid() ||
        scheduled.tradingHours() != hours || scheduled.tradingCalendar() != calendar)
    {
        std::cerr << "清除周期后丢失交易时间配置\n";
        return 1;
    }
    scheduled.clear();
    if (scheduled.tradingHours().isValid() || scheduled.tradingCalendar().isValid())
    {
        std::cerr << "清空组后仍保留时间配置\n";
        return 1;
    }
    const AsterInterval week = AsterInterval::weeks(1);
    const AsterInterval month = AsterInterval::months(1);
    const AsterInterval quarter = AsterInterval::quarters(1);
    const AsterInterval year = AsterInterval::years(1);
    AsterBarBuilderGroup periods(instrument, std::vector<AsterInterval>{year, quarter, week, month});
    tick.setDateTime(morning);
    tick.setTradingDate(monday);
    if (periods.update(tick) != AsterBarBuilder::Status::Started ||
        periods.intervals() != std::vector<AsterInterval>{week, month, quarter, year} ||
        periods.startTime(week).date() != monday || periods.endTime(week).date() != monday.addDays(7) ||
        periods.startTime(month).date() != AsterDate(2027, 1, 1) ||
        periods.endTime(month).date() != AsterDate(2027, 2, 1) ||
        periods.endTime(quarter).date() != AsterDate(2027, 4, 1) ||
        periods.endTime(year).date() != AsterDate(2028, 1, 1))
    {
        std::cerr << "自然周、月、季、年边界或顺序错误\n";
        return 1;
    }
    tick.setDateTime(AsterDateTime(AsterDate(2028, 1, 3), AsterTime(9, 0), zone));
    tick.setTradingDate(tick.dateTime().date());
    if (periods.update(tick) != AsterBarBuilder::Status::Completed || periods.completedBarCount() != 4)
    {
        std::cerr << "跨年行情未完成所有长周期\n";
        return 1;
    }

    AsterBarBuilderGroup historical(instrument, std::vector<AsterInterval>{year, quarter, week, month});
    AsterBarBuilderGroup live(instrument, historical.intervals());
    AsterBarBuilder source(instrument, daily);
    historical.setTradingHours(hours);
    historical.setTradingCalendar(calendar);
    live.setTradingHours(hours);
    live.setTradingCalendar(calendar);
    source.setTradingHours(hours);
    source.setTradingCalendar(calendar);
    for (int i = 0; i < 2; ++i)
    {
        tick.setTradingDate(monday.addDays(i));
        tick.setDateTime(i == 0 ? nightOpen : morning.addDays(1));
        tick.setVolume(10);
        tick.setLastPrice(100 + i);
        tick.setTurnover(1000);
        if (live.update(tick) == AsterBarBuilder::Status::Rejected || source.update(tick) == AsterBarBuilder::Status::Rejected)
        {
            std::cerr << "直接合成长周期失败\n";
            return 1;
        }
        tick.setDateTime(close.addDays(i).addSecs(-1));
        tick.setVolume(15);
        tick.setTurnover(1500);
        tick.setLastPrice(120 + i);
        live.update(tick);
        source.update(tick);
        source.finish();
        const AsterBarBuilder::Status status = historical.update(source.completedBar());
        if (status != (i == 0 ? AsterBarBuilder::Status::Started : AsterBarBuilder::Status::Completed))
        {
            std::cerr << "日线合成长周期失败\n";
            return 1;
        }
    }
    live.finish();
    for (const AsterInterval& interval : historical.intervals())
    {
        const AsterBar fromTicks = live.lastBar(interval);
        const AsterBar fromBars = historical.lastBar(interval);
        if (!fromBars.isCompleted() || fromBars.volume() != 10 || fromBars.volume() != fromTicks.volume() ||
            fromBars.turnover() != fromTicks.turnover() || fromBars.startTime() != fromTicks.startTime() ||
            fromBars.endTime() != fromTicks.endTime() || fromBars.closePrice() != fromTicks.closePrice() ||
            fromBars.openPrice() != fromTicks.openPrice() || fromBars.tradingDate() != tuesday)
        {
            std::cerr << "配置日历后的实时与历史长周期不一致\n";
            return 1;
        }
    }
    if (historical.isEmpty() || historical.hasPreviousTick() || historical.setTradingHours(hours) ||
        historical.update(source.lastBar()) != AsterBarBuilder::Status::Ignored || historical.hasCompletedBars() ||
        historical.builders().front().status() != AsterBarBuilder::Status::Ignored ||
        historical.update(tick) != AsterBarBuilder::Status::Rejected || live.update(source.lastBar()) != AsterBarBuilder::Status::Rejected)
    {
        std::cerr << "组内源线状态或重复输入处理错误\n";
        return 1;
    }
    AsterBarBuilderGroup atomic(instrument, std::vector<AsterInterval>{AsterInterval::minutes(4), five});
    AsterBar two = source.lastBar();
    two.setInterval(AsterInterval::minutes(2));
    two.setStartTime(morning.addDays(1));
    two.setEndTime(two.startTime().addSecs(120));
    if (atomic.update(two) != AsterBarBuilder::Status::Rejected || !atomic.isEmpty() || atomic.hasCurrentBars() ||
        atomic.builders().front().status() != AsterBarBuilder::Status::Rejected ||
        atomic.builder(five)->status() != AsterBarBuilder::Status::Rejected ||
        !atomic.removeInterval(five) || atomic.update(two) != AsterBarBuilder::Status::Started)
    {
        std::cerr << "组内不兼容周期导致部分提交\n";
        return 1;
    }
    AsterBarBuilderGroup rollback(instrument,
        std::vector<AsterInterval>{minute, AsterInterval::years(std::numeric_limits<int>::max())});
    if (!rollback.builder(minute) || rollback.setPreviousTick(tick) || !rollback.isEmpty() || rollback.builder(minute)->hasPreviousTick())
    {
        std::cerr << "无法定位年线时未回退整组行情基准\n";
        return 1;
    }
    return 0;
}
