#include <iostream>
#include <string>

#include "asterapplication.h"
#include "asterbar.h"
#include "astertick.h"

/**
 * @brief 记录原始行情、标准行情及 K 线通知顺序。
 */
class MarketReceiver
{
public:
    /**
     * @brief 初始化接收记录。
     */
    MarketReceiver()
        : m_sequence()
    {
    }

public:
    /**
     * @brief 验证原始行情仍保留投递时的快照。
     *
     * @param tick 柜台原始行情。
     */
    void onMdTick(const AsterTick& tick)
    {
        m_sequence += tick.nativeInstrumentCode() == "MA705" && tick.instrumentCode().empty() ? 'M' : '!';
    }

    /**
     * @brief 验证标准行情独立派发。
     *
     * @param tick 已映射合约编码的行情。
     */
    void onTick(const AsterTick& tick)
    {
        m_sequence += tick.instrumentCode() == "MA2705" ? 'T' : '!';
    }

    /**
     * @brief 核对更新中的 K 线。
     *
     * @param bar 更新快照。
     */
    void onUpdated(const AsterBar& bar)
    {
        m_sequence += bar.closePrice() == 100.0 ? 'U' : '!';
    }

    /**
     * @brief 核对完成的 K 线。
     *
     * @param bar 完成快照。
     */
    void onCompleted(const AsterBar& bar)
    {
        m_sequence += bar.closePrice() == 101.0 ? 'C' : '!';
    }

    /**
     * @brief 收到新 K 线后结束测试。
     *
     * @param bar 开始快照。
     */
    void onStarted(const AsterBar& bar)
    {
        m_sequence += bar.closePrice() == 102.0 ? 'S' : '!';
        asterApp.quit();
    }

public:
    /**
     * @brief 读取回调顺序。
     *
     * @return 当前接收者持有的顺序记录。
     */
    const std::string& sequence() const noexcept
    {
        return m_sequence;
    }

private:
    std::string m_sequence; ///< 按实际调用顺序记录的通知。
};

/**
 * @brief 验证行情事件负载和按标识派发的行为。
 *
 * @param argc 启动参数数量。
 * @param argv 启动参数。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main(int argc, char* argv[])
{
    AsterApplication app(argc, argv);
    MarketReceiver receiver;
    MarketReceiver peer;
    if (!app.subscribe(AsterEvent::MdTickReceived, &receiver, &MarketReceiver::onMdTick) ||
        !app.subscribe(AsterEvent::TickReceived, &receiver, &MarketReceiver::onTick) ||
        !app.subscribe(AsterEvent::BarUpdated, &receiver, &MarketReceiver::onUpdated) ||
        !app.subscribe(AsterEvent::BarCompleted, &receiver, &MarketReceiver::onCompleted) ||
        !app.subscribe(AsterEvent::BarStarted, &receiver, &MarketReceiver::onStarted) ||
        !app.subscribe(AsterEvent::BarUpdated, &peer, &MarketReceiver::onUpdated) ||
        !app.subscribe(AsterEvent::BarCompleted, &peer, &MarketReceiver::onCompleted))
    {
        return 1;
    }

    AsterTick tick;
    tick.setNativeInstrumentCode("MA705");
    app.post(AsterEvent::MdTickReceived, tick);
    tick.setInstrumentCode("MA2705");
    app.post(AsterEvent::TickReceived, tick);

    AsterBar bar;
    bar.setClosePrice(100.0);
    app.post(AsterEvent::BarUpdated, bar);
    bar.setClosePrice(101.0);
    app.post(AsterEvent::BarCompleted, bar);
    app.unsubscribe(AsterEvent::BarUpdated, &peer);
    bar.setClosePrice(102.0);
    app.post(AsterEvent::BarStarted, bar);
    const int status = app.exec();
    app.unsubscribe(&receiver);
    app.unsubscribe(&peer);
    if (status != 0 || receiver.sequence() != "MTUCS" || peer.sequence() != "C")
    {
        std::cerr << "K 线事件派发顺序或退订异常\n";
        return 1;
    }
    return 0;
}
