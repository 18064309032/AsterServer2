#pragma once

#include <cstddef>
#include <cstring>
#include <memory>
#include <optional>
#include <unordered_map>
#include <thread>
#include <string>
#include <utility>
#include <vector>

#include <ThostFtdcTraderApi.h>

#include "asterctpaddress.h"
#include "asterdate.h"
#include "astererror.h"
#include "asterinstrument.h"
#include "astertypedef.h"

class AsterAccount;
class AsterCommissionRate;
class AsterExchange;
class AsterInvestor;
class AsterMarginRate;
class AsterMarket;
class AsterOrder;
class AsterOrderAction;
class AsterOrderRequest;
class AsterPosition;
class AsterPositionDetail;
class AsterProduct;
class AsterTrade;

/**
 * @brief 由服务独占的 CTP 交易接口。应用先创建后销毁，所有实例接口限构造它的应用主线程使用。
 * SDK 回调只投递自有快照。跨线程访问会话时抛出逻辑错误。
 */
class AsterTdApi : private CThostFtdcTraderSpi
{
public:
    /**
     * @brief 创建未启动的交易接口。
     */
    AsterTdApi();

    /**
     * @brief 在应用主线程停止会话并释放 SDK 实例。
     */
    ~AsterTdApi();

public:
    /**
     * @brief 使用默认流文件目录启动交易前置连接。
     *
     * @param address 前置地址，配置名字服务器时优先使用名字服务器。
     *
     * @return 成功表示连接已启动，连接成功后投递 TdConnected。
     */
    AsterError start(const AsterCtpAddress& address);

    /**
     * @brief 在应用主线程启动交易，首次连接及重连成功后均由调用方显式登录。
     *
     * @param address 前置地址，仅支持 TCP。
     * @param flowPath SDK 流文件目录，空字符串表示默认目录。
     *
     * @return 重复启动、配置无效或创建失败时返回错误。
     */
    AsterError start(const AsterCtpAddress& address, const std::string& flowPath);

    /**
     * @brief 在主线程注销回调并释放交易会话，可重复调用。
     */
    void stop();

    /**
     * @brief 检查交易接口是否已启动。
     *
     * @return 等待连接、登录及重连期间均为真。
     */
    bool isRunning() const;

    /**
     * @brief 启动前配置名字服务器。
     *
     * @param address 有效的名字服务器地址，空地址取消配置。
     *
     * @return 已启动或地址无效时返回错误。
     */
    AsterError setNameServer(const AsterCtpAddress& address);

    /**
     * @brief 启动前配置名字服务器的 FENS 用户信息。
     *
     * @param brokerId 经纪公司编码。
     * @param userId 用户编码。
     * @param loginMode 交易或转账登录模式。
     *
     * @return 已启动、编码无效或登录模式未知时返回错误。
     */
    AsterError setFensUserInfo(const std::string& brokerId, const std::string& userId, Aster::LoginMode loginMode);

    /**
     * @brief 客户端认证。
     *
     * @param brokerId 经纪公司编码。
     * @param userId 交易用户编码。
     * @param appId 客户端应用标识。
     * @param authCode 本次认证码，不保存。
     * @param userProductInfo 可选的用户端产品信息。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdAuthenticationFinished 通知。
     */
    AsterError authenticate(const std::string& brokerId,
                            const std::string& userId,
                            const std::string& appId,
                            const std::string& authCode,
                            const std::string& userProductInfo = std::string());

    /**
     * @brief 交易登录。
     *
     * @param brokerId 经纪公司编码。
     * @param userId 交易用户编码。
     * @param password 本次登录密码，不保存。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdLoginFinished 通知。
     */
    AsterError login(const std::string& brokerId, const std::string& userId, const std::string& password);

    /**
     * @brief 交易登出。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdLogoutFinished 通知。
     */
    AsterError logout();

    /**
     * @brief 修改交易密码。
     *
     * @param oldPassword 当前交易密码。
     * @param newPassword 新交易密码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdPasswordUpdated 通知。
     */
    AsterError updatePassword(const std::string& oldPassword, const std::string& newPassword);

    /**
     * @brief 读取交易会话信息。
     *
     * @return 连接状态。
     */
    Aster::CtpState state() const;

