#include <string>
#include <vector>

#include "astereventengine.h"
#include "events/market/astertickevent.h"
#include "events/market/asterbarevent.h"
#include "events/market/astermarketstateevent.h"
#include "events/market/astermarketerrorevent.h"
#include "astermarketengine.h"
#include "testmdapi.h"

/**
 * @brief 记录标准行情和各周期的事件顺序，验证闭市收线和市场状态定时调度。
 */
class MarketReceiver
{
public:
    /**
     * @brief 创建空记录。
     *
     * @param loop 测试主循环。
     * @param engine 接收模拟行情的引擎。
     */
    MarketReceiver(AsterEventEngine& loop, AsterMarketEngine& engine)
        : m_loop(loop)
        , m_engine(engine)
        , m_ticks()
        , m_minute()
        , m_five()
    {
    }

public:
    /**
     * @brief 确认 SDK 创建失败时只发布初始化错误，未进入注册前置和登录流程。
     *
     * @param event 行情错误通知。
     */
    void onInitError(const AsterMarketErrorEvent& event)
    {
        const TestMdApi& sdk = TestMdApi::instance();
        m_loop.exit(event.error().code() == -1 && sdk.startup() == "./offline-md/|tcp|unicast" &&
                    sdk.requests().empty() && sdk.requestId() == 0 ? 0 : 13);
    }

    /**
     * @brief 将行情排在启动事件派发之后，不依赖各订阅者的执行顺序。
     *
     * @param event 启动通知。
     */
    void onStart(const AsterStartEvent&)
    {
        const AsterTimeZone zone(8 * 3600);
        const AsterDate friday(2021, 1, 8);
        const AsterDate monday(2021, 1, 11);
        const AsterDateTime open(friday, AsterTime(21, 0), zone);
        AsterTick tick;
        tick.setNativeInstrumentCode("unknown");
        tick.setDateTime(open);
        tick.setTradingDate(friday);
        tick.setLastPrice(2500);
        tick.setVolume(10);
        tick.setTurnover(25000);
        m_loop.post(&m_engine, &AsterMdSpi::onTick, tick);
        tick.setNativeInstrumentCode("MA705");
        m_loop.post(&m_engine, &AsterMdSpi::onLogin, AsterError());
        m_loop.post(&m_engine, &AsterMdSpi::onDisconnected, 1);
        tick.setLastPrice(2400);
        m_loop.post(&m_engine, &AsterMdSpi::onTick, tick);
        m_loop.post(&m_engine, &AsterMdSpi::onLogin, AsterError());
        m_loop.post(&m_engine, &AsterMdSpi::onLogout, AsterError());
        m_loop.post(&m_engine, &AsterMdSpi::onTick, tick);
        m_loop.post(&m_engine, &AsterMdSpi::onLogin, AsterError());
        tick.setLastPrice(2500);
        m_loop.post(&m_engine, &AsterMdSpi::onTick, tick);
        tick.setDateTime(AsterDateTime(monday, AsterTime(21, 0, 20), zone));
        tick.setTradingDate(monday);
        tick.setReceiveTime(open.addSecs(20));
        tick.setVolume(11);
        tick.setTurnover(27501);
        tick.setLastPrice(2501);
        m_loop.post(&m_engine, &AsterMdSpi::onTick, tick);
        tick.setDateTime(AsterDateTime(AsterDate(), AsterTime(21, 1), zone));
        tick.setReceiveTime(open.addSecs(60));
        tick.setLastPrice(2502);
        tick.setVolume(12);
        tick.setTurnover(30003);
        m_loop.post(&m_engine, &AsterMdSpi::onTick, tick);
        tick.setDateTime(open);
        m_loop.post(&m_engine, &AsterMdSpi::onTick, tick);
        tick.setDateTime(AsterDateTime());
        m_loop.post(&m_engine, &AsterMdSpi::onTick, tick);

        AsterTick quote;
        quote.setNativeInstrumentCode("MA705");
        quote.setTradingDate(monday);
        quote.setDateTime(open.addSecs(65));
        quote.setBid1(AsterPriceLevel(2501, 3));
        m_loop.post(&m_engine, &AsterMdSpi::onTick, quote);
        m_loop.post(AsterMarketStateEvent("CZCE", "MA", AsterMarket::State::Closed, open.addSecs(19800)));
    }

    /**
     * @brief 核对实时测试品种的初始状态与定时器边界。
     *
     * @param event 市场状态事件。
     */
    void onMarketState(const AsterMarketStateEvent& event)
    {
        if (event.productCode() != "TA")
        {
            return;
        }
        if (event.state() == AsterMarket::State::Open)
        {
            m_states += 'O';
        }
        else if (event.state() == AsterMarket::State::Closed)
        {
            m_states += 'C';
            if (m_states == "OC" && m_minute == "SUCSC" && m_five == "SUUC")
            {
                m_loop.quit();
            }
        }
    }

