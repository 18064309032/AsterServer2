#include <string>
#include <vector>

#include "asterapplication.h"
#include "asterctpaddress.h"
#include "asterevent.h"
#include "astermarketengine.h"

/**
 * @brief 记录标准行情和各周期的事件顺序，等待定时器完成最后两根线。
 */
class MarketReceiver
{
public:
    /**
     * @brief 创建空记录。
     */
    MarketReceiver()
        : m_ticks()
        , m_minute()
        , m_five()
    {
    }

public:
    /**
     * @brief 保存标准行情的独立副本。
     *
     * @param tick 标准行情。
     */
    void onTick(const AsterTick& tick)
    {
        m_ticks.push_back(tick);
    }

    /**
     * @brief 记录新线。
     *
     * @param bar 开始快照。
     */
    void onStarted(const AsterBar& bar)
    {
        record(bar, 'S');
    }

    /**
     * @brief 记录更新。
     *
     * @param bar 更新快照。
     */
    void onUpdated(const AsterBar& bar)
    {
        record(bar, 'U');
    }

    /**
     * @brief 两个周期都结束后退出。
     *
     * @param bar 完成快照。
     */
    void onCompleted(const AsterBar& bar)
    {
        record(bar, 'C');
        if (m_minute == "SUCSC" && m_five == "SUUC")
        {
            asterApp.quit();
        }
    }

public:
    /**
     * @brief 核对周五夜盘的日期映射和仅有盘口的行情。
     *
     * @return 有效输入各收到一次且时间与编码正确时返回真。
     */
    bool valid() const
    {
        return m_ticks.size() == 4 && m_ticks.front().instrumentCode() == "MA2705" &&
            m_ticks.front().nativeInstrumentCode() == "MA705" &&
            m_ticks.front().tradingDate() == AsterDate(2021, 1, 11) &&
            m_ticks.at(1).dateTime().date() == AsterDate(2021, 1, 8) &&
            m_ticks.at(2).dateTime().date() == AsterDate(2021, 1, 8) &&
            m_ticks.back().hasBid() && m_minute == "SUCSC" && m_five == "SUUC";
    }

private:
    /**
     * @brief 分周期记录并核对快照的完成标记。
     *
     * @param bar 收到的快照。
     * @param change 对应的事件。
     */
    void record(const AsterBar& bar, char change)
    {
        if (bar.isCompleted() != (change == 'C') || bar.instrumentCode() != "MA2705")
        {
            asterApp.exit(10);
            return;
        }
        if (bar.interval() == AsterInterval::minutes(1))
        {
            m_minute += change;
        }
        else if (bar.interval() == AsterInterval::minutes(5))
        {
            m_five += change;
        }
        else
        {
            asterApp.exit(11);
        }
    }

private:
    std::vector<AsterTick> m_ticks; ///< 收到的标准行情。
    std::string m_minute; ///< 一分钟事件顺序。
    std::string m_five; ///< 五分钟事件顺序。
};

/**
 * @brief 通过真实应用循环离线验证行情清洗、多周期合成和停机退订。
 *
 * @param argc 启动参数数量。
 * @param argv 启动参数。
 *
 * @return 成功返回零，其他值标识失败阶段。
 */