    /**
     * @brief 读取交易会话信息。
     *
     * @return 网络连接是否有效。
     */
    bool isConnected() const;

    /**
     * @brief 读取交易会话信息。
     *
     * @return 客户端是否已认证。
     */
    bool isAuthenticated() const;

    /**
     * @brief 读取交易会话信息。
     *
     * @return 交易会话是否已登录，不代表获得交易授权。
     */
    bool isLoggedIn() const;

    /**
     * @brief 读取交易会话信息。
     *
     * @return 交易日，未登录时无效。
     */
    AsterDate tradingDate() const;

    /**
     * @brief 读取交易会话信息。
     *
     * @return 经纪公司编码，只读引用由接口持有。
     */
    const std::string& brokerId() const;

    /**
     * @brief 读取交易会话信息。
     *
     * @return 登录用户编码，只读引用由接口持有。
     */
    const std::string& userId() const;

    /**
     * @brief 读取交易会话信息。
     *
     * @return 前置编号。
     */
    int frontId() const;

    /**
     * @brief 读取交易会话信息。
     *
     * @return 会话编号。
     */
    int sessionId() const;

    /**
     * @brief 读取交易会话信息。
     *
     * @return 登录时的最大报单引用，只读引用由接口持有。
     */
    const std::string& maxOrderRef() const;

    /**
     * @brief 查询交易所。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdExchangeQueried 通知。
     */
    AsterError queryExchanges();

    /**
     * @brief 查询交易所。
     *
     * @param exchangeCode 交易所编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdExchangeQueried 通知。
     */
    AsterError queryExchange(const std::string& exchangeCode);

    /**
     * @brief 查询品种。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdProductQueried 通知。
     */
    AsterError queryProducts();

    /**
     * @brief 查询品种。
     *
     * @param exchangeCode 交易所编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdProductQueried 通知。
     */
    AsterError queryProducts(const std::string& exchangeCode);

    /**
     * @brief 查询品种。
     *
     * @param productCode 品种编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdProductQueried 通知。
     */
    AsterError queryProduct(const std::string& productCode);

    /**
     * @brief 查询合约。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdInstrumentQueried 通知。
     */
    AsterError queryInstruments();

    /**
     * @brief 查询合约。
     *
     * @param productCode 品种编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdInstrumentQueried 通知。
     */
    AsterError queryInstruments(const std::string& productCode);

    /**
     * @brief 查询合约。
     *
     * @param nativeInstrumentCode 柜台原生合约编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdInstrumentQueried 通知。
     */
    AsterError queryInstrument(const std::string& nativeInstrumentCode);

    /**
     * @brief 查询投资者。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdInvestorQueried 通知。
     */
    AsterError queryInvestor();

    /**
     * @brief 查询资金账户。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdAccountQueried 通知。
     */
    AsterError queryAccounts();

    /**
     * @brief 查询资金账户。
     *
     * @param currency 币种编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdAccountQueried 通知。
     */
    AsterError queryAccount(const std::string& currency);

    /**
     * @brief 查询持仓。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdPositionQueried 通知。
     */
    AsterError queryPositions();

    /**
     * @brief 查询持仓。
     *
     * @param nativeInstrumentCode 柜台原生合约编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdPositionQueried 通知。
     */
    AsterError queryPositions(const std::string& nativeInstrumentCode);

    /**
     * @brief 查询持仓明细。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdPositionDetailQueried 通知。
     */
    AsterError queryPositionDetails();

    /**
     * @brief 查询持仓明细。
     *
     * @param nativeInstrumentCode 柜台原生合约编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdPositionDetailQueried 通知。
     */
    AsterError queryPositionDetails(const std::string& nativeInstrumentCode);

    /**
     * @brief 查询委托。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdOrderQueried 通知。
     */
    AsterError queryOrders();

    /**
     * @brief 查询委托。
     *
     * @param nativeInstrumentCode 柜台原生合约编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdOrderQueried 通知。
     */
    AsterError queryOrders(const std::string& nativeInstrumentCode);

    /**
     * @brief 查询委托。
     *
     * @param exchangeCode 交易所编码。
     * @param orderSysId 交易所报单编号。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdOrderQueried 通知。
     */
    AsterError queryOrder(const std::string& exchangeCode, const std::string& orderSysId);

