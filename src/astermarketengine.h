#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "asterbarbuildergroup.h"
#include "astererror.h"
#include "asterinterval.h"
#include "astermarket.h"
#include "astermdspi.h"
#include "astertick.h"

class AsterEventEngine;
class AsterMdApi;
class AsterMarketStateEvent;
class AsterStartEvent;
class AsterStopEvent;

/**
 * @brief 在应用主线程管理市场快照、标准行情和各合约的多周期 K 线。
 *
 * 主循环返回后、事件引擎销毁前释放本引擎。所有操作和查询均在主线程执行。
 */
class AsterMarketEngine : public AsterMdSpi
{
public:
    /**
     * @brief 创建行情接口，注册市场资料接收方并订阅系统启停事件。
     *
     * @param eventEngine 借用至本引擎销毁的事件引擎。
     */
    explicit AsterMarketEngine(AsterEventEngine* eventEngine);

    /**
     * @brief 主循环返回后退订事件并注销行情引擎。
     */
    ~AsterMarketEngine() override;

public:
    /**
     * @brief 获取只读市场。
     *
     * @return 引擎持有的市场引用，替换市场后须重新查询内部资料指针。
     */
    const AsterMarket& market() const noexcept;

    /**
     * @brief 更换启用周期，保留未移除周期的合成进度，空列表关闭 K 线合成。
     *
     * @param intervals 不含重复项的周期列表。
     *
     * @return 成功返回空错误，配置失败时保留原周期及合成进度。
     */
    AsterError setIntervals(const std::vector<AsterInterval>& intervals);

    /**
     * @brief 查询启用的 K 线周期。
     *
     * @return 引擎持有的周期列表，顺序与构建器组一致。
     */
    const std::vector<AsterInterval>& intervals() const noexcept;

public:
    /**
     * @brief 应用完整基础资料，保留仍匹配的行情缓存并核对订阅。
     *
     * @param market 已完成加载的市场快照，不能传入部分查询结果。
     */
    void onMarketLoaded(const AsterMarket& market);

private:
    /**
     * @brief 从 market 节点初始化行情接口，成功后启动 市场状态调度。
     *
     * @param event 主循环启动通知。
     */
    void onStart(const AsterStartEvent& event);

    /**
     * @brief 取消 市场状态调度，释放行情接口并清空会话订阅状态。
     *
     * @param event 主循环停止通知。
     */
    void onStop(const AsterStopEvent& event);

    /**
     * @brief 前置连接或重连成功后提交登录，同步失败时发布登录结果。
     */
    void onConnected() override;

    /**
     * @brief 行情断线后使旧连接的订阅记录失效。
     *
     * @param reason 柜台断线原因，由柜台返回。
     */
    void onDisconnected(int reason) override;

    /**
     * @brief 登录成功后恢复行情订阅。
     *
     * @param error 行情登录结果。
     */
    void onLogin(const AsterError& error) override;

    /**
     * @brief 登出成功后清除当前订阅记录。
     * @param error 行情登出结果。
     */
    void onLogout(const AsterError& error) override;

    /**
     * @brief 按单条订阅结果更新实际订阅集合。
     *
     * @param code 原生合约编码。
     * @param error 柜台响应错误，失败时不改变集合。
     * @param isLast 是否为最后一条响应，不影响单条结果。
     */
    void onSubscribed(const std::string& code, const AsterError& error, bool isLast) override;

    /**
     * @brief 按单条退订结果更新实际订阅集合。
     *
     * @param code 原生合约编码。
     * @param error 柜台响应错误，失败时不改变集合。
     * @param isLast 是否为最后一条响应，不影响单条结果。
     */
    void onUnsubscribed(const std::string& code, const AsterError& error, bool isLast) override;

    /**
     * @brief 清洗原始行情，更新缓存并发布标准行情及各周期的 K 线变化。
     *
     * @param tick 柜台原始快照，仅在回调期间有效。
     */
    void onTick(const AsterTick& tick) override;

    /**
     * @brief 将柜台通用错误转换为行情错误通知。
     *
     * @param error 柜台错误。
     * @param requestId 请求编号。
     * @param isLast 是否最后一条。
     */
    void onError(const AsterError& error, int requestId, bool isLast) override;

    /**
     * @brief 发布初始状态或资料更新造成的状态变化，重新安排调度。
     *
     * @param previous 更新前的市场资料，首次启动时为空。
     */
    void initMarketStates(const AsterMarket& previous);

    /**
     * @brief 为所有品种最近的一次状态变化设置单次定时器。
     *
     * @param dateTime 查找变化的起点，不包含该时刻。
     */
    void scheduleMarketState(const AsterDateTime& dateTime);

    /**
     * @brief 按原定生效时间发布状态变化并继续调度。
     *
     * @param effectiveTime 状态生效时间。
     * @param productCodes 同时发生变化的品种编码。
     */
    void onMarketStateTimer(const AsterDateTime& effectiveTime, const std::vector<std::string>& productCodes);

    /**
     * @brief 休市或闭市时结束该品种已到期的 K 线。
     *
     * @param event 市场状态通知。
     */
    void onMarketState(const AsterMarketStateEvent& event);

private:
    /**
     * @brief 清空当前会话的订退记录。
     */
    void resetSubscriptions();

    /**
     * @brief 按登录交易日核对挂牌合约，资料变更时仅提交差异。
     */
    void syncSubscriptions();

    /**
     * @brief 识别原生合约并根据交易所日历及品种时段校正日期。
     *
     * @param tick 本次处理独占的行情副本。
     *
     * @return 合约和日期归属可确定时为真，行情字段及时间顺序由市场写入时校验。
     */
    bool normalizeTick(AsterTick& tick) const;

private:
    AsterMarketEngine(const AsterMarketEngine&) = delete;
    AsterMarketEngine& operator=(const AsterMarketEngine&) = delete;
    AsterMarketEngine(AsterMarketEngine&&) = delete;
    AsterMarketEngine& operator=(AsterMarketEngine&&) = delete;

private:
    AsterEventEngine* m_eventEngine; ///< 借用主循环，负责定时器和事件投递。
    std::unique_ptr<AsterMdApi> m_api; ///< 引擎独占的行情接口。
    AsterMarket m_market; ///< 市场基础资料及行情缓存。

    std::vector<AsterInterval> m_intervals; ///< 启用的 K 线周期。
    std::unordered_map<std::string, AsterBarBuilderGroup> m_barBuilders; ///< 按标准合约编码管理的构建器组。

    std::unordered_set<std::string> m_subscribedCodes; ///< 当前会话已成功订阅的原生合约编码。

    bool m_subscribing; ///< 等待当前订阅批次结束。
    bool m_unsubscribing; ///< 等待当前退订批次结束。
    bool m_marketChanged; ///< 在途期间资料发生变化，完成后重新核对。
    std::uint64_t m_timerId; ///< 下一次市场状态变化的定时器编号。
    bool m_loggedIn; ///< 已收到登录成功通知，可以提交订阅。
};
