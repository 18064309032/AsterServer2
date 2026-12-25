#include <cstring>
#include <string>
#include <vector>

#include "astereventengine.h"
#include "astermdspi.h"
#include "astermdapi.h"
#include "testmdapi.h"

/**
 * @brief 用离线 SDK 依次驱动同步拒绝、柜台拒绝、重连登录和行情订退。
 */
class MdApiProbe : public AsterMdSpi
{
public:
    /**
     * @brief 创建供离线测试使用的行情接口。
     *
     * @param loop 测试主循环。
     */
    explicit MdApiProbe(AsterEventEngine& loop)
        : m_loop(loop)
        , m_api(&loop, this)
        , m_loginResults(0)
    {
    }

public:
    /**
     * @brief 取得测试会话。
     *
     * @return 由测试接收方持有的接口。
     */
    AsterMdApi& api() { return m_api; }

    /**
     * @brief 模拟服务在首次连接和重连成功后主动提交登录。
     */
    void onConnected() override
    {
        if (!m_api.isInitialized())
        {
            m_loop.exit(18);
            return;
        }
        const AsterError error = m_api.login();
        if (error)
        {
            onLogin(error);
        }
    }

    /**
     * @brief 核对同步提交结果或异步登录响应，失败后模拟断线重连。
     *
     * @param error 登录提交或响应结果。
     */
    void onLogin(const AsterError& error) override
    {
        TestMdApi& sdk = TestMdApi::instance();
        ++m_loginResults;
        if (sdk.requestId() != m_loginResults + 4)
        {
            m_loop.exit(10);
            return;
        }
        if (m_loginResults <= 2)
        {
            if (error.code() != (m_loginResults == 1 ? -3 : 7))
            {
                m_loop.exit(11);
                return;
            }

            sdk.spi().OnFrontDisconnected(1);
            return;
        }

        if (m_loginResults != 3 || error || m_api.tradingDate() != AsterDate(2027, 1, 5))
        {
            m_loop.exit(13);
            return;
        }

        const std::vector<std::string> codes{"rb2705", "cu2705"};
        if (!m_api.subscribe(std::vector<std::string>()) || !m_api.unsubscribe("") ||
            m_api.subscribe("MA705") || m_api.subscribe(codes) ||
            m_api.unsubscribe("MA705") || m_api.unsubscribe(codes) ||
            sdk.requests() != "SMA705Srb2705cu2705TMA705Trb2705cu2705")
        {
            m_loop.exit(14);
            return;
        }

        CThostFtdcSpecificInstrumentField instrument{};
        std::memcpy(instrument.InstrumentID, "MA705", 6);
        CThostFtdcRspInfoField failure{};
        failure.ErrorID = 7;
        sdk.spi().OnRspSubMarketData(&instrument, &failure, 0, false);
        sdk.spi().OnRspSubMarketData(&instrument, nullptr, 0, true);
        sdk.spi().OnRspUnSubMarketData(&instrument, &failure, 0, true);
        sdk.spi().OnRspError(&failure, 88, true);
        sdk.spi().OnHeartBeatWarning(30);
    }

    /**
     * @brief 等待主循环确认断线后模拟重新连接。
     *
     * @param reason 模拟前置断线原因。
     */
    void onDisconnected(int reason) override
    {
        if (reason != 1 || !m_api.isInitialized())
        {
            m_loop.exit(12);
            return;
        }
        TestMdApi& sdk = TestMdApi::instance();
        sdk.setLoginStatus(0);
        sdk.spi().OnFrontConnected();
        sdk.spi().OnHeartBeatWarning(15);
    }