    /**
     * @brief 查询成交。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdTradeQueried 通知。
     */
    AsterError queryTrades();

    /**
     * @brief 查询成交。
     *
     * @param nativeInstrumentCode 柜台原生合约编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdTradeQueried 通知。
     */
    AsterError queryTrades(const std::string& nativeInstrumentCode);

    /**
     * @brief 查询成交。
     *
     * @param exchangeCode 交易所编码。
     * @param tradeId 成交编号。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdTradeQueried 通知。
     */
    AsterError queryTrade(const std::string& exchangeCode, const std::string& tradeId);

    /**
     * @brief 查询保证金率。
     *
     * @param nativeInstrumentCode 柜台原生合约编码。
     * @param hedgeFlag 投机套保标志。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdMarginRateQueried 通知。
     */
    AsterError queryMarginRate(const std::string& nativeInstrumentCode, Aster::HedgeFlag hedgeFlag);

    /**
     * @brief 查询手续费率。
     *
     * @param nativeInstrumentCode 柜台原生合约编码。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdCommissionRateQueried 通知。
     */
    AsterError queryCommissionRate(const std::string& nativeInstrumentCode);

    /**
     * @brief 查询结算单。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdSettlementInfoQueried 通知。
     */
    AsterError querySettlementInfo();

    /**
     * @brief 查询结算单。
     *
     * @param tradingDate 结算交易日。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdSettlementInfoQueried 通知。
     */
    AsterError querySettlementInfo(const AsterDate& tradingDate);

    /**
     * @brief 查询结算确认记录。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdSettlementConfirmationQueried 通知。
     */
    AsterError querySettlementConfirmation();

    /**
     * @brief 查询最大报单数量。
     *
     * @param nativeInstrumentCode 柜台原生合约编码。
     * @param direction 买卖方向。
     * @param offsetFlag 开平标志。
     * @param hedgeFlag 投机套保标志。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdMaxOrderVolumeQueried 通知。
     */
    AsterError queryMaxOrderVolume(const std::string& nativeInstrumentCode,
                                   Aster::Direction direction,
                                   Aster::OffsetFlag offsetFlag,
                                   Aster::HedgeFlag hedgeFlag);

    /**
     * @brief 确认结算单。
     *
     * @return 校验或提交失败直接返回错误，提交成功后通过 TdSettlementConfirmed 通知。
     */
    AsterError confirmSettlement();

    /**
     * @brief 提交经上层授权及风控检查的报单。
     *
     * @param input 使用标准合约编码的请求。
     *
     * @return 成功仅表示 SDK 接受本次提交，最终状态以柜台回报为准。
     */
    AsterError insertOrder(const AsterOrderRequest& input);

    /**
     * @brief 提交经上层授权及风控检查的撤单。
     *
     * @param input 使用标准合约编码的请求。
     *
     * @return 成功仅表示 SDK 接受本次提交，最终状态以柜台回报为准。
     */
    AsterError cancelOrder(const AsterOrderAction& input);

public:
    /**
     * @brief 读取交易 SDK 版本。
     *
     * @return 交易 SDK 版本。
     */
    static std::string version();

private:
    /**
     * @brief 拒绝跨线程访问交易会话。
     */
    void checkThread() const;

    /**
     * @brief 为下一笔 SDK 请求分配编号。
     *
     * @return 非零请求编号。
     */
    int nextRequestId();

    /**
     * @brief 清空交易身份、请求关联及登录信息。
     *
     * @param state 新的网络状态。
     */
    void resetSession(Aster::CtpState state);

    /**
     * @brief 在通知订阅者前核对请求类型和编号，末条响应释放请求槽。
     *
     * @param event 静态事件标识。
     * @param requestId 柜台请求编号。
     * @param finished 是否结束本次请求。
     *
     * @return 属于当前请求时返回真。
     */
    bool acceptResponse(const void* event, int requestId, bool finished);

    /**
     * @brief 按已加载的映射查找标准合约编码。
     *
     * @param nativeCode 柜台原生合约编码。
     *
     * @return 未找到时返回空字符串，禁止猜测交割年份。
     */
    std::string standardCode(const std::string& nativeCode) const;

