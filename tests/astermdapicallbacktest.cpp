#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <string>
#include <thread>
#include <vector>

#include "asterapplication.h"
#include "astermdapi.h"
#include "astermdconnectedevent.h"
#include "astermddisconnectedevent.h"
#include "astermderrorevent.h"
#include "astermdheartbeatevent.h"
#include "astermdloginevent.h"
#include "astermdquoteevent.h"
#include "astermdsubscribeevent.h"
#include "astertickevent.h"

/**
 * @brief 离线替代 SDK，记录请求并由测试显式驱动回报。
 */
class TestMdApi final : public CThostFtdcMdApi
{
public:
    /**
     * @brief 初始化空会话。
     */
    TestMdApi()
        : m_spi(nullptr)
        , m_requestId(0)
        , m_released(false)
        , m_requests()
    {
    }

public:
    /**
     * @brief 获取 SDK 回调入口。
     *
     * @return 仅在注册后有效。
     */
    CThostFtdcMdSpi& spi() const
    {
        return *m_spi;
    }

    /**
     * @brief 获取最近的请求编号。
     *
     * @return 未登录时为零。
     */
    int requestId() const
    {
        return m_requestId;
    }

    /**
     * @brief 检查释放顺序。
     *
     * @return 先注销再释放时为真。
     */
    bool released() const
    {
        return m_released;
    }

    /**
     * @brief 检查提交的操作及合约。
     *
     * @return 本次测试的请求记录。
     */
    const std::string& requests() const
    {
        return m_requests;
    }

private:
    /**
     * @brief 记录提交的原生编码。
     *
     * @param operation 操作标识。
     * @param codes 原生编码数组。
     * @param count 数组大小。
     *
     * @return 退订询价时模拟同步失败。
     */
    int record(char operation, char** codes, int count)
    {
        m_requests += operation;
        for (int index = 0; index < count; ++index)
        {
            m_requests += codes[index];
        }
        return operation == 'U' ? -3 : 0;
    }

public:
    /**
     * @brief 获取测试工厂使用的实例。
     *
     * @return 进程内的测试会话。
     */
    static TestMdApi& instance()
    {
        static TestMdApi session;
        return session;
    }

public:
    /**
     * @brief 验证释放前已解除注册。
     */
    void Release() override
    {
        m_released = m_spi == nullptr;
    }

    /**
     * @brief 保留异步连接阶段，等待测试驱动。
     */
    void Init() override
    {
        m_released = false;
    }

    /**
     * @brief 无需等待网络线程。
     *
     * @return 固定成功。
     */
    int Join() override
    {
        return 0;
    }

    /**
     * @brief 禁用同步交易日查询。
     *
     * @return 空字符串。
     */
    const char* GetTradingDay() override
    {
        return "";
    }

    /**
     * @brief 前置地址不用于网络连接。
     */
    void RegisterFront(char*) override
    {
    }

    /**
     * @brief 不使用名字服务。
     */
    void RegisterNameServer(char*) override
    {
    }

    /**
     * @brief 不使用 FENS。
     */
    void RegisterFensUserInfo(CThostFtdcFensUserInfoField*) override
    {
    }

    /**
     * @brief 记录回调对象。
     *
     * @param spi 注销时为空。
     */
    void RegisterSpi(CThostFtdcMdSpi* spi) override
    {
        m_spi = spi;
    }

    /**
     * @brief 记录行情订阅。
     *
     * @param codes 原生合约编码。
     * @param count 数量。
     *
     * @return 提交状态。
     */
    int SubscribeMarketData(char** codes, int count) override
    {
        return record('S', codes, count);
    }

    /**
     * @brief 记录行情退订。
     *
     * @param codes 原生合约编码。
     * @param count 数量。
     *
     * @return 提交状态。
     */
    int UnSubscribeMarketData(char** codes, int count) override
    {
        return record('T', codes, count);
    }

    /**
     * @brief 记录询价订阅。
     *
     * @param codes 原生合约编码。
     * @param count 数量。
     *
     * @return 提交状态。
     */
    int SubscribeForQuoteRsp(char** codes, int count) override
    {
        return record('Q', codes, count);
    }

    /**
     * @brief 记录询价退订。
     *
     * @param codes 原生合约编码。
     * @param count 数量。
     *
     * @return 提交状态。
     */
    int UnSubscribeForQuoteRsp(char** codes, int count) override
    {
        return record('U', codes, count);
    }

    /**
     * @brief 分别检查空凭据和显式凭据。
     *
     * @param request 本次请求。
     * @param requestId 请求序号。
     *
     * @return 拒绝指定的测试用户。
     */
    int ReqUserLogin(CThostFtdcReqUserLoginField* request, int requestId) override
    {
        m_requestId = requestId;
        if (request->UserID[0] == '\0')
        {
            return !request->BrokerID[0] && !request->Password[0] ? 0 : -1;
        }
        return std::string(request->BrokerID) == "9999" && std::string(request->UserID) == "user" &&
            std::string(request->Password) == "test" ? 0 : -2;
    }

    /**
     * @brief 不使用登出。
     *
     * @return 拒绝未预期的请求。
     */
    int ReqUserLogout(CThostFtdcUserLogoutField*, int) override
    {
        return -1;
    }

    /**
     * @brief 不使用组播。
     *
     * @return 拒绝未预期的请求。
     */
    int ReqQryMulticastInstrument(CThostFtdcQryMulticastInstrumentField*, int) override
    {
        return -1;
    }

private:
    CThostFtdcMdSpi* m_spi; ///< 当前注册的生产代码回调对象。
    int m_requestId; ///< 原始请求编号。
    bool m_released; ///< 注销及释放顺序是否正确。
    std::string m_requests; ///< 按提交顺序记录的合约。
};

