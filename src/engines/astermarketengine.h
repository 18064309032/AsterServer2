#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "astererror.h"
#include "asterforquote.h"
#include "asterinstrument.h"
#include "asterloginresponse.h"
#include "astermulticastinstrument.h"
#include "asterobject.h"
#include "asterserverconfig.h"
#include "astertick.h"
#include "astertime.h"
#include "astertypedef.h"

class AsterAccountChangedEvent;
class AsterAppStopEvent;
class AsterLoginRequest;
class AsterMdApi;
class AsterMdConnectionEvent;
class AsterMdHeartbeatEvent;
class AsterMdLoginEvent;
class AsterMdLogoutEvent;
class AsterMdMulticastEvent;
class AsterMdErrorEvent;
class AsterMdSubscriptionEvent;
class AsterMdTickEvent;
class AsterMdForQuoteEvent;

/**
 * @brief 持有行情接入实例，在主循环处理账户变化和行情 API 广播事件。
 */
class AsterMarketEngine : public AsterObject
{
public:
    /**
     * @brief 创建行情接收端，构造时不连接前置。
     *
     * @param parent 拥有行情引擎的父对象。
     */
    explicit AsterMarketEngine(AsterObject* parent = nullptr);

    /**
     * @brief 主循环结束后销毁，先释放 API 再销毁接收状态。
     */
    ~AsterMarketEngine() override;

private:
    /**
     * @brief 使用当前账户启动行情连接；已有实例时不重复创建，运行中不支持切换账户。
     *
     * @param event 当前选用账户变化通知，仅在本次调用期间借用。
     */
    void onAccountChanged(AsterAccountChangedEvent* event);

    /**
     * @brief 清理上一会话状态，连接成功后提交登录，断开时记录原因。
     *
     * @param event 本次分发期间借用的行情事件。
     */
    void onConnectionChanged(AsterMdConnectionEvent* event);

    /**
     * @brief 记录心跳告警，不据此认定连接已经断开。
     *
     * @param event 本次分发期间借用的行情事件。
     */
    void onHeartbeatWarning(AsterMdHeartbeatEvent* event) const;

    /**
     * @brief 按当前请求编号处理登录回报，失败、断开或过期回报不建立登录状态。
     *
     * @param event 本次分发期间借用的行情事件。
     */
    void onLogin(AsterMdLoginEvent* event);

    /**
     * @brief 核对登出身份，仅在成功末条时清理会话。
     *
     * @param event 本次分发期间借用的行情事件。
     */
    void onLogout(AsterMdLogoutEvent* event);

    /**
     * @brief 保存成功的组播查询记录，空末条不创建记录。
     *
     * @param event 本次分发期间借用的行情事件。
     */
    void onMulticastInstrument(AsterMdMulticastEvent* event);

    /**
     * @brief 记录接入错误，不输出原始报文或凭据。
     *
     * @param event 本次分发期间借用的行情事件。
     */
    void onError(AsterMdErrorEvent* event) const;

    /**
     * @brief 根据成功回报维护行情或询价订阅集合。
     *
     * @param event 本次分发期间借用的行情事件。
     */
    void onSubscription(AsterMdSubscriptionEvent* event);

    /**
     * @brief 复制行情并完成合约映射，保留原始时刻等待日历核验。
     *
     * @param event 本次分发期间借用的行情事件。
     */
    void onTick(AsterMdTickEvent* event);

    /**
     * @brief 复制询价通知并完成合约映射，保存最近通知。
     *
     * @param event 本次分发期间借用的行情事件。
     */
    void onForQuote(AsterMdForQuoteEvent* event);

    /**
     * @brief 释放行情接口、清理会话并报告停止完成。
     *
     * @param event 本次应用停止通知。
     */
    void appStopEvent(AsterAppStopEvent* event);

public:
    /**
     * @brief 读取当前生命周期状态。
     *
     * @return 所属线程维护的引擎状态。
     */
    Aster::EngineState state() const noexcept;

    /**
     * @brief 查询引擎是否可接受业务操作。
     *
     * @return 状态为 Available 时返回真。
     */
    bool isAvailable() const noexcept;