    /**
     * @brief 维护同一合约的双向编码映射。
     *
     * @param instrument 合约快照。
     * @param exchange 交易所编码。
     */
    void rememberInstrument(const AsterInstrument& instrument, const std::string& exchange);

    /**
     * @brief 通用错误或中断时，向原请求的订阅者发布一次结束通知。
     *
     * @param event 静态事件标识。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     */
    void publishFailure(const void* event, AsterError error, int requestId);

    /**
     * @brief 转换交易所字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有交易所快照。
     */
    AsterExchange convert(const CThostFtdcExchangeField& data) const;

    /**
     * @brief 转换品种字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有品种快照。
     */
    AsterProduct convert(const CThostFtdcProductField& data) const;

    /**
     * @brief 转换合约字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有合约快照。
     */
    AsterInstrument convert(const CThostFtdcInstrumentField& data) const;

    /**
     * @brief 转换投资者字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有投资者快照。
     */
    AsterInvestor convert(const CThostFtdcInvestorField& data) const;

    /**
     * @brief 转换资金账户字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有资金账户快照。
     */
    AsterAccount convert(const CThostFtdcTradingAccountField& data) const;

    /**
     * @brief 转换持仓字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有持仓快照。
     */
    AsterPosition convert(const CThostFtdcInvestorPositionField& data) const;

    /**
     * @brief 转换持仓明细字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有持仓明细快照。
     */
    AsterPositionDetail convert(const CThostFtdcInvestorPositionDetailField& data) const;

    /**
     * @brief 转换委托字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有委托快照。
     */
    AsterOrder convert(const CThostFtdcOrderField& data) const;

    /**
     * @brief 转换成交字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有成交快照。
     */
    AsterTrade convert(const CThostFtdcTradeField& data) const;

    /**
     * @brief 转换保证金率字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有保证金率快照。
     */
    AsterMarginRate convert(const CThostFtdcInstrumentMarginRateField& data) const;

    /**
     * @brief 转换手续费率字段。
     *
     * @param data 回报字段，查询结束时允许为空。
     *
     * @return 自有手续费率快照。
     */
    AsterCommissionRate convert(const CThostFtdcInstrumentCommissionRateField& data) const;

private:
    /**
     * @brief 以已发布的市场快照更新编码索引。
     *
     * @param market 已加载的市场快照。
     */
    void onMarketLoaded(const AsterMarket& market);

    /**
     * @brief 通知交易引擎前置已连接，不自动登录。
     */
    void onConnected();

    /**
     * @brief 使交易身份失效，通知未完成的查询或会话请求。
     *
     * @param reason 断线原因码。
     */
    void onDisconnected(int reason);

    /**
     * @brief 转发已连接会话的心跳告警。
     *
     * @param seconds 距最后一次接收的秒数。
     */
    void onHeartbeatWarning(int seconds);

    /**
     * @brief 处理客户端认证最终结果。
     *
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     */
    void onAuthenticationFinished(AsterError error, int requestId);

    /**
     * @brief 处理登录最终结果。
     *
     * @param login 本次登录响应副本。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     */
    void onLoginFinished(const CThostFtdcRspUserLoginField& login, AsterError error, int requestId);

    /**
     * @brief 处理登出最终结果。
     *
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     */
    void onLogoutFinished(AsterError error, int requestId);

    /**
     * @brief 处理修改密码最终结果。
     *
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     */
    void onPasswordUpdated(AsterError error, int requestId);

    /**
     * @brief 处理结算确认最终结果。
     *
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     */
    void onSettlementConfirmed(AsterError error, int requestId);

