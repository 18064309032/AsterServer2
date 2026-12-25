#include <functional>
#include <thread>

#include "astereventengine.h"
#include "events/market/asterbarevent.h"
#include "events/market/astertickevent.h"

/**
 * @brief 验证跨线程投递、共享快照及队列中旧订阅失效。
 */
class MarketObserver
{
public:
    /**
     * @brief 借用主循环直到测试结束。
     *
     * @param engine 主循环。
     */
    explicit MarketObserver(AsterEventEngine& engine)
        : loop(engine)
    {
    }

    /**
     * @brief 等主循环启动后再请求退出。
     *
     * @param event 启动事件。
     */
    void onStart(const AsterStartEvent&)
    {
        loop.quit();
    }

    /**
     * @brief 记录标准行情的事件编号。
     *
     * @param event 本次行情快照。
     */
    void onTick(const AsterTickEvent& event)
    {
        tickId = event.id();
        price = event.tick().lastPrice();
    }

    /**
     * @brief 核对进行中与已完成的 K 线快照。
     *
     * @param event 当前 K 线。
     */
    void onBar(const AsterBarEvent& event)
    {
        bars += event.bar().isCompleted() ? 'C' : 'U';
    }

    AsterEventEngine& loop; ///< 测试主循环。
    std::uint64_t tickId = 0; ///< 最近事件编号。
    double price = 0; ///< 最新价。
    std::string bars; ///< K 线更新顺序。
};

/**
 * @brief 在工作线程构造快照并修改原始行情。
 *
 * @param engine 主循环。
 */
static void sendMarketData(AsterEventEngine& engine)
{
    AsterTick tick;
    tick.setLastPrice(123.5);
    engine.post(AsterTickEvent(tick));
    tick.setLastPrice(0);
    AsterBar bar;
    bar.setCompleted(false);
    engine.post(AsterBarEvent(bar));
    bar.setCompleted(true);
    engine.post(AsterBarEvent(bar));
}

/**
 * @brief 验证多订阅者和退订后重新订阅的行为。
 *
 * @param argc 启动参数数量。
 * @param argv 主程序的启动参数。
 *
 * @return 成功返回零。
 */
int main(int argc, char* argv[])
{
    AsterEventEngine engine(argc, argv);
    MarketObserver first(engine);
    MarketObserver second(engine);
    if (!engine.subscribe(&first, &MarketObserver::onTick) || engine.subscribe(&first, &MarketObserver::onTick) ||
        !engine.subscribe(&second, &MarketObserver::onTick) || !engine.subscribe(&first, &MarketObserver::onBar) ||
        !engine.subscribe(&second, &MarketObserver::onBar))
    {
        return 1;
    }
    std::thread worker(sendMarketData, std::ref(engine));
    worker.join();
    if (!engine.unsubscribe<AsterBarEvent>(&second) || !engine.subscribe(&second, &MarketObserver::onBar))
    {
        return 2;
    }
    engine.subscribe(&first, &MarketObserver::onStart);
    const int code = engine.exec();
    return code == 0 && first.tickId != 0 && first.tickId == second.tickId && first.price == 123.5 &&
        second.price == first.price && first.bars == "UC" && second.bars.empty() &&
        engine.unsubscribe(&first) == 3 && engine.unsubscribe(&second) == 2 ? 0 : 3;
}
