#include <iostream>
#include <utility>
#include <vector>

#include "astermarket.h"

/**
 * @brief 验证资料依赖、分组查询、原生编码变更和清理行为。
 *
 * @return 成功返回零，失败时输出错误场景并返回一。
 */
int main()
{
    AsterMarket market;
    const AsterExchange exchange("CZCE", "郑州商品交易所", AsterTimeZone(AsterTimeZone::UTC));
    const AsterExchange other("SHFE", "上海期货交易所", AsterTimeZone(AsterTimeZone::UTC));
    AsterProduct product;
    product.setExchangeCode("CZCE");
    product.setCode("MA");
    product.setName("甲醇");
    product.setType(AsterProduct::Type::Futures);
    product.setTradingHours(AsterTradingHours(std::vector<AsterTimeRange>{AsterTimeRange(AsterTime(9, 0), AsterTime(11, 30))}));
    product.setCurrency("CNY");
    AsterInstrument instrument;
    instrument.setProductCode("MA");
    instrument.setDelivery(2027, 5);
    instrument.setNativeCode("MA705");
    instrument.setName("甲醇2705");
    instrument.setMultiplier(10);
    instrument.setPriceTick(1.0);
    instrument.setMinLimitOrderVolume(1);
    instrument.setMaxLimitOrderVolume(100);
    instrument.setOpenDate(AsterDate(2026, 5, 1));
    instrument.setExpireDate(AsterDate(2027, 5, 15));
    instrument.setLifePhase(AsterInstrument::LifePhase::Started);
    const AsterDate date(2027, 1, 4);
    const AsterTradingCalendar calendar(date, date, std::vector<AsterTradingDay>{AsterTradingDay(date)});
    if (!market.isEmpty() || market.addExchange(AsterExchange()) || market.addProduct(product) ||
        market.addInstrument(instrument) || market.updateExchange(exchange) || market.updateProduct(product) ||
        market.updateInstrument(instrument) || market.setTradingCalendar("CZCE", calendar) ||
        market.exchange(instrument) || market.instrumentByNativeCode("MA705") || market.removeExchange("CZCE") ||
        market.removeProduct("MA") || market.removeInstrument("MA2705"))
    {
        std::cerr << "空市场或缺失关联检查失败\n";
        return 1;
    }
    const AsterExchange renamed("CZCE", "郑商所", AsterTimeZone(AsterTimeZone::UTC));
    if (!market.addExchange(exchange) || market.addExchange(exchange) || !market.addExchange(other) ||
        !market.updateExchange(renamed) || !market.containsExchange("CZCE") || market.exchangeCount() != 2 ||
        market.exchanges().size() != 2 || market.exchange("CZCE")->name() != renamed.name() ||
        market.setTradingCalendar("CZCE", AsterTradingCalendar()) || !market.setTradingCalendar("CZCE", calendar) ||
        !market.containsTradingCalendar("CZCE") || *market.tradingCalendar("CZCE") != calendar ||
        market.tradingCalendar("SHFE") || market.isEmpty())
    {
        std::cerr << "交易所资料或日历管理失败\n";
        return 1;
    }
    const AsterTradingCalendar replacement(date, date.addDays(1), std::vector<AsterTradingDay>{AsterTradingDay(date)});
    if (!market.setTradingCalendar("CZCE", replacement) || *market.tradingCalendar("CZCE") != replacement ||
        !market.addProduct(product) || market.addProduct(product) || market.addProduct(AsterProduct()) ||
        market.removeExchange("CZCE") || !market.containsProduct("MA") || market.productCount() != 1 ||
        market.productCount("CZCE") != 1 || market.products().size() != 1 ||
        market.products("CZCE") != std::vector<const AsterProduct*>{market.product("MA")} ||
        !market.products("SHFE").empty() || market.exchange(product) != market.exchange("CZCE"))
    {
        std::cerr << "品种分组或交易所关联错误\n";
        return 1;
    }
    product.setExchangeCode("SHFE");
    if (market.updateProduct(product))
    {
        std::cerr << "不应允许品种更换交易所\n";
        return 1;
    }
    product.setExchangeCode("CZCE");
    product.setType(AsterProduct::Type::FuturesOption);
    if (!market.updateProduct(product) || market.addInstrument(instrument))
    {
        std::cerr << "普通期货合约关联了期权品种\n";
        return 1;
    }
    product.setType(AsterProduct::Type::Futures);
    if (!market.updateProduct(product) || !market.addInstrument(instrument) || market.addInstrument(instrument) ||
        market.addInstrument(AsterInstrument()) || market.removeProduct("MA") || !market.containsInstrument("MA2705") ||
        market.product(instrument) != market.product("MA") || market.exchange(instrument) != market.exchange("CZCE"))
    {
        std::cerr << "合约注册或反向关联错误\n";
        return 1;
    }
    product.setType(AsterProduct::Type::Spot);
    AsterInstrument second = instrument;
    second.setDelivery(2027, 9);
    if (market.updateProduct(product) || market.addInstrument(second) || market.instrument("MA2709"))
    {
        std::cerr << "原生编码冲突或品种类型冲突未拦截\n";
        return 1;
    }
    second.setNativeCode("MA709");
    const AsterInstrument* stored = market.instrument("MA2705");
    if (!stored || !market.addInstrument(second) || market.instruments().size() != 2 ||
        market.instruments("MA").size() != 2 || !market.instruments("rb").empty() ||
        market.instrumentCount("MA") != 2 || market.instrumentCount() != 2 ||
        market.instrumentByNativeCode("MA705") != stored)
    {
        std::cerr << "合约分组或原生编码查询失败\n";
        return 1;
    }
    AsterTick tick;
    tick.setInstrumentCode("MA705");
    tick.setTradingDate(date);
    const AsterDateTime time(date, AsterTime(9, 0), AsterTimeZone(AsterTimeZone::UTC));
    tick.setDateTime(time);
    tick.setLastPrice(2500.0);
    if (market.updateTick(tick) || !market.tick("MA2705").isEmpty() || market.containsTick("MA705") || market.tickCount())
    {
        std::cerr << "未注册的标准编码不应产生行情\n";
        return 1;
    }
    tick.setInstrumentCode(std::string());
    tick.setNativeInstrumentCode("MA705");
    if (!tick.isValid() || market.updateTick(tick) || market.tickCount() != 0)
    {
        std::cerr << "仅含原生编码的行情不应直接写入市场\n";
        return 1;
    }
    tick.setInstrumentCode(stored->code());
    if (!market.updateTick(tick) || !market.containsTick("MA2705") || market.tickCount() != 1)
    {
        std::cerr << "首次写入行情失败\n";
        return 1;
    }
    const AsterTick first = market.tick("MA2705");
    tick.setLastPrice(2501.0);
    if (!first.isValid() || first.instrumentCode() != "MA2705" || first.nativeInstrumentCode() != "MA705" ||
        first.lastPrice() != 2500.0 || !market.updateTick(tick) ||
        market.tick("MA2705").lastPrice() != 2501.0)
    {
        std::cerr << "同一时间戳行情更新失败\n";
        return 1;
    }
    tick.setDateTime(time.addMSecs(1));
    tick.setLastPrice(2502.0);
    if (!market.updateTick(tick) || market.updateTick(first) || market.tickCount() != 1)
    {
        std::cerr << "最新行情被过期快照覆盖\n";
        return 1;
    }
    tick.setVolume(-1);
    if (market.updateTick(tick) || market.tick("MA2705").lastPrice() != 2502.0 ||
        first.lastPrice() != 2500.0)
    {
        std::cerr << "无效行情或副本隔离处理失败\n";
        return 1;
    }
    tick.setVolume(0);
    tick.setInstrumentCode("MA2709");
    tick.setNativeInstrumentCode("MA709");
    if (!market.updateTick(tick) || market.tickCount() != 2)
    {
        std::cerr << "不同合约的行情应独立保存\n";
        return 1;
    }
    market.clearTicks();
    if (market.tickCount() || !market.tick("MA2705").isEmpty() || !market.tick("MA2709").isEmpty() ||
        market.instrumentCount() != 2 || !market.updateTick(first) || !market.updateTick(tick))
    {
        std::cerr << "独立清空行情或重新写入失败\n";
        return 1;
    }

    const AsterInterval five = AsterInterval::minutes(5);
    const AsterInterval hour = AsterInterval::hours(1);
    AsterBar bar;
    bar.setInstrumentCode("MA705");
    bar.setTradingDate(date);
    bar.setInterval(five);
    bar.setStartTime(time);
    bar.setEndTime(time.addSecs(300));
    bar.setOpenPrice(2500.0);
    bar.setHighPrice(2510.0);
    bar.setLowPrice(2490.0);
    bar.setClosePrice(2501.0);
    if (market.updateBar(bar) || market.updateBar(AsterBar()) || market.containsBar("MA2705", five) ||
        !market.bar("MA2705", five).isEmpty())
    {
        std::cerr << "未知合约或无效 K 线处理错误\n";
        return 1;
    }
    bar.setInstrumentCode("MA2705");
    if (!market.updateBar(bar) || !market.containsBar("MA2705", five) ||
        !market.bar("MA2705", hour).isEmpty())
    {
        std::cerr << "首次写入或未命中查询失败\n";
        return 1;
    }
    const AsterBar initial = market.bar("MA2705", five);
    bar.setClosePrice(2502.0);
    bar.setCompleted(true);
    if (!market.updateBar(bar) || !market.bar("MA2705", five).isCompleted() ||
        market.updateBar(initial) || initial.closePrice() != 2501.0 ||
        market.bar("MA2705", five).closePrice() != 2502.0)
    {
        std::cerr << "更新同一根 K 线、完成状态或副本隔离错误\n";
        return 1;
    }
    bar.setClosePrice(2503.0);
    if (!market.updateBar(bar) || market.bar("MA2705", five).closePrice() != 2503.0)
    {
        std::cerr << "已完成 K 线修正失败\n";
        return 1;
    }
    const AsterBar completed = bar;
    bar.setStartTime(time.addSecs(300));
    bar.setEndTime(time.addSecs(600));
    bar.setCompleted(false);
    if (!market.updateBar(bar) || market.updateBar(completed) ||
        market.bar("MA2705", five).startTime() != bar.startTime())
    {
        std::cerr << "过期 K 线覆盖了新周期\n";
        return 1;
    }
    bar.setVolume(-1);
    if (market.updateBar(bar) || market.bar("MA2705", five).volume() != 0)
    {
        std::cerr << "无效更新破坏了行情\n";
        return 1;
    }
    AsterBar hourly = initial;
    hourly.setInterval(hour);
    hourly.setEndTime(time.addSecs(3600));
    AsterBar otherBar = initial;
    otherBar.setInstrumentCode("MA2709");
    if (!market.updateBar(hourly) || !market.updateBar(otherBar) ||
        market.bar("MA2705", hour).interval() != hour || market.containsBar("MA2705", AsterInterval::minutes(60)) ||
        market.bar("MA2705", five).startTime() != bar.startTime() ||
        market.bar("MA2709", five).instrumentCode() != "MA2709")
    {
        std::cerr << "合约和周期未独立存储\n";
        return 1;
    }
    const std::vector<std::string> requested{"MA2709", "missing", "MA2705", "MA2709"};
    const std::vector<const AsterInstrument*> contracts{market.instrument("MA2709"), stored};
    if (market.exchanges(std::vector<std::string>{"SHFE", "CZCE", "SHFE"}) !=
            std::vector<const AsterExchange*>{market.exchange("SHFE"), market.exchange("CZCE")} ||
        market.products({"MA", "missing", "MA"}) != market.products(exchange) ||
        market.products({"MA"}).size() != 1 || !market.products({}).empty() ||
        market.instruments(requested) != contracts || market.instruments({"MA2709", "MA2705"}) != contracts ||
        market.instruments(product).size() != 2 ||
        market.instrumentsByNativeCodes(std::vector<std::string>{"MA709", "MA705"}) != contracts ||
        market.tradingCalendar(exchange) != market.tradingCalendar("CZCE") || market.tradingCalendarCount() != 1 ||
        market.tradingCalendars(std::vector<std::string>{"SHFE", "CZCE", "CZCE"}) != market.tradingCalendars())
    {
        std::cerr << "基础资料批量查询与分组查询混淆\n";
        return 1;
    }
    const std::vector<AsterTick> selectedTicks = market.ticks(requested);
    const std::vector<AsterBar> byCode = market.bars(requested, five);
    const std::vector<AsterBar> byPeriod = market.bars("MA2705", std::vector<AsterInterval>{hour, five, hour, AsterInterval()});
    if (selectedTicks.size() != 2 || selectedTicks[0].instrumentCode() != "MA2709" ||
        selectedTicks[0].nativeInstrumentCode() != "MA709" || selectedTicks[1].nativeInstrumentCode() != "MA705" ||
        selectedTicks[1].instrumentCode() != "MA2705" || market.ticks().size() != 2 ||
        !market.tick(instrument).isValid() ||
        !market.ticks(std::vector<std::string>{}).empty() ||
        !market.instruments({}).empty() ||
        byCode.size() != 2 || byCode.front().instrumentCode() != "MA2709" ||
        byCode.back().instrumentCode() != "MA2705" || market.bars({"MA2709", "MA2705"}, five).size() != 2 ||
        byPeriod.size() != 2 || byPeriod[0].interval() != hour || byPeriod[1].interval() != five ||
        market.bars(instrument, std::vector<AsterInterval>{five}).size() != 1 || !market.bar(instrument, hour).isValid() ||
        market.bars(instrument).size() != 2 || market.bars(five).size() != 2 ||
        market.bars().size() != 3 || market.barCount() != 3 || market.barCount("MA2705") != 2 ||
        !market.bars("MA2705", std::vector<AsterInterval>{}).empty() || !market.bars({}, five).empty())
    {
        std::cerr << "行情批量查询或周期统计错误\n";
        return 1;
    }
    market.clearBars();
    if (market.barCount() != 0 || !market.bars().empty() || !byPeriod.front().isValid())
    {
        std::cerr << "清空后 K 线快照错误\n";
        return 1;
    }
    if (market.containsBar("MA2705", hour) || market.containsBar("MA2705", five) ||
        market.containsBar("MA2709", five) || market.tickCount() != 2 ||
        !market.updateBar(initial) || !market.updateBar(hourly) || !market.updateBar(otherBar))
    {
        std::cerr << "清空 K 线影响其他行情或重新写入失败\n";
        return 1;
    }

    instrument.setNativeCode("MA709");
    if (market.updateInstrument(instrument) || market.instrumentByNativeCode("MA705") != stored ||
        market.instrumentByNativeCode("MA709") != market.instrument("MA2709"))
    {
        std::cerr << "更新冲突破坏原有映射\n";
        return 1;
    }
    instrument.setNativeCode("MA2705");
    if (!market.updateInstrument(instrument) || market.instrumentByNativeCode("MA705") ||
        market.instrumentByNativeCode("MA2705") != stored || *stored != instrument ||
        !market.updateInstrument(*stored) || !market.containsTick("MA2705") || !market.removeInstrument("MA2705") ||
        market.containsBar("MA2705", five) || market.containsBar("MA2705", hour) || !market.containsBar("MA2709", five) ||
        !market.tick("MA2705").isEmpty() || !market.containsTick("MA2709") || market.tickCount() != 1 ||
        market.instrumentByNativeCode("MA2705") || !market.removeInstrument("MA2709") ||
        !market.removeProduct("MA") || !market.removeExchange("CZCE") || market.containsTradingCalendar("CZCE"))
    {
        std::cerr << "原生编码更新或关联清理失败\n";
        return 1;
    }
    product.setType(AsterProduct::Type::Futures);
    if (!market.addExchange(exchange) || !market.addProduct(product) || !market.addInstrument(instrument) ||
        !market.setTradingCalendar("CZCE", calendar) || market.tickCount() || !market.updateTick(first) ||
        market.containsBar("MA2709", five) || !market.updateBar(initial))
    {
        std::cerr << "删除后无法重新注册\n";
        return 1;
    }
    const AsterMarket copied(market);
    market.clear();
    if (!market.isEmpty() || market.containsBar("MA2705", five) || market.tickCount() || !market.tick("MA2705").isEmpty() || market.exchangeCount() || market.productCount() || market.instrumentCount() ||
        market.containsTradingCalendar("CZCE") || !market.addExchange(exchange) ||
        !market.addProduct(product) || !market.addInstrument(instrument))
    {
        std::cerr << "清空后仍存在资料或残留索引\n";
        return 1;
    }
    if (!copied.instrumentByNativeCode("MA2705") || !copied.containsTradingCalendar("CZCE") ||
        copied.tick("MA2705").lastPrice() != first.lastPrice() ||
        copied.bar("MA2705", five).closePrice() != initial.closePrice())
    {
        std::cerr << "清空原市场影响了副本的基础资料或行情快照\n";
        return 1;
    }

    market = copied;
    AsterMarket moved(std::move(market));
    AsterTick newer(first);
    newer.setDateTime(time.addMSecs(1));
    newer.setLastPrice(2502.0);
    if (!moved.updateTick(newer) || moved.updateTick(first) ||
        moved.tick("MA2705").lastPrice() != 2502.0 || copied.tick("MA2705").lastPrice() != first.lastPrice() ||
        !moved.containsBar("MA2705", five) || !moved.instrumentByNativeCode("MA2705"))
    {
        std::cerr << "市场赋值或移动后行情更新、快照隔离或索引异常\n";
        return 1;
    }
    const AsterTimeZone zone(8 * 3600);
    const AsterDate friday = date.addDays(-3);
    const AsterDate saturday = friday.addDays(1);
    const AsterDateTime evening(friday, AsterTime(21, 0), zone);
    const AsterDateTime overnight(saturday, AsterTime(2, 30), zone);
    const AsterDateTime opening(date, AsterTime(9, 0), zone);
    const AsterDateTime pause(date, AsterTime(10, 15), zone);
    const AsterDateTime resume(date, AsterTime(10, 30), zone);
    const AsterDateTime closing(date, AsterTime(15, 0), zone);
    AsterMarket schedule;
    AsterProduct ma = *moved.product("MA");
    ma.setExchangeCode("CZCE");
    ma.setTradingHours(AsterTradingHours(
        {AsterTimeRange(AsterTime(10, 30), AsterTime(15, 0)),
         AsterTimeRange(AsterTime(9, 0), AsterTime(10, 0)),
         AsterTimeRange(AsterTime(10, 0), AsterTime(10, 15))},
        {AsterTimeRange(AsterTime(21, 0), AsterTime(2, 30))}));
    if (!schedule.addExchange(AsterExchange("CZCE", "郑商所", zone)) || !schedule.addProduct(ma) ||
        !schedule.setTradingCalendar("CZCE", AsterTradingCalendar(friday, date, {AsterTradingDay(date, friday)})) ||
        schedule.state("MA", evening.toTimeZone(AsterTimeZone::utc())) != AsterMarket::State::Open ||
        schedule.nextStateTime(ma, evening) != overnight ||
        schedule.state(ma, overnight.addMSecs(-1)) != AsterMarket::State::Open ||
        schedule.state(ma, overnight) != AsterMarket::State::Closed || schedule.nextStateChange(overnight).first != opening)
    {
        std::cerr << "市场跨周末夜盘或时区转换错误\n";
        return 1;
    }
    if (schedule.state(ma, opening) != AsterMarket::State::Open || schedule.nextStateTime("MA", opening) != pause ||
        schedule.state(ma, pause) != AsterMarket::State::Break || schedule.nextStateTime(ma, pause) != resume ||
        schedule.state(ma, resume) != AsterMarket::State::Open || schedule.nextStateChange(resume).first != closing ||
        schedule.state(ma, closing) != AsterMarket::State::Closed || schedule.nextStateChange(closing).first.isValid())
    {
        std::cerr << "市场连续开市、休市或日历末尾错误\n";
        return 1;
    }
    AsterProduct secondProduct = ma;
    secondProduct.setCode("TA");
    secondProduct.setTradingHours(AsterTradingHours({AsterTimeRange(AsterTime(9, 30), AsterTime(11, 30))}));
    if (!schedule.addProduct(secondProduct) || schedule.nextStateChange(opening).first != opening.addSecs(1800) ||
        schedule.state("TA", evening) != AsterMarket::State::Closed ||
        schedule.nextStateTime("TA", evening) != opening.addSecs(1800))
    {
        std::cerr << "多品种最早状态变化时间错误\n";
        return 1;
    }
    secondProduct.setTradingHours(ma.tradingHours());
    if (!schedule.updateProduct(secondProduct))
    {
        return 1;
    }
    const std::pair<AsterDateTime, std::vector<std::string>> next = schedule.nextStateChange(opening);
    if (next.first != pause || next.second.size() != 2 || next.second.front() == next.second.back() ||
        !schedule.containsProduct(next.second.front()) || !schedule.containsProduct(next.second.back()) ||
        !schedule.nextStateChange(closing).second.empty())
    {
        std::cerr << "同一时刻变化的品种集合错误\n";
        return 1;
    }
    return 0;
}
