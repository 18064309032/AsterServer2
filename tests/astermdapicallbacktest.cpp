#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <string>
#include <thread>
#include <vector>

#include "astereventengine.h"
#include "astermdspi.h"
#include "astermdapi.h"
#include "astertick.h"
#include "testmdapi.h"

/**
 * @brief 从应用主线程处理事件并驱动下一阶段的离线 SDK 响应。
 */
class MdReceiver : public AsterMdSpi
{
public:
    /**
     * @brief 创建尚未连接的测试会话。
     *
     * @param loop 测试主循环。
     */
    explicit MdReceiver(AsterEventEngine& loop)
        : m_loop(loop)
        , m_thread(std::this_thread::get_id())
        , m_api(&loop, this)
        , m_trace()
    {
    }

    /**
     * @brief 停止 SDK，已入队的回调不随接口销毁而撤销。
     */
    ~MdReceiver()
    {
        m_api.release();
    }

public:
    /**
     * @brief 在主线程显式提交登录，首次登录模拟通用错误，重连后模拟登录响应失败。
     */
    void onConnected() override
    {
        if (std::this_thread::get_id() != m_thread || m_api.login())
        {
            m_loop.exit(2);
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
    void onDisconnected(int reason) override
    {
        m_trace += reason == 1 && m_api.isInitialized() ? 'D' : '!';
        TestMdApi::instance().spi().OnFrontConnected();
    }

    /**
     * @brief 首次失败后重试，登录成功后提交订阅，重连失败后结束。
     *
     * @param error 登录结果。
     */
    void onLogin(const AsterError& error) override
    {
        TestMdApi& sdk = TestMdApi::instance();
        if (error.hasError())
        {
            m_trace += error.code() == 7 ? 'F' : '!';
            m_api.release();
            m_api.release();
            m_loop.quit();
            return;
        }

        const std::vector<std::string> codes{"MA705", "rb2705"};
        if (m_api.tradingDate() != AsterDate(2027, 1, 5) ||
            m_api.subscribe(codes) || m_api.unsubscribe("MA705") || m_api.subscribeForQuote("MA705") ||
            m_api.unsubscribeForQuote("MA705").code() != -3 ||
            sdk.requests() != "SMA705rb2705TMA705QMA705UMA705")
        {
            m_loop.exit(5);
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
    void onHeartbeat(int seconds) override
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
    void onSubscribed(const std::string& code, const AsterError& error, bool isLast) override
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
    void onUnsubscribed(const std::string& code, const AsterError& error, bool isLast) override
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
    void onForQuoteSubscribed(const std::string& code, const AsterError& error, bool isLast) override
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
    void onForQuoteUnsubscribed(const std::string& code, const AsterError& error, bool isLast) override
    {
        m_trace += code.empty() && error.code() == -1 && isLast ? 'U' : '!';
    }

    /**
     * @brief 检查工作线程退出后快照仍然有效。
     *
     * @param tick 原始行情快照。
     */
    void onTick(const AsterTick& tick) override
    {
        const bool valid = std::this_thread::get_id() == m_thread &&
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
    void onQuote(const std::string& code) override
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
    void onError(const AsterError& error, int requestId, bool isLast) override
    {
        if (requestId == 1 && isLast && error.code() == 7)
        {
            m_trace += 'E';
            retryLogin();
            return;
        }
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
        if (m_api.init(address) || !m_api.init(address) || !m_api.isInitialized())
        {
            return false;
        }
        TestMdApi& sdk = TestMdApi::instance();
        sdk.spi().OnFrontConnected();
        if (!m_trace.empty() || !m_api.isInitialized())
        {
            return false;
        }

        const int status = m_loop.exec();
        if (status != 0 || !sdk.released() || m_api.isInitialized() ||
            m_trace != "CELSTQUHENKPNDKCF")
        {
            std::cerr << "行情通知顺序或状态错误 " << m_trace << '\n';
            return false;
        }
        return true;
    }

private:
    /**
     * @brief 验证同步拒绝和分段登录响应。
     */
    void retryLogin()
    {
        TestMdApi& sdk = TestMdApi::instance();
        if (m_api.login("", "reject", "").code() != -2 ||
            m_api.login("9999", "user", "test"))
        {
            m_loop.exit(3);
            return;
        }
        CThostFtdcRspUserLoginField login{};
        std::memcpy(login.TradingDay, "20270105", 9);
        sdk.spi().OnRspUserLogin(&login, nullptr, sdk.requestId(), false);
        if (m_trace != "CE")
        {
            m_loop.exit(4);
            return;
        }
        sdk.spi().OnRspUserLogin(&login, nullptr, sdk.requestId(), true);
    }

private:
    /**
     * @brief 从工作线程投递一批回报，按 SDK 顺序转发断线及其后的原始快照。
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
    AsterEventEngine& m_loop; ///< 测试主循环。
    std::thread::id m_thread; ///< 主线程标识。
    AsterMdApi m_api; ///< 测试会话。
    std::string m_trace; ///< 通知顺序，感叹号表示参数错误。
};

/**
 * @brief 记录临时接口销毁前已投递给该对象的通知。
 */
class PendingReceiver : public AsterMdSpi
{
public:
    void onConnected() override
    {
        ++connections;
    }

    void onHeartbeat(int seconds) override
    {
        heartbeat = seconds;
    }

    int connections = 0; ///< 收到的连接次数。
    int heartbeat = 0; ///< 心跳间隔。
};

/**
 * @brief 使用真实应用循环和离线 SDK 验证行情会话。
 *
 * @param argc 启动参数数量。
 * @param argv 主程序的启动参数。
 *
 * @return 通过返回零。
 */
int main(int argc, char* argv[])
{
    AsterEventEngine app(argc, argv);
    MdReceiver receiver(app);
    PendingReceiver pending;
    const AsterCtpAddress address("tcp://localhost:1234");
    TestMdApi& sdk = TestMdApi::instance();
    {
        AsterMdApi session(&app, &pending);
        if (session.init(address))
        {
            return 7;
        }
        sdk.spi().OnFrontConnected();
        sdk.spi().OnHeartBeatWarning(1);
        if (!session.isInitialized() || sdk.released())
        {
            return 8;
        }
    }
    if (!sdk.released())
    {
        return 9;
    }
    return receiver.run(address) && pending.connections == 1 && pending.heartbeat == 1 ? 0 : 1;
}