    /**
     * @brief 关联通用错误，未关联的错误保留原始编号。
     *
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onError(AsterError error, int requestId, bool isLast);

    /**
     * @brief 处理交易所查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onExchangeQueried(const std::optional<CThostFtdcExchangeField>& data, AsterError error, int requestId, bool isLast);

    /**
     * @brief 处理品种查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onProductQueried(const std::optional<CThostFtdcProductField>& data, AsterError error, int requestId, bool isLast);

    /**
     * @brief 处理合约查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onInstrumentQueried(const std::optional<CThostFtdcInstrumentField>& data,
                             AsterError error,
                             int requestId,
                             bool isLast);

    /**
     * @brief 处理投资者查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onInvestorQueried(const std::optional<CThostFtdcInvestorField>& data, AsterError error, int requestId, bool isLast);

    /**
     * @brief 处理资金账户查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onAccountQueried(const std::optional<CThostFtdcTradingAccountField>& data,
                          AsterError error,
                          int requestId,
                          bool isLast);

    /**
     * @brief 处理持仓查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onPositionQueried(const std::optional<CThostFtdcInvestorPositionField>& data,
                           AsterError error,
                           int requestId,
                           bool isLast);

    /**
     * @brief 处理持仓明细查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onPositionDetailQueried(const std::optional<CThostFtdcInvestorPositionDetailField>& data,
                                 AsterError error,
                                 int requestId,
                                 bool isLast);

    /**
     * @brief 处理委托查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onOrderQueried(const std::optional<CThostFtdcOrderField>& data, AsterError error, int requestId, bool isLast);

    /**
     * @brief 处理成交查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onTradeQueried(const std::optional<CThostFtdcTradeField>& data, AsterError error, int requestId, bool isLast);

    /**
     * @brief 处理保证金率查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onMarginRateQueried(const std::optional<CThostFtdcInstrumentMarginRateField>& data,
                             AsterError error,
                             int requestId,
                             bool isLast);

    /**
     * @brief 处理手续费率查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onCommissionRateQueried(const std::optional<CThostFtdcInstrumentCommissionRateField>& data,
                                 AsterError error,
                                 int requestId,
                                 bool isLast);

    /**
     * @brief 处理结算单查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onSettlementInfoQueried(const std::optional<CThostFtdcSettlementInfoField>& data,
                                 AsterError error,
                                 int requestId,
                                 bool isLast);

    /**
     * @brief 处理结算确认记录查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onSettlementConfirmationQueried(const std::optional<CThostFtdcSettlementInfoConfirmField>& data,
                                         AsterError error,
                                         int requestId,
                                         bool isLast);

    /**
     * @brief 处理最大报单数量查询，空末行也会结束请求。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void onMaxOrderVolumeQueried(const std::optional<CThostFtdcQryMaxOrderVolumeField>& data,
                                 AsterError error,
                                 int requestId,
                                 bool isLast);

    /**
     * @brief 处理实时委托，未识别合约时通知核对。
     *
     * @param data 回报字段，查询结束时允许为空。
     */
    void onOrderReceived(const CThostFtdcOrderField& data);

    /**
     * @brief 处理实时成交，未识别合约时通知核对。
     *
     * @param data 回报字段，查询结束时允许为空。
     */
    void onTradeReceived(const CThostFtdcTradeField& data);

    /**
     * @brief 转发报单拒绝，保留请求关联。
     *
     * @param reference 报单引用或撤单操作引用。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     */
    void onOrderInsertFailed(std::string reference, AsterError error, int requestId);

    /**
     * @brief 转发撤单拒绝，保留请求关联。
     *
     * @param reference 报单引用或撤单操作引用。
     * @param error 响应错误信息。
     * @param requestId 柜台请求编号。
     */
    void onOrderActionFailed(int reference, AsterError error, int requestId);

    /**
     * @brief 转发柜台合约状态代码。
     *
     * @param exchange 交易所编码。
     * @param code 原生合约编码。
     * @param status 原生状态代码。
     */
    void onInstrumentStatusChanged(std::string exchange, std::string code, std::string status);

private:
    /**
     * @brief 接收连接通知，仅向主线程投递自有数据。
     */
    void OnFrontConnected() override;

    /**
     * @brief 接收断线通知，仅向主线程投递自有数据。
     *
     * @param reason 断线原因码。
     */
    void OnFrontDisconnected(int reason) override;

    /**
     * @brief 接收心跳告警，仅向主线程投递自有数据。
     *
     * @param seconds 距最后一次接收的秒数。
     */
    void OnHeartBeatWarning(int seconds) override;

