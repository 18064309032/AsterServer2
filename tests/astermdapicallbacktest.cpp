#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <string>
#include <thread>
#include <vector>

#include "asterapplication.h"
#include "astermdapi.h"
#include "astertick.h"
#include "testmdapi.h"

/**
 * @brief 从应用主线程处理事件并驱动下一阶段的离线 SDK 响应。
 */
class MdReceiver
{
public:
    /**
     * @brief 创建尚未连接的测试会话。
     */
    MdReceiver()
        : m_api()
        , m_trace()
    {
    }

    /**
     * @brief 先停止 SDK，再撤销未派发的通知。
     */
    ~MdReceiver()
    {
        m_api.stop();
        asterApp.unsubscribe(this);
    }

public:
    /**
     * @brief 在主线程显式提交登录，首次登录模拟通用错误，重连后模拟登录响应失败。
     */
    void onConnected()
    {
        if (!asterApp.isCurrentThread() ||
            m_api.state() != Aster::CtpState::Connected || m_api.login() ||
            m_api.state() != Aster::CtpState::LoggingIn || !m_api.login())
        {
            asterApp.exit(2);
            return;
        }

        m_trace += 'C';
        TestMdApi& sdk = TestMdApi::instance();
        CThostFtdcRspInfoField error{};
        error.ErrorID = 7;
        if (sdk.requests().empty())
        {
            sdk.spi().OnRspError(&error, sdk.requestId(), true);
        }
        else
        {
            sdk.spi().OnRspUserLogin(nullptr, &error, sdk.requestId(), true);
        }
    }

    /**
     * @brief 检查断开时的状态后模拟重连。
     *
     * @param reason 前置断开原因。
     */
    void onDisconnected(int reason)
    {
        m_trace += reason == 1 && !m_api.tradingDate().isValid() && !m_api.isConnected() ? 'D' : '!';
        TestMdApi::instance().spi().OnFrontConnected();
    }

    /**
     * @brief 首次失败后重试，登录成功后提交订阅，重连失败后结束。
     *
     * @param error 登录结果。
     */
    void onLogin(const AsterError& error)
    {
        TestMdApi& sdk = TestMdApi::instance();
        if (error.hasError())
        {
            m_trace += error.code() == 7 && m_api.state() == Aster::CtpState::Connected ? 'F' : '!';
            if (sdk.requests().empty())
            {
                retryLogin();
            }
            else
            {
                m_api.stop();
                m_api.stop();
                asterApp.quit();
            }
            return;
        }

        const std::vector<std::string> codes{"MA705", "rb2705"};
        if (!m_api.isLoggedIn() || m_api.tradingDate() != AsterDate(2027, 1, 5) ||
            m_api.subscribe(codes) || m_api.unsubscribe("MA705") || m_api.subscribeForQuote("MA705") ||
            m_api.unsubscribeForQuote("MA705").code() != -3 ||
            sdk.requests() != "SMA705rb2705TMA705QMA705UMA705")
        {
            asterApp.exit(5);
            return;
        }

        m_trace += 'L';
        std::thread worker(&MdReceiver::sendMarketData);
        worker.join();
    }

    /**
     * @brief 校验 SDK 传入的心跳间隔。
     *
     * @param seconds 距上次接收数据的秒数。
     */
    void onHeartbeat(int seconds)
    {
        m_trace += seconds == 15 ? 'H' : '!';
    }

    /**
     * @brief 核对行情订阅响应。
     *
     * @param code 原生合约编码。
     * @param error 操作结果。
     * @param isLast 是否为最后一条响应。
     */
    void onSubscribed(const std::string& code, const AsterError& error, bool isLast)
    {
        m_trace += code == "MA705" && !error && !isLast ? 'S' : '!';
    }

    /**
     * @brief 核对行情退订响应。
     *
     * @param code 原生合约编码。
     * @param error 操作结果。
     * @param isLast 是否为最后一条响应。
     */
    void onUnsubscribed(const std::string& code, const AsterError& error, bool isLast)
    {
        m_trace += code == "MA705" && !error && isLast ? 'T' : '!';
    }