    /**
     * @brief 模拟已入队的连接和登录回调晚于 SDK 释放执行。
     *
     * @param event 停止通知。
     */
    void onStop(const AsterStopEvent&)
    {
        m_loop.post(&m_engine, &AsterMdSpi::onConnected);
        m_loop.post(&m_engine, &AsterMdSpi::onLogin, AsterError());
    }

    /**
     * @brief 保存标准行情的独立副本。
     *
     * @param tick 标准行情。
     */
    void onTick(const AsterTickEvent& tick)
    {
        m_ticks.push_back(tick.tick());
    }

    /**
     * @brief 用相同周期的上一根完成标志区分新线和更新。
     *
     * @param event 当前 K 线快照。
     */
    void onBar(const AsterBarEvent& event)
    {
        const AsterBar& bar = event.bar();
        const std::string& history = bar.interval() == AsterInterval::minutes(1) ? m_minute : m_five;
        record(bar, bar.isCompleted() ? 'C' : (history.empty() || history.back() == 'C' ? 'S' : 'U'));
        if (m_states == "OC" && m_minute == "SUCSC" && m_five == "SUUC")
        {
            m_loop.quit();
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
            m_loop.exit(10);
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
            m_loop.exit(11);
        }
    }

private:
    AsterEventEngine& m_loop; ///< 测试主循环。
    AsterMarketEngine& m_engine; ///< 接收模拟行情的引擎。
    std::vector<AsterTick> m_ticks; ///< 收到的标准行情。
    std::string m_minute; ///< 一分钟事件顺序。
    std::string m_states; ///< 实时品种的状态顺序。
    std::string m_five; ///< 五分钟事件顺序。
};

/**
 * @brief 通过真实应用循环离线验证行情清洗、多周期合成和停机退订。
 *
 * @param argc 启动参数数量。
 * @param argv 主程序的启动参数。
 *
 * @return 成功返回零，其他值标识失败阶段。
 */
int main(int argc, char* argv[])
{
    AsterEventEngine app(argc, argv);
    AsterMarketEngine engine(&app);
    MarketReceiver receiver(app, engine);
    if (argc == 2 && std::string(argv[1]) == "init-failure")
    {
        TestMdApi::failCreation = true;
        app.subscribe(&receiver, &MarketReceiver::onInitError);
        const int result = app.exec();
        app.unsubscribe(&receiver);
        return result;
    }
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
    product.setType(AsterProduct::Type::Futures);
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
    instrument.setLifePhase(AsterInstrument::LifePhase::Started);
    if (!market.addExchange(exchange) || !market.addProduct(product) || !market.addInstrument(instrument) ||
        !market.setTradingCalendar("CZCE", calendar))
    {
        return 1;
    }

    // 选择远离午夜的固定时区，使用真实主循环验证一次性定时器。
    const AsterDateTime utc = AsterDateTime::currentDateTimeUtc();
    const AsterTimeZone testZone(utc.time().hour() < 12 ? 6 * 3600 : -6 * 3600);
    const AsterDateTime local = utc.toTimeZone(testZone);
    product.setCode("TA");
    product.setExchangeCode("SHFE");
    product.setTradingHours(AsterTradingHours({AsterTimeRange(local.addSecs(-60).time(), local.addSecs(1).time())}));
    if (!market.addExchange(AsterExchange("SHFE", "测试交易所", testZone)) || !market.addProduct(product) ||
        !market.setTradingCalendar("SHFE", AsterTradingCalendar(local.date(), local.date(), {AsterTradingDay(local.date())})))
    {
        return 14;
    }

    const AsterInterval minute = AsterInterval::minutes(1);
    const AsterInterval five = AsterInterval::minutes(5);
    if (engine.setIntervals(std::vector<AsterInterval>{five, minute}) ||
        !engine.setIntervals(std::vector<AsterInterval>{minute, minute}) ||
        engine.intervals() != std::vector<AsterInterval>{minute, five})
    {
        return 2;
    }

    if (!app.subscribe(&receiver, &MarketReceiver::onStart) ||
        !app.subscribe(&receiver, &MarketReceiver::onStop) ||
        !app.subscribe(&receiver, &MarketReceiver::onTick) ||
        !app.subscribe(&receiver, &MarketReceiver::onMarketState) ||
        !app.subscribe(&receiver, &MarketReceiver::onBar))
    {
        app.unsubscribe(&receiver);
        return 3;
    }
    TestMdApi& sdk = TestMdApi::instance();
    if (!sdk.startup().empty())
    {
        app.unsubscribe(&receiver);
        return 4;
    }

    if (!app.post(&AsterMarketEngine::onMarketLoaded, market))
    {
        return 12;
    }
    market.clear();

    const int status = app.exec();
    app.unsubscribe(&receiver);
    if (sdk.startup() != "./offline-md/|tcp|unicast|spi|front=tcp://localhost:1234|front=tcp://localhost:1235|init" ||
        !sdk.released() || sdk.requests() != "SMA705SMA705SMA705" ||
        !engine.market().containsInstrument("MA2705") || status != 0 || !receiver.valid() ||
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