    /**
     * @brief 查询引擎是否已经启动且尚未停止。
     *
     * @return 状态既非 Created 也非 Stopped 时返回真。
     */
    bool isRunning() const noexcept;

    /**
     * @brief 查询引擎是否完成停止。
     *
     * @return 状态为 Stopped 时返回真。
     */
    bool isStopped() const noexcept;

    /**
     * @brief 整批替换合约映射，标识缺失或同一交易所存在重复原生编码时抛出异常，原映射不变。
     *
     * @param instruments 已加载的合约资料，按值复制保存。
     */
    void setInstruments(const std::vector<AsterInstrument>& instruments);

    /**
     * @brief 按原生代码查找合约。未提供交易所时只接受唯一匹配。
     *
     * @param exchangeCode 柜台交易所代码，可为空。
     * @param nativeCode 柜台原生合约代码。
     *
     * @return 借用指针，资料替换或引擎销毁后失效。缺失或歧义时返回空指针。
     */
    const AsterInstrument* resolveInstrument(const std::string& exchangeCode, const std::string& nativeCode) const;

private:
    /**
     * @brief 在所属线程更新状态，仅在状态变化时同步广播；停止后忽略迟到的可用性更新。
     *
     * @param state 新的引擎状态。
     * @param error 状态变化附带的错误，省略时表示没有错误。
     *
     * @throws std::logic_error 调用线程不符或状态转换非法。
     */
    void setState(Aster::EngineState state, const AsterError& error = AsterError());

    /**
     * @brief 通过现有系统消息事件广播操作错误。
     *
     * @param message 不含敏感信息的错误说明。
     */
    void error(const std::string& message) const;

    /**
     * @brief 清除登录、订阅和会话内的临时数据，保留合约资料。
     */
    void clearSession();

public:
    /**
     * @brief 处理应用启停、账户变化和行情 API 广播通知，其他事件交给对象基类。
     *
     * @param event 本次分发期间借用的事件。
     *
     * @return 已识别输入返回真，其他事件返回基类处理结果。
     */
    bool event(AsterEvent* event) override;

private:
    AsterMarketEngine(const AsterMarketEngine&) = delete;
    AsterMarketEngine& operator=(const AsterMarketEngine&) = delete;
    AsterMarketEngine(AsterMarketEngine&&) = delete;
    AsterMarketEngine& operator=(AsterMarketEngine&&) = delete;

private:
    using InstrumentKey = std::pair<std::string, std::string>;
    using InstrumentIndex = std::unordered_multimap<std::string, AsterInstrument>;

    using PendingTick = std::pair<AsterTick, AsterTime>; ///< 已映射的行情快照及待校验的柜台时刻。

    Aster::EngineState m_state; ///< 所属线程维护的生命周期状态。

    AsterServerConfig m_config; ///< 本次启动的接入及登录配置。
    std::int64_t m_accountId; ///< 已创建行情接口的账户编号，0 表示尚未创建。
    std::unique_ptr<AsterLoginRequest> m_loginRequest; ///< 当前账户的登录参数，重连时复用，停止时清理。
    int m_loginRequestId; ///< 最近一次自动登录请求编号，每次连接成功后递增。
    bool m_connected; ///< 当前前置是否已连接。
    std::shared_ptr<const AsterLoginResponse> m_login; ///< 当前会话的成功登录回报。
    std::unordered_set<std::string> m_marketSubscriptions; ///< 柜台确认的行情订阅。
    std::unordered_set<std::string> m_quoteSubscriptions; ///< 柜台确认的询价订阅。

    InstrumentIndex m_instruments; ///< 按原生合约代码查找，允许跨交易所重名。
    std::map<std::pair<int, int>, AsterMulticastInstrument> m_multicast; ///< 主题号及合约序号对应的组播资料。
    std::map<InstrumentKey, PendingTick> m_pendingTicks; ///< 按交易所和合约暂存未校时快照。
    std::map<InstrumentKey, AsterForQuote> m_quotes; ///< 各合约最近一次询价通知。

    std::unique_ptr<AsterMdApi> m_api; ///< 行情引擎独占的行情接口。
};