    /**
     * @brief 核对询价订阅响应。
     *
     * @param code 原生合约编码。
     * @param error 操作结果。
     * @param isLast 是否为最后一条响应。
     */
    void onForQuoteSubscribed(const std::string& code, const AsterError& error, bool isLast)
    {
        m_trace += code.empty() && error.code() == 7 && isLast ? 'Q' : '!';
    }

    /**
     * @brief 核对询价退订响应。
     *
     * @param code 原生合约编码。
     * @param error 操作结果。
     * @param isLast 是否为最后一条响应。
     */
    void onForQuoteUnsubscribed(const std::string& code, const AsterError& error, bool isLast)
    {
        m_trace += code.empty() && error.code() == -1 && isLast ? 'U' : '!';
    }

    /**
     * @brief 检查工作线程退出后快照仍然有效。
     *
     * @param tick 原始行情快照。
     */
    void onTick(const AsterTick& tick)
    {
        const bool valid = asterApp.isCurrentThread() &&
            tick.nativeInstrumentCode() == "MA705" && tick.instrumentCode().empty() &&
            tick.tradingDate() == AsterDate(2027, 1, 5) && tick.dateTime().date() == AsterDate(2027, 1, 4) &&
            tick.dateTime().time() == AsterTime(21, 1, 2, 500) && tick.lastPrice() == 123.5 &&
            std::isnan(tick.closePrice()) && tick.bid1().price() == 123 && tick.ask5().volume() == 9;
        m_trace += valid ? 'K' : '!';
    }

    /**
     * @brief 检查询价通知的原生合约编码。
     *
     * @param code 询价原生合约编码。
     */
    void onQuote(const std::string& code)
    {
        m_trace += code == "MA705" ? 'P' : '!';
    }