/**
 * @brief 仅测试目标提供 SDK 工厂实现。
 *
 * @return 离线会话。
 */
CThostFtdcMdApi* CThostFtdcMdApi::CreateFtdcMdApi(const char*, bool, bool)
{
    return &TestMdApi::instance();
}

/**
 * @brief 提供离线版本标识。
 *
 * @return 测试版本。
 */
const char* CThostFtdcMdApi::GetApiVersion()
{
    return "offline";
}

/**
 * @brief 从应用主线程处理事件并驱动下一阶段的离线 SDK 响应。
 */
class MdReceiver final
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
        m_api.disconnect();
        asterApp.unsubscribe(this);
    }

public:
    /**
     * @brief 在主线程提交登录，首次登录模拟通用错误，重连后模拟登录响应失败。
     *
     * @param event 前置连接成功通知。
     */
    void onConnected(const AsterMdConnectedEvent& event)
    {
        if (!asterApp.isCurrentThread() || event.type() != Aster::EventType::MdConnected ||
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
     * @param event 前置断开通知。
     */
    void onDisconnected(const AsterMdDisconnectedEvent& event)
    {
        m_trace += event.reason() == 1 && !m_api.tradingDate().isValid() && !m_api.isConnected() ? 'D' : '!';
        TestMdApi::instance().spi().OnFrontConnected();
    }

    /**
     * @brief 首次失败后重试，登录成功后提交订阅，重连失败后结束。
     *
     * @param event 登录响应。
     */
    void onLogin(const AsterMdLoginEvent& event)
    {
        TestMdApi& sdk = TestMdApi::instance();
        if (event.hasError())
        {
            m_trace += event.error().code() == 7 && m_api.state() == Aster::CtpState::Connected ? 'F' : '!';
            if (sdk.requests().empty())
            {
                retryLogin();
            }
            else
            {
                m_api.disconnect();
                m_api.disconnect();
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
     * @param event 心跳警告。
     */
    void onHeartbeat(const AsterMdHeartbeatEvent& event)
    {
        m_trace += event.seconds() == 15 ? 'H' : '!';
    }

    /**
     * @brief 验证四种订退响应共用一个订阅且保留操作类型。
     *
     * @param event 订退响应。
     */
    void onSubscribe(const AsterMdSubscribeEvent& event)
    {
        const std::string& code = event.nativeInstrumentCode();
        switch (event.type())
        {
        case Aster::EventType::MdSubscribed:
            m_trace += code == "MA705" && event.isSuccessful() && !event.isLast() ? 'S' : '!';
            break;
        case Aster::EventType::MdUnsubscribed:
            m_trace += code == "MA705" && event.isSuccessful() && event.isLast() ? 'T' : '!';
            break;
        case Aster::EventType::MdForQuoteSubscribed:
            m_trace += code.empty() && event.error().code() == 7 && event.isLast() ? 'Q' : '!';
            break;
        case Aster::EventType::MdForQuoteUnsubscribed:
            m_trace += code.empty() && event.error().code() == -1 && event.isLast() ? 'U' : '!';
            break;
        default:
            m_trace += '!';
            break;
        }
    }

    /**
     * @brief 检查工作线程退出后快照仍然有效。
     *
     * @param event 行情快照通知。
     */
    void onTick(const AsterTickEvent& event)
    {
        const AsterTick& tick = event.tick();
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
     * @param event 询价通知。
     */
    void onQuote(const AsterMdQuoteEvent& event)
    {
        m_trace += event.nativeInstrumentCode() == "MA705" ? 'P' : '!';
    }

    /**
     * @brief 检查通用错误保留请求上下文，缺失行情和询价数据使用本地错误。
     *
     * @param event 异步错误。
     */
    void onError(const AsterMdErrorEvent& event)
    {
        if (event.requestId() == 0)
        {
            m_trace += event.isLast() && event.error().code() == -1 ? 'N' : '!';
            return;
        }
        m_trace += event.requestId() == 88 && !event.isLast() && event.error().code() == 7 ? 'E' : '!';
    }

public:
    /**
     * @brief 订阅后通过 SDK 入口触发首次连接。
     *
     * @param address 离线前置地址。
     *
     * @return 通知顺序和释放状态均正确返回 true。
     */
    bool run(const std::string& address)
    {
        if (!asterApp.subscribe(this, &MdReceiver::onConnected) ||
            !asterApp.subscribe(this, &MdReceiver::onDisconnected) ||
            !asterApp.subscribe(this, &MdReceiver::onLogin) ||
            !asterApp.subscribe(this, &MdReceiver::onHeartbeat) ||
            !asterApp.subscribe(this, &MdReceiver::onSubscribe) ||
            !asterApp.subscribe(this, &MdReceiver::onTick) ||
            !asterApp.subscribe(this, &MdReceiver::onQuote) ||
            !asterApp.subscribe(this, &MdReceiver::onError))
        {
            return false;
        }

        if (m_api.connect(address) || !m_api.connect(address) || m_api.state() != Aster::CtpState::Connecting)
        {
            return false;
        }
        TestMdApi& sdk = TestMdApi::instance();
        sdk.spi().OnFrontConnected();
        if (!m_trace.empty() || m_api.state() != Aster::CtpState::Connected)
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
    const std::string address("tcp://localhost:1234");
    TestMdApi& sdk = TestMdApi::instance();
    {
        AsterMdApi session;
        if (session.connect(address))
        {
            return 7;
        }
        sdk.spi().OnFrontConnected();
        sdk.spi().OnHeartBeatWarning(1);
        if (session.state() != Aster::CtpState::Connected || sdk.released())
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
