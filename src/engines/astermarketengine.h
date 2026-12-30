#pragma once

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
#include "astertick.h"
#include "astertime.h"

class AsterAccount;
class AsterEventEngine;
class AsterMdApi;

enum class AsterSubscriptionType
{
    MarketData,
    ForQuote
};

enum class AsterSubscriptionAction
{
    Subscribe,
    Unsubscribe
};

/**
 * @brief 持有行情接入实例。所有接收方法仅由行情 API 在主循环调用。
 */
class AsterMarketEngine
{
public:
    /**
     * @brief 创建行情接收端，构造时不连接前置。
     *
     * @param eventEngine 借用的事件引擎，须晚于行情引擎销毁。
     */
    explicit AsterMarketEngine(AsterEventEngine& eventEngine);

    /**
     * @brief 主循环结束后销毁，先释放 API 再销毁接收状态。
     */
    ~AsterMarketEngine();

    /**
     * @brief 准备账户流目录并启动行情接入。
     *
     * @param account 行情账户。
     *
     * @return 初始化提交结果。
     */
    AsterError initialize(const AsterAccount& account);

public:
    /**
     * @brief 开始新连接，旧连接的登录和实订状态不再有效。
     */
    void onConnected();

    /**
     * @brief 清理连接相关状态并记录断开原因。
     *
     * @param reason 柜台断开原因编号。
     */
    void onDisconnected(int reason);

    /**
     * @brief 记录心跳异常，不据此判断前置已断开。
     *
     * @param seconds 距上次通信的秒数。
     */
    void onHeartbeatWarning(int seconds) const;

    /**
     * @brief 保留成功的登录回报，失败时不建立登录状态。
     *
     * @param response 共享只读快照，无记录时为空。
     * @param error 柜台响应错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为本批最后响应。
     */
    void onLogin(std::shared_ptr<const AsterLoginResponse> response, const AsterError& error, int requestId, bool isLast);

    /**
     * @brief 核对响应身份，仅在成功结束时清除登录状态。
     *
     * @param brokerCode 回报中的经纪公司代码。
     * @param userId 登录账号。
     * @param hasRecord 是否存在身份记录。
     * @param error 柜台响应错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为本批最后响应。
     */
    void onLogout(const std::string& brokerCode, const std::string& userId, bool hasRecord, const AsterError& error, int requestId, bool isLast);

    /**
     * @brief 按主题及合约序号保存返回的映射，空末条不创建记录。
     *
     * @param record 组播资料，无记录时为空。
     * @param error 查询错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为本批最后响应。
     */
    void onMulticastInstrument(const std::shared_ptr<const AsterMulticastInstrument>& record, const AsterError& error, int requestId, bool isLast);

    /**
     * @brief 记录接入失败，不输出原始报文或凭据。
     *
     * @param error 接入错误。
     * @param requestId 原生请求编号，独立通知时为零。
     * @param isLast 是否为本批最后响应。
     */
    void onError(const AsterError& error, int requestId, bool isLast) const;

    /**
     * @brief 仅按成功的单条响应更新对应订阅集合。
     *
     * @param type 行情或询价。
     * @param action 订阅或退订。
     * @param nativeCode 原生合约代码。
     * @param hasRecord 是否有合约记录。
     * @param error 响应错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为本批最后响应。
     */
    void onSubscription(AsterSubscriptionType type, AsterSubscriptionAction action, const std::string& nativeCode, bool hasRecord,
                        const AsterError& error, int requestId, bool isLast);

    /**
     * @brief 保存待日历核验的最新行情，不发布为已校时行情。
     *
     * @param tick 接管包含柜台原生代码的行情。
     * @param updateTime 原始日内更新时间，包含毫秒。
     */
    void onTick(AsterTick tick, const AsterTime& updateTime);

    /**
     * @brief 按合约保留最近一次市场询价通知。
     *
     * @param notice 接管包含柜台原生代码的询价通知。
     */
    void onForQuote(AsterForQuote notice);

public:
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
     * @brief 清除登录、订阅和会话内的临时数据，保留合约资料。
     */
    void clearSession();


private:
    AsterMarketEngine(const AsterMarketEngine&) = delete;
    AsterMarketEngine& operator=(const AsterMarketEngine&) = delete;
    AsterMarketEngine(AsterMarketEngine&&) = delete;
    AsterMarketEngine& operator=(AsterMarketEngine&&) = delete;

private:
    using InstrumentKey = std::pair<std::string, std::string>;
    using InstrumentIndex = std::unordered_multimap<std::string, AsterInstrument>;

    using PendingTick = std::pair<AsterTick, AsterTime>; ///< 已映射的行情快照及待校验的柜台时刻。

    AsterEventEngine& m_events; ///< 提供接入配置及主循环。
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
