#include <cstring>
#include <string>
#include <vector>

#include "asterapplication.h"
#include "astermdapi.h"
#include "asterevent.h"
#include "testmdapi.h"

/**
 * @brief 用离线 SDK 依次驱动同步拒绝、柜台拒绝、重连登录和行情订退。
 */
class MdApiProbe
{
public:
    /**
     * @brief 绑定在整个主循环期间有效的行情接口。
     *
     * @param api 测试持有的接口实例。
     */
    explicit MdApiProbe(AsterMdApi& api)
        : m_api(api)
        , m_loginResults(0)
    {
    }

public:
    /**
     * @brief 模拟服务在首次连接和重连成功后主动提交登录。
     */
    void onConnected()
    {
        if (m_api.state() != Aster::CtpState::Connected)
        {
            asterApp.exit(18);
            return;
        }
        const AsterError error = m_api.login();
        if (error)
        {
            onLoginFinished(error);
        }
    }

    /**
     * @brief 核对同步提交结果或异步登录响应，失败后模拟断线重连。
     *
     * @param error 登录提交或响应结果。
     */
    void onLoginFinished(const AsterError& error)
    {
        TestMdApi& sdk = TestMdApi::instance();
        ++m_loginResults;
        if (sdk.requestId() != m_loginResults)
        {
            asterApp.exit(10);
            return;
        }
        if (m_loginResults <= 2)
        {
            if (error.code() != (m_loginResults == 1 ? -3 : 7) ||
                m_api.state() != Aster::CtpState::Connected || m_api.tradingDate().isValid())
            {
                asterApp.exit(11);
                return;
            }

            sdk.spi().OnFrontDisconnected(1);
            return;
        }

        if (m_loginResults != 3 || error || !m_api.isLoggedIn() ||
            !m_api.isConnected() || m_api.tradingDate() != AsterDate(2027, 1, 5))
        {
            asterApp.exit(13);
            return;
        }

        const std::vector<std::string> codes{"rb2705", "cu2705"};
        if (!m_api.subscribe(std::vector<std::string>()) || !m_api.unsubscribe("") ||
            m_api.subscribe("MA705") || m_api.subscribe(codes) ||
            m_api.unsubscribe("MA705") || m_api.unsubscribe(codes) ||
            sdk.requests() != "SMA705Srb2705cu2705TMA705Trb2705cu2705")
        {
            asterApp.exit(14);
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
    void onDisconnected(int reason)
    {
        if (reason != 1 || !m_api.isRunning() || m_api.isConnected() ||
            m_api.state() != Aster::CtpState::Connecting || !m_api.subscribe("MA705"))
        {
            asterApp.exit(12);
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
    void onHeartbeat(int seconds)
    {
        TestMdApi& sdk = TestMdApi::instance();
        if (seconds == 30)
        {
            if (!m_api.isLoggedIn() || m_loginResults != 3)
            {
                asterApp.exit(15);
                return;
            }
            m_api.stop();
            m_api.stop();
            if (m_api.isRunning() || m_api.isConnected() || m_api.isLoggedIn() ||
                m_api.tradingDate().isValid() || !sdk.released() ||
                !m_api.unsubscribe("MA705") || asterApp.unsubscribe(&m_api) != 0)
            {
                asterApp.exit(16);
                return;
            }
            asterApp.quit();
            return;
        }

        if (m_api.state() != Aster::CtpState::LoggingIn || sdk.requestId() != m_loginResults + 1)
        {
            asterApp.exit(17);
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
        std::memcpy(login.TradingDay, "20270105", 9);
        sdk.spi().OnRspUserLogin(&login, nullptr, sdk.requestId(), true);
    }

private:
    AsterMdApi& m_api; ///< 借用主线程持有的接口实例。
    int m_loginResults; ///< 已收到的登录结果数量。
};

/**
 * @brief 检查启动回滚、停止后重启、析构释放及主循环中的行情会话。
 *
 * @param argc 启动参数数量。
 * @param argv 启动参数。
 *
 * @return 通过返回零，非零值标识失败阶段。
 */
int main(int argc, char* argv[])
{
    AsterApplication app(argc, argv);
    app.setThreadCount(1);
    TestMdApi& sdk = TestMdApi::instance();
    const AsterCtpAddress address("tcp://localhost:1234");
    {
        AsterMdApi temporary;
        if (temporary.start(address))
        {
            return 1;
        }
        sdk.spi().OnFrontConnected();
    }
    if (!sdk.released())
    {
        return 2;
    }

    AsterMdApi api;
    if (api.isRunning() || !api.start(AsterCtpAddress("invalid")) || api.isRunning() ||
        app.unsubscribe(&api) != 0 || !api.subscribe("MA705"))
    {
        return 3;
    }
    if (api.start(address) || !api.isRunning() || !api.start(address) ||
        api.state() != Aster::CtpState::Connecting)
    {
        return 4;
    }
    sdk.spi().OnFrontConnected();
    api.stop();
    if (!sdk.released() || api.start(address))
    {
        return 5;
    }

    MdApiProbe probe(api);
    if (!app.subscribe(AsterEvent::MdConnected, &probe, &MdApiProbe::onConnected) ||
        !app.subscribe(AsterEvent::MdDisconnected, &probe, &MdApiProbe::onDisconnected) ||
        !app.subscribe(AsterEvent::MdLoginFinished, &probe, &MdApiProbe::onLoginFinished) ||
        !app.subscribe(AsterEvent::MdHeartbeatWarning, &probe, &MdApiProbe::onHeartbeat))
    {
        app.unsubscribe(&probe);
        return 6;
    }

    sdk.setLoginStatus(-3);
    sdk.spi().OnFrontConnected();
    const int status = app.exec();
    app.unsubscribe(&probe);
    api.stop();
    return status;
}