    /**
     * @brief 检查通用错误保留请求上下文，缺失行情和询价数据使用本地错误。
     *
     * @param error 异步错误。
     * @param requestId 请求编号。
     * @param isLast 是否为最后一条响应。
     */
    void onError(const AsterError& error, int requestId, bool isLast)
    {
        if (requestId == 0)
        {
            m_trace += isLast && error.code() == -1 ? 'N' : '!';
            return;
        }
        m_trace += requestId == 88 && !isLast && error.code() == 7 ? 'E' : '!';
    }

public:
    /**
     * @brief 订阅后通过 SDK 入口触发首次连接。
     *
     * @param address 离线前置地址。
     *
     * @return 通知顺序和释放状态均正确返回 true。
     */
    bool run(const AsterCtpAddress& address)
    {
        if (!asterApp.subscribe(AsterEvent::MdConnected, this, &MdReceiver::onConnected) ||
            !asterApp.subscribe(AsterEvent::MdDisconnected, this, &MdReceiver::onDisconnected) ||
            !asterApp.subscribe(AsterEvent::MdLoginFinished, this, &MdReceiver::onLogin) ||
            !asterApp.subscribe(AsterEvent::MdHeartbeatWarning, this, &MdReceiver::onHeartbeat) ||
            !asterApp.subscribe(AsterEvent::MdSubscribed, this, &MdReceiver::onSubscribed) ||
            !asterApp.subscribe(AsterEvent::MdUnsubscribed, this, &MdReceiver::onUnsubscribed) ||
            !asterApp.subscribe(AsterEvent::MdForQuoteSubscribed, this, &MdReceiver::onForQuoteSubscribed) ||
            !asterApp.subscribe(AsterEvent::MdForQuoteUnsubscribed, this, &MdReceiver::onForQuoteUnsubscribed) ||
            !asterApp.subscribe(AsterEvent::MdTickReceived, this, &MdReceiver::onTick) ||
            !asterApp.subscribe(AsterEvent::MdForQuoteReceived, this, &MdReceiver::onQuote) ||
            !asterApp.subscribe(AsterEvent::MdError, this, &MdReceiver::onError))
        {
            return false;
        }

        if (m_api.start(address) || !m_api.start(address) || m_api.state() != Aster::CtpState::Connecting)
        {
            return false;
        }
        TestMdApi& sdk = TestMdApi::instance();
        sdk.spi().OnFrontConnected();
        if (!m_trace.empty() || m_api.state() != Aster::CtpState::Connecting)
        {
            return false;
        }

        const int status = asterApp.exec();
        if (status != 0 || !sdk.released() || m_api.state() != Aster::CtpState::Disconnected ||
            m_trace != "CFLSTQUHENKPNDCF")
        {
            std::cerr << "行情通知顺序或状态错误 " << m_trace << '\n';
            return false;
        }
        return true;
    }

private:
    /**
     * @brief 验证提交失败回滚、过期请求过滤和分段登录响应。
     */
    void retryLogin()
    {
        TestMdApi& sdk = TestMdApi::instance();
        const int first = sdk.requestId();
        if (m_api.login("", "reject", "").code() != -2 || m_api.state() != Aster::CtpState::Connected ||
            m_api.login("9999", "user", "test"))
        {
            asterApp.exit(3);
            return;
        }
        CThostFtdcRspUserLoginField login{};
        std::memcpy(login.TradingDay, "20270105", 9);
        sdk.spi().OnRspUserLogin(&login, nullptr, first, true);
        sdk.spi().OnRspUserLogin(&login, nullptr, sdk.requestId(), false);
        if (m_api.isLoggedIn() || m_trace != "CF")
        {
            asterApp.exit(4);
            return;
        }
        sdk.spi().OnRspUserLogin(&login, nullptr, sdk.requestId(), true);
    }

private:
    /**
     * @brief 从工作线程投递一批回报，断线后的快照应被丢弃。
     */
    static void sendMarketData()
    {
        CThostFtdcMdSpi& spi = TestMdApi::instance().spi();
        CThostFtdcRspInfoField error{};
        error.ErrorID = 7;
        CThostFtdcSpecificInstrumentField instrument{};
        std::memcpy(instrument.InstrumentID, "MA705", 6);
        spi.OnRspSubMarketData(&instrument, nullptr, 0, false);
        spi.OnRspUnSubMarketData(&instrument, nullptr, 0, true);
        spi.OnRspSubForQuoteRsp(nullptr, &error, 0, true);
        spi.OnRspUnSubForQuoteRsp(nullptr, nullptr, 0, true);
        spi.OnHeartBeatWarning(15);
        spi.OnRspError(&error, 88, false);
        spi.OnRtnDepthMarketData(nullptr);

        CThostFtdcDepthMarketDataField md{};
        std::memcpy(md.InstrumentID, "MA705", 6);
        std::memcpy(md.TradingDay, "20270105", 9);
        std::memcpy(md.ActionDay, "20270104", 9);
        std::memcpy(md.UpdateTime, "21:01:02", 9);
        md.UpdateMillisec = 500;
        md.LastPrice = 123.5;
        md.ClosePrice = (std::numeric_limits<double>::max)();
        md.BidPrice1 = 123;
        md.AskVolume5 = 9;
        spi.OnRtnDepthMarketData(&md);
        CThostFtdcForQuoteRspField quote{};
        std::memcpy(quote.InstrumentID, "MA705", 6);
        spi.OnRtnForQuoteRsp(&quote);
        spi.OnRtnForQuoteRsp(nullptr);

        spi.OnFrontDisconnected(1);
        spi.OnRtnDepthMarketData(&md);
    }

private:
    AsterMdApi m_api; ///< 测试会话。
    std::string m_trace; ///< 通知顺序，感叹号表示参数错误。
};

/**
 * @brief 使用真实应用循环和离线 SDK 验证行情会话。
 *
 * @param argc 启动参数数量。
 * @param argv 启动参数。
 *
 * @return 通过返回零。
 */
int main(int argc, char* argv[])
{
    AsterApplication app(argc, argv);
    const AsterCtpAddress address("tcp://localhost:1234");
    TestMdApi& sdk = TestMdApi::instance();
    {
        AsterMdApi session;
        if (session.start(address))
        {
            return 7;
        }
        sdk.spi().OnFrontConnected();
        sdk.spi().OnHeartBeatWarning(1);
        if (session.state() != Aster::CtpState::Connecting || sdk.released())
        {
            return 8;
        }
    }
    if (!sdk.released())
    {
        return 9;
    }
    MdReceiver receiver;
    return receiver.run(address) ? 0 : 1;
}
