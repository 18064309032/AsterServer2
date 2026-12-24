#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

#include "asterapplication.h"
#include "asterbarevent.h"
#include "astermdconnectedevent.h"
#include "astermddisconnectedevent.h"
#include "astermderrorevent.h"
#include "astermdheartbeatevent.h"
#include "astermdloginevent.h"
#include "astermdquoteevent.h"
#include "astermdsubscribeevent.h"
#include "astertickevent.h"

/**
 * @brief 记录 K 线切换时的通知顺序。
 */
class BarReceiver
{
public:
    /**
     * @brief 初始化接收记录。
     */
    BarReceiver()
        : m_sequence()
    {
    }

public:
    /**
     * @brief 在同一订阅中核对事件类型与快照，并在新 K 线开始后退出。
     *
     * @param event K 线通知。
     */
    void onBar(const AsterBarEvent& event)
    {
        if (event.type() == Aster::EventType::BarUpdated && event.bar().closePrice() == 100.0)
        {
            m_sequence += "U";
        }
        else if (event.type() == Aster::EventType::BarCompleted && event.bar().closePrice() == 101.0)
        {
            m_sequence += "C";
        }
        else if (event.type() == Aster::EventType::BarStarted && event.bar().closePrice() == 102.0)
        {
            m_sequence += "S";
            asterApp.quit();
        }
        else
        {
            m_sequence += "!";
            asterApp.exit(1);
        }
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
 * @brief 验证行情事件负载和按具体类型派发的行为。
 *
 * @param argc 启动参数数量。
 * @param argv 启动参数。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main(int argc, char* argv[])
{
    const AsterMdConnectedEvent connected;
    const AsterMdDisconnectedEvent disconnected(0x1001);
    const AsterMdHeartbeatEvent heartbeat(12);
    if (connected.type() != Aster::EventType::MdConnected || disconnected.type() != Aster::EventType::MdDisconnected ||
        heartbeat.type() != Aster::EventType::MdHeartbeatWarning ||
        connected.id() == 0 || connected == disconnected || disconnected.reason() != 0x1001 ||
        heartbeat.seconds() != 12)
    {
        std::cerr << "行情连接或心跳事件异常\n";
        return 1;
    }

    AsterError error(7, "请求失败");
    const AsterMdLoginEvent success = AsterMdLoginEvent(AsterError());
    const AsterMdLoginEvent failure(error);
    const AsterMdErrorEvent single(error);
    const AsterMdErrorEvent batch(error, 123, false);
    error.clear();
    if (success.type() != Aster::EventType::MdLogin || single.type() != Aster::EventType::MdError ||
        !success.isSuccessful() || success.hasError() || failure.isSuccessful() || !failure.hasError() ||
        failure.error().message() != "请求失败" || single.requestId() != 0 || !single.isLast() ||
        single.error().code() != 7 || batch.requestId() != 123 || batch.isLast() || batch.error().code() != 7)
    {
        std::cerr << "登录结果或异步错误上下文丢失\n";
        return 1;
    }

    std::string code("SR501");
    const AsterMdQuoteEvent quote(code);
    const AsterMdSubscribeEvent subscribed(Aster::EventType::MdSubscribed, code, AsterError(), false);
    const AsterMdSubscribeEvent unsubscribed(Aster::EventType::MdUnsubscribed, std::string(), failure.error(), true);
    const AsterMdSubscribeEvent quoteSubscribed(Aster::EventType::MdForQuoteSubscribed, code, AsterError(), true);
    const AsterMdSubscribeEvent quoteUnsubscribed(Aster::EventType::MdForQuoteUnsubscribed, code, failure.error(), false);
    code.clear();
    if (quote.type() != Aster::EventType::MdForQuote ||
        subscribed.type() != Aster::EventType::MdSubscribed ||
        unsubscribed.type() != Aster::EventType::MdUnsubscribed ||
        quoteSubscribed.type() != Aster::EventType::MdForQuoteSubscribed ||
        quoteUnsubscribed.type() != Aster::EventType::MdForQuoteUnsubscribed ||
        quote.nativeInstrumentCode() != "SR501" || subscribed.nativeInstrumentCode() != "SR501" ||
        !subscribed.isSuccessful() || subscribed.hasError() || subscribed.isLast() ||
        !unsubscribed.nativeInstrumentCode().empty() || unsubscribed.isSuccessful() ||
        !unsubscribed.hasError() || unsubscribed.error().code() != 7 || !unsubscribed.isLast() ||
        quoteSubscribed.nativeInstrumentCode() != "SR501" || !quoteSubscribed.isSuccessful() ||
        quoteSubscribed.hasError() || !quoteSubscribed.isLast() ||
        quoteUnsubscribed.nativeInstrumentCode() != "SR501" || !quoteUnsubscribed.hasError() ||
        quoteUnsubscribed.isSuccessful() || quoteUnsubscribed.isLast() || quoteUnsubscribed.error().code() != 7)
    {
        std::cerr << "订阅响应的原生编码、错误或批次标志异常\n";
        return 1;
    }

    AsterTick tick;
    tick.setNativeInstrumentCode("SR501");
    tick.setLastPrice(100.0);
    const AsterTickEvent snapshot(tick);
    tick.setLastPrice(101.0);
    const AsterTickEvent moved(std::move(tick));
    if (snapshot.type() != Aster::EventType::Tick ||
        snapshot.tick().nativeInstrumentCode() != "SR501" || snapshot.tick().lastPrice() != 100.0 ||
        moved.tick().lastPrice() != 101.0)
    {
        std::cerr << "行情快照未独立保存\n";
        return 1;
    }

    AsterBar bar;
    bar.setClosePrice(100.0);
    const AsterBarEvent updated(Aster::EventType::BarUpdated, bar);
    bar.setClosePrice(101.0);
    const AsterBarEvent completed(Aster::EventType::BarCompleted, bar);
    bar.setClosePrice(102.0);
    const AsterBarEvent started(Aster::EventType::BarStarted, std::move(bar));
    try
    {
        AsterBarEvent(Aster::EventType::MdLogin, updated.bar());
        std::cerr << "K 线事件接受了登录类型\n";
        return 1;
    }
    catch (const std::invalid_argument&)
    {
    }

    try
    {
        AsterMdSubscribeEvent(Aster::EventType::BarStarted, "SR501", AsterError(), true);
        std::cerr << "订阅响应接受了 K 线类型\n";
        return 1;
    }
    catch (const std::invalid_argument&)
    {
    }

    AsterApplication app(argc, argv);
    BarReceiver receiver;
    BarReceiver peer;
    if (updated.bar().closePrice() != 100.0 ||
        !app.subscribe(&receiver, &BarReceiver::onBar) ||
        !app.subscribe(&peer, &BarReceiver::onBar))
    {
        std::cerr << "K 线快照或订阅异常\n";
        return 1;
    }

    app.post(updated);
    app.post(completed);
    app.unsubscribe<AsterBarEvent>(&peer);
    app.post(started);
    const int status = app.exec();
    app.unsubscribe(&receiver);
    app.unsubscribe(&peer);
    if (status != 0 || receiver.sequence() != "UCS" || !peer.sequence().empty())
    {
        std::cerr << "K 线事件派发顺序或退订异常\n";
        return 1;
    }
    return 0;
}