    /**
     * @brief 接收客户端认证结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspAuthenticate(CThostFtdcRspAuthenticateField* data,
                           CThostFtdcRspInfoField* info,
                           int requestId,
                           bool isLast) override;

    /**
     * @brief 接收登录结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspUserLogin(CThostFtdcRspUserLoginField* data,
                        CThostFtdcRspInfoField* info,
                        int requestId,
                        bool isLast) override;

    /**
     * @brief 接收登出结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspUserLogout(CThostFtdcUserLogoutField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 接收修改密码结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspUserPasswordUpdate(CThostFtdcUserPasswordUpdateField* data,
                                 CThostFtdcRspInfoField* info,
                                 int requestId,
                                 bool isLast) override;

    /**
     * @brief 接收结算确认结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspSettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* data,
                                    CThostFtdcRspInfoField* info,
                                    int requestId,
                                    bool isLast) override;

    /**
     * @brief 接收通用错误，仅向主线程投递自有数据。
     *
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 接收交易所查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryExchange(CThostFtdcExchangeField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 接收品种查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryProduct(CThostFtdcProductField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 接收合约查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryInstrument(CThostFtdcInstrumentField* data,
                            CThostFtdcRspInfoField* info,
                            int requestId,
                            bool isLast) override;

    /**
     * @brief 接收投资者查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryInvestor(CThostFtdcInvestorField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 接收资金账户查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryTradingAccount(CThostFtdcTradingAccountField* data,
                                CThostFtdcRspInfoField* info,
                                int requestId,
                                bool isLast) override;

    /**
     * @brief 接收持仓查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryInvestorPosition(CThostFtdcInvestorPositionField* data,
                                  CThostFtdcRspInfoField* info,
                                  int requestId,
                                  bool isLast) override;

    /**
     * @brief 接收持仓明细查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryInvestorPositionDetail(CThostFtdcInvestorPositionDetailField* data,
                                        CThostFtdcRspInfoField* info,
                                        int requestId,
                                        bool isLast) override;

    /**
     * @brief 接收委托查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryOrder(CThostFtdcOrderField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 接收成交查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryTrade(CThostFtdcTradeField* data, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 接收保证金率查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryInstrumentMarginRate(CThostFtdcInstrumentMarginRateField* data,
                                      CThostFtdcRspInfoField* info,
                                      int requestId,
                                      bool isLast) override;

    /**
     * @brief 接收手续费率查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryInstrumentCommissionRate(CThostFtdcInstrumentCommissionRateField* data,
                                          CThostFtdcRspInfoField* info,
                                          int requestId,
                                          bool isLast) override;

    /**
     * @brief 接收结算单查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQrySettlementInfo(CThostFtdcSettlementInfoField* data,
                                CThostFtdcRspInfoField* info,
                                int requestId,
                                bool isLast) override;

    /**
     * @brief 接收结算确认记录查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQrySettlementInfoConfirm(CThostFtdcSettlementInfoConfirmField* data,
                                       CThostFtdcRspInfoField* info,
                                       int requestId,
                                       bool isLast) override;

    /**
     * @brief 接收最大报单数量查询结果，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspQryMaxOrderVolume(CThostFtdcQryMaxOrderVolumeField* data,
                                CThostFtdcRspInfoField* info,
                                int requestId,
                                bool isLast) override;

    /**
     * @brief 接收报单错误响应，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspOrderInsert(CThostFtdcInputOrderField* data,
                          CThostFtdcRspInfoField* info,
                          int requestId,
                          bool isLast) override;

    /**
     * @brief 接收报单错误通知，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     */
    void OnErrRtnOrderInsert(CThostFtdcInputOrderField* data, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 接收撤单错误响应，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     * @param requestId 柜台请求编号。
     * @param isLast 是否最后一条。
     */
    void OnRspOrderAction(CThostFtdcInputOrderActionField* data,
                          CThostFtdcRspInfoField* info,
                          int requestId,
                          bool isLast) override;

    /**
     * @brief 接收撤单错误通知，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     * @param info 本次回调的错误信息，可为空。
     */
    void OnErrRtnOrderAction(CThostFtdcOrderActionField* data, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 接收柜台实时通知，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     */
    void OnRtnOrder(CThostFtdcOrderField* data) override;

    /**
     * @brief 接收柜台实时通知，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     */
    void OnRtnTrade(CThostFtdcTradeField* data) override;

    /**
     * @brief 接收柜台实时通知，仅向主线程投递自有数据。
     *
     * @param data 回报字段，查询结束时允许为空。
     */
    void OnRtnInstrumentStatus(CThostFtdcInstrumentStatusField* data) override;

private:
    /**
     * @brief 按固定字段容量读取，避免越过非零结尾缓冲区。
     *
     * @param source 柜台字符数组。
     *
     * @return 字段的自有字节副本。
     */
    template<std::size_t N>
    static std::string field(const char (&source)[N])
    {
        return std::string(source, strnlen_s(source, N));
    }

    /**
     * @brief 写入柜台字符数组，不允许截断。
     *
     * @param target 请求字段。
     * @param text 待写入字节。
     *
     * @return 超长或含嵌入空字符时返回假。
     */
    template<std::size_t N>
    static bool writeField(char (&target)[N], const std::string& text)
    {
        if (text.size() >= N || text.find('\0') != std::string::npos)
        {
            return false;
        }
        std::memcpy(target, text.data(), text.size());
        target[text.size()] = '\0';
        return true;
    }

    /**
     * @brief 提取错误码，转换柜台错误说明。
     *
     * @param info 本次回调的错误信息，可为空。
     *
     * @return 错误快照，零错误码表示成功。
     */
    static AsterError responseError(const CThostFtdcRspInfoField* info);

    /**
     * @brief 转换缺省数值。
     *
     * @param value 待转换的值。
     *
     * @return 正常数值或 NaN。
     */
    static double number(double value) noexcept;

    /**
     * @brief 将GBK 转换为 UTF-8。
     *
     * @param text 待转换的字符串。
     *
     * @return 转换失败时返回空字符串。
     */
    static std::string fromGbk(const std::string& text);

    /**
     * @brief 将UTF-8 转换为 GBK。
     *
     * @param text 待转换的字符串。
     *
     * @return 转换失败时返回空字符串。
     */
    static std::string toGbk(const std::string& text);

    /**
     * @brief 转换柜台 ProductType 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::ProductType toProductType(char value) noexcept;

    /**
     * @brief 转换柜台 InstrumentLifePhase 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::InstrumentLifePhase toInstrumentLifePhase(char value) noexcept;

    /**
     * @brief 转换柜台 PositionType 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::PositionType toPositionType(char value) noexcept;

    /**
     * @brief 转换柜台 PositionDateType 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::PositionDateType toPositionDateType(char value) noexcept;

    /**
     * @brief 转换柜台 Direction 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::Direction toDirection(char value) noexcept;

    /**
     * @brief 转换 Direction 为柜台编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回空字符。
     */
    static char encode(Aster::Direction value) noexcept;

    /**
     * @brief 转换柜台 OffsetFlag 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::OffsetFlag toOffsetFlag(char value) noexcept;

    /**
     * @brief 转换 OffsetFlag 为柜台编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回空字符。
     */
    static char encode(Aster::OffsetFlag value) noexcept;

    /**
     * @brief 转换柜台 HedgeFlag 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::HedgeFlag toHedgeFlag(char value) noexcept;

    /**
     * @brief 转换 HedgeFlag 为柜台编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回空字符。
     */
    static char encode(Aster::HedgeFlag value) noexcept;

    /**
     * @brief 转换柜台 OrderPriceType 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::OrderPriceType toOrderPriceType(char value) noexcept;

    /**
     * @brief 转换 OrderPriceType 为柜台编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回空字符。
     */
    static char encode(Aster::OrderPriceType value) noexcept;

    /**
     * @brief 转换柜台 TimeCondition 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::TimeCondition toTimeCondition(char value) noexcept;

    /**
     * @brief 转换 TimeCondition 为柜台编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回空字符。
     */
    static char encode(Aster::TimeCondition value) noexcept;

    /**
     * @brief 转换柜台 VolumeCondition 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::VolumeCondition toVolumeCondition(char value) noexcept;

    /**
     * @brief 转换 VolumeCondition 为柜台编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回空字符。
     */
    static char encode(Aster::VolumeCondition value) noexcept;

    /**
     * @brief 转换柜台 ContingentCondition 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::ContingentCondition toContingentCondition(char value) noexcept;

    /**
     * @brief 转换 ContingentCondition 为柜台编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回空字符。
     */
    static char encode(Aster::ContingentCondition value) noexcept;

    /**
     * @brief 转换柜台 ForceCloseReason 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::ForceCloseReason toForceCloseReason(char value) noexcept;

    /**
     * @brief 转换 ForceCloseReason 为柜台编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回空字符。
     */
    static char encode(Aster::ForceCloseReason value) noexcept;

    /**
     * @brief 转换柜台 OrderStatus 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::OrderStatus toOrderStatus(char value) noexcept;

    /**
     * @brief 转换柜台 OrderSubmitStatus 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::OrderSubmitStatus toOrderSubmitStatus(char value) noexcept;

    /**
     * @brief 转换柜台 OrderSource 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::OrderSource toOrderSource(char value) noexcept;

    /**
     * @brief 转换柜台 OrderType 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::OrderType toOrderType(char value) noexcept;

    /**
     * @brief 转换柜台 TradeType 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::TradeType toTradeType(char value) noexcept;

    /**
     * @brief 转换柜台 PriceSource 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::PriceSource toPriceSource(char value) noexcept;

    /**
     * @brief 转换柜台 TradeSource 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::TradeSource toTradeSource(char value) noexcept;

    /**
     * @brief 转换柜台 TradingRole 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::TradingRole toTradingRole(char value) noexcept;

    /**
     * @brief 转换柜台 PositionDirection 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::PositionDirection toPositionDirection(char value) noexcept;

    /**
     * @brief 转换柜台 PositionDate 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::PositionDate toPositionDate(char value) noexcept;

    /**
     * @brief 转换柜台 SpecialPositionType 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::SpecialPositionType toSpecialPositionType(char value) noexcept;

    /**
     * @brief 转换柜台 BusinessType 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::BusinessType toBusinessType(char value) noexcept;

    /**
     * @brief 转换柜台 InvestorRange 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::InvestorRange toInvestorRange(char value) noexcept;

    /**
     * @brief 转换柜台 IdCardType 编码。
     *
     * @param value 待转换的值。
     *
     * @return 无法识别时返回 Unknown。
     */
    static Aster::IdCardType toIdCardType(char value) noexcept;

private:
    AsterTdApi(const AsterTdApi&) = delete;
    AsterTdApi& operator=(const AsterTdApi&) = delete;
    AsterTdApi(AsterTdApi&&) = delete;
    AsterTdApi& operator=(AsterTdApi&&) = delete;

private:
    const std::thread::id m_ownerThread; ///< 主线程。
    CThostFtdcTraderApi* m_api; ///< 由 Release 释放的交易实例。
    std::shared_ptr<const AsterCtpAddress> m_session; ///< 排队回调借用本次启动的弱引用。
    AsterCtpAddress m_nameServer; ///< 名字服务器。
    std::string m_registeredAddress; ///< 注册期间有效的地址缓冲区。
    CThostFtdcFensUserInfoField m_fensUserInfo; ///< FENS 配置。
    std::string m_brokerId; ///< 当前经纪公司。
    std::string m_userId; ///< 当前登录用户。
    std::string m_investorId; ///< 默认与登录用户相同，投资者查询成功后校正。
    Aster::CtpState m_state; ///< 连接及登录状态。
    bool m_authenticated; ///< 当前连接认证结果。
    AsterDate m_tradingDate; ///< 柜台交易日。
    int m_frontId; ///< 登录前置编号。
    int m_sessionId; ///< 交易会话编号。
    std::string m_maxOrderRef; ///< 登录回报中的最大报单引用。
    int m_requestId; ///< SDK 请求序号。
    int m_pendingId; ///< 在途会话或查询请求编号，零表示空闲。
    const void* m_pendingEvent; ///< 待完成的静态事件标识，仅比较地址。
    std::unordered_map<std::string, std::string> m_nativeCodes; ///< 标准合约编码到原生编码。
    std::unordered_map<std::string, std::string> m_standardCodes; ///< 原生合约编码到标准编码。
    std::string m_settlementBytes; ///< 待拼接的结算单原始字节。
    std::vector<std::pair<AsterInstrument, std::string>> m_instruments; ///< 成功结束前暂存本次合约映射。
    bool m_fullQuery; ///< 全量合约查询完成后替换旧映射。
    std::unordered_map<std::string, std::string> m_exchanges; ///< 标准合约所属交易所，用于校验报单和撤单。
};