    /**
     * @brief 在已投递的连接或订退通知处理后驱动下一步。
     *
     * @param seconds 测试发出的心跳间隔。
     */
    void onHeartbeat(int seconds) override
    {
        if (seconds == 1 || seconds == 2)
        {
            m_pending = m_pending * 10 + seconds;
            return;
        }
        TestMdApi& sdk = TestMdApi::instance();
        if (seconds == 30)
        {
            if (!m_api.isInitialized() || m_loginResults != 3 || m_pending != 12)
            {
                m_loop.exit(15);
                return;
            }
            m_api.release();
            m_api.release();
            if (m_api.isInitialized() || !sdk.released() || m_loop.unsubscribe(&m_api) != 0)
            {
                m_loop.exit(16);
                return;
            }
            m_loop.quit();
            return;
        }

        if (sdk.requestId() != m_loginResults + 5)
        {
            m_loop.exit(17);
            return;
        }
        if (m_loginResults == 1)
        {
            CThostFtdcRspInfoField failure{};
            failure.ErrorID = 7;
            sdk.spi().OnRspUserLogin(nullptr, &failure, sdk.requestId(), true);
            return;
        }

        CThostFtdcRspUserLoginField login{};
        std::memcpy(login.TradingDay, "20270104", 9);
        sdk.spi().OnRspUserLogin(&login, nullptr, sdk.requestId(), true);
    }

private:
    AsterEventEngine& m_loop; ///< 测试主循环。
    AsterMdApi m_api; ///< 模拟会话。
    int m_pending = 0; ///< 析构和重启前已入队的心跳通知顺序。
    int m_loginResults; ///< 已收到的登录结果数量。
};

/**
 * @brief 检查启动回滚、停止后重启、析构释放及主循环中的行情会话。
 *
 * @param argc 启动参数数量。
 * @param argv 主程序的启动参数。
 *
 * @return 通过返回零，非零值标识失败阶段。
 */
int main(int argc, char* argv[])
{
    AsterEventEngine app(argc, argv);
    MdApiProbe probe(app);
    TestMdApi& sdk = TestMdApi::instance();
    const AsterCtpAddress address("tcp://localhost:1234");
    {
        AsterMdApi temporary(&app, &probe);
        if (temporary.init(address))
        {
            return 1;
        }
        sdk.spi().OnHeartBeatWarning(1);
    }
    if (!sdk.released())
    {
        return 2;
    }

    AsterMdApi& api = probe.api();
    if (api.isInitialized() || !api.init(AsterCtpAddress("invalid")) || api.isInitialized() ||
        app.unsubscribe(&api) != 0)
    {
        return 3;
    }
    AsterMdConfig config(address);
    config.addAddress(AsterCtpAddress("tcp://localhost:5678"));
    config.addAddress(address);
    config.setFlowPath("flow/md/");
    if (api.init(config))
    {
        return 7;
    }
    config.clear();
    if (api.queryMulticastInstruments(8, "MA705") || sdk.requestId() != 1 ||
        api.queryMulticastInstruments(8).code() != -3 || sdk.requestId() != 2 ||
        api.logout("9999", "user") || sdk.requestId() != 3 || api.logout().code() != -2 || sdk.requestId() != 4)
    {
        return 19;
    }
    if (sdk.startup() != "flow/md/|tcp|unicast|spi|front=tcp://localhost:1234|front=tcp://localhost:5678|init")
    {
        return 8;
    }
    api.release();

    config.addAddress(AsterCtpAddress("udp://localhost:9012"));
    config.addAddress(address);
    const std::string previous = sdk.startup();
    if (!api.init(config) || api.isInitialized() || sdk.startup() != previous)
    {
        return 9;
    }
    config.setAddresses(std::vector<AsterCtpAddress>{AsterCtpAddress("udp://localhost:9012")});
    config.setMulticast(true);
    config.setNameServer(address);
    config.setFensUserInfo(AsterFensUserInfo("9999", "user", AsterFensUserInfo::LoginMode::Transfer));
    if (api.init(config) || sdk.startup() != "|udp|multicast|spi|name=tcp://localhost:1234|fens=9999,user,1|init")
    {
        return 10;
    }
    api.release();
    config.clearFensUserInfo();
    if (api.init(config) || sdk.startup() != "|udp|multicast|spi|name=tcp://localhost:1234|init")
    {
        return 11;
    }
    api.release();

    if (api.init(address) || sdk.startup() != "|tcp|unicast|spi|front=tcp://localhost:1234|init" || !api.isInitialized() || !api.init(address))
    {
        return 4;
    }
    sdk.spi().OnHeartBeatWarning(2);
    api.release();
    if (!sdk.released() || api.init(address))
    {
        return 5;
    }

    sdk.setLoginStatus(-3);
    sdk.spi().OnFrontConnected();
    const int status = app.exec();
    api.release();
    return status;
}