int main(int argc, char* argv[])
{
    AsterApplication app(argc, argv);
    app.setThreadCount(1);
    AsterMarketEngine engine;
    AsterMarket market;
    const AsterTimeZone zone(8 * 3600);
    const AsterExchange exchange("CZCE", "郑州商品交易所", zone);
    const AsterDate friday(2021, 1, 8);
    const AsterDate monday(2021, 1, 11);
    const AsterTradingCalendar calendar(friday, monday,
        std::vector<AsterTradingDay>{AsterTradingDay(friday), AsterTradingDay(monday, friday)});
    AsterProduct product;
    product.setExchangeCode("CZCE");
    product.setCode("MA");
    product.setName("甲醇");
    product.setType(Aster::ProductType::Futures);
    product.setCurrency("CNY");
    product.setTradingHours(AsterTradingHours(
        std::vector<AsterTimeRange>{AsterTimeRange(AsterTime(9, 0), AsterTime(11, 30))},
        std::vector<AsterTimeRange>{AsterTimeRange(AsterTime(21, 0), AsterTime(2, 30))}));
    AsterInstrument instrument;
    instrument.setProductCode("MA");
    instrument.setDelivery(2027, 5);
    instrument.setNativeCode("MA705");
    instrument.setName("甲醇2705");
    instrument.setMultiplier(10);
    instrument.setPriceTick(1.0);
    instrument.setMinLimitOrderVolume(1);
    instrument.setMaxLimitOrderVolume(100);
    instrument.setOpenDate(AsterDate(2020, 5, 1));
    instrument.setExpireDate(AsterDate(2027, 5, 15));
    instrument.setLifePhase(Aster::InstrumentLifePhase::Started);
    if (!market.addExchange(exchange) || !market.addProduct(product) || !market.addInstrument(instrument) ||
        !market.setTradingCalendar("CZCE", calendar))
    {
        return 1;
    }

    const AsterInterval minute = AsterInterval::minutes(1);
    const AsterInterval five = AsterInterval::minutes(5);
    if (engine.setIntervals(std::vector<AsterInterval>{five, minute}) ||
        !engine.setIntervals(std::vector<AsterInterval>{minute, minute}) ||
        engine.intervals() != std::vector<AsterInterval>{minute, five})
    {
        return 2;
    }

    MarketReceiver receiver;
    if (!app.subscribe(AsterEvent::TickReceived, &receiver, &MarketReceiver::onTick) ||
        !app.subscribe(AsterEvent::BarStarted, &receiver, &MarketReceiver::onStarted) ||
        !app.subscribe(AsterEvent::BarUpdated, &receiver, &MarketReceiver::onUpdated) ||
        !app.subscribe(AsterEvent::BarCompleted, &receiver, &MarketReceiver::onCompleted))
    {
        app.unsubscribe(&receiver);
        return 3;
    }
    const AsterCtpAddress address("tcp://localhost:1234");
    if (engine.start(address) || !engine.isRunning() || !engine.start(address))
    {
        app.unsubscribe(&receiver);
        return 4;
    }

    app.post(AsterEvent::MarketLoaded, market);
    market.clear();

    const AsterDateTime open(friday, AsterTime(21, 0), zone);
    AsterTick tick;
    tick.setNativeInstrumentCode("unknown");
    tick.setDateTime(open);
    tick.setTradingDate(friday);
    tick.setLastPrice(2500);
    tick.setVolume(10);
    tick.setTurnover(25000);
    app.post(AsterEvent::MdTickReceived, tick);
    tick.setNativeInstrumentCode("MA705");
    app.post(AsterEvent::MdTickReceived, tick);
    tick.setDateTime(AsterDateTime(monday, AsterTime(21, 0, 20), zone));
    tick.setTradingDate(monday);
    tick.setReceiveTime(open.addSecs(20));
    tick.setVolume(11);
    tick.setTurnover(27501);
    tick.setLastPrice(2501);
    app.post(AsterEvent::MdTickReceived, tick);
    tick.setDateTime(AsterDateTime(AsterDate(), AsterTime(21, 1), zone));
    tick.setReceiveTime(open.addSecs(60));
    tick.setLastPrice(2502);
    tick.setVolume(12);
    tick.setTurnover(30003);
    app.post(AsterEvent::MdTickReceived, tick);
    tick.setDateTime(open);
    app.post(AsterEvent::MdTickReceived, tick);
    tick.setDateTime(AsterDateTime());
    app.post(AsterEvent::MdTickReceived, tick);

    AsterTick quote;
    quote.setNativeInstrumentCode("MA705");
    quote.setTradingDate(monday);
    quote.setDateTime(open.addSecs(65));
    quote.setBid1(AsterPriceLevel(2501, 3));
    app.post(AsterEvent::MdTickReceived, quote);

    const int status = app.exec();
    engine.stop();
    engine.stop();
    app.unsubscribe(&receiver);
    if (!engine.market().containsInstrument("MA2705") || status != 0 || engine.isRunning() || app.unsubscribe(&engine) != 0 || !receiver.valid() ||
        !engine.market().tick("MA2705").hasBid() || !engine.market().bar("MA2705", minute).isCompleted() ||
        engine.market().bar("MA2705", five).closePrice() != 2502)
    {
        return 5;
    }
    if (engine.setIntervals(std::vector<AsterInterval>{five}) || engine.market().containsBar("MA2705", minute) ||
        !engine.market().containsBar("MA2705", five))
    {
        return 6;
    }
    return 0;
}
