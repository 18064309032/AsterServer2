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
#include "astertick.h"

class AsterCtpAddress;
class AsterMdApi;

/**
 * @brief 在应用主线程管理市场快照、标准行情和各合约的多周期 K 线。
 *
 * 服务持有本引擎，须在应用销毁前停止并释放。所有操作和查询均在主线程执行。
 */
class AsterMarketEngine
{
public:
    /**
     * @brief 创建行情接口及空市场，等待基础资料事件。
     */
    AsterMarketEngine();

    /**
     * @brief 停止行情会话并取消事件与定时器。
     */
    ~AsterMarketEngine();

public:
    /**
     * @brief 启动行情前置连接，首次连接和重连后使用空凭据登录。
     *
     * @param address 行情前置地址。
     *
     * @return 同步启动结果，连接启动失败时撤销订阅及定时器，登录结果异步通知。
     */
    AsterError start(const AsterCtpAddress& address);

    /**
     * @brief 停止行情接口并清空会话订阅记录，保留市场及合成进度，可重复调用。
     */
    void stop();

    /**
     * @brief 查询行情引擎运行状态。
     *
     * @return 事件和定时器已启用时为真，与柜台登录状态无关。
     */
    bool isRunning() const noexcept;

    /**
     * @brief 借用行情接口，连接、登录和停止由引擎管理。
     *
     * @return 引擎持有的接口指针，调用方不得释放，随引擎销毁而失效。
     */
    AsterMdApi* api() noexcept;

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

private:
    /**
     * @brief 应用完整基础资料，保留仍匹配的行情缓存并核对订阅。
     *
     * @param market 已完成加载的市场快照，不能传入部分查询结果。
     */
    void onMarketLoaded(const AsterMarket& market);

    /**
     * @brief 前置连接或重连成功后提交登录，同步失败时发布登录结果。
     */
    void onMarketConnected();

    /**
     * @brief 行情断线后使旧连接的订阅记录失效。
     *
     * @param reason 柜台断线原因，由柜台引擎记录。
     */
    void onMarketDisconnected(int reason);

    /**
     * @brief 登录或登出成功后重置会话，登录成功后恢复订阅。
     *
     * @param error 行情登录或登出结果。
     */
    void onMarketSessionChanged(const AsterError& error);

    /**
     * @brief 按单条订阅结果更新实际订阅集合。
     *
     * @param code 原生合约编码。
     * @param error 柜台响应错误，失败时不改变集合。
     * @param isLast 是否为最后一条响应，不影响单条结果。
     */
    void onSubscribed(const std::string& code, const AsterError& error, bool isLast);

    /**
     * @brief 按单条退订结果更新实际订阅集合。
     *
     * @param code 原生合约编码。
     * @param error 柜台响应错误，失败时不改变集合。
     * @param isLast 是否为最后一条响应，不影响单条结果。
     */
    void onUnsubscribed(const std::string& code, const AsterError& error, bool isLast);

    /**
     * @brief 清洗原始行情，更新缓存并发布标准行情及各周期的 K 线变化。
     *
     * @param tick 由应用持有的柜台原始快照，仅在回调期间有效。
     */
    void onTickReceived(const AsterTick& tick);

    /**
     * @brief 完成已经到期的 K 线，不为无行情时段生成空线。
     */
    void onTimer();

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
    std::unique_ptr<AsterMdApi> m_api; ///< 引擎独占的行情接口。
    AsterMarket m_market; ///< 市场基础资料及行情缓存。


    std::vector<AsterInterval> m_intervals; ///< 启用的 K 线周期。
    std::unordered_map<std::string, AsterBarBuilderGroup> m_barBuilders; ///< 按标准合约编码管理的构建器组。

    std::unordered_set<std::string> m_subscribedCodes; ///< 当前会话已成功订阅的原生合约编码。

    bool m_subscribing; ///< 等待当前订阅批次结束。
    bool m_unsubscribing; ///< 等待当前退订批次结束。
    bool m_marketChanged; ///< 在途期间资料发生变化，完成后重新核对。
    std::uint64_t m_timerId; ///< 主循环到期检查定时器编号。
    bool m_running; ///< 行情引擎是否已启动。
};
