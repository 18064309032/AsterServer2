#pragma once

#include <string>

#include "astereventkey.h"

class AsterAccount;
class AsterCommissionRate;
class AsterDate;
class AsterExchange;
class AsterInstrument;
class AsterInvestor;
class AsterMarginRate;
class AsterOrder;
class AsterPosition;
class AsterPositionDetail;
class AsterProduct;
class AsterTrade;
class AsterBar;
class AsterError;
class AsterMarket;
class AsterMulticastInstrument;
class AsterTick;

/**
 * @brief 集中定义应用事件标识。订阅和投递时按常量引用传递，标识地址仅在进程内有效。
 */
class AsterEvent
{
public:
    inline static constexpr AsterEventKey<AsterMarket> MarketLoaded{}; ///< 完整市场基础资料已加载。
    inline static constexpr AsterEventKey<> MdConnected{}; ///< 行情前置已连接，尚需登录。
    inline static constexpr AsterEventKey<int> MdDisconnected{}; ///< 行情前置已断开，携带断开原因。
    inline static constexpr AsterEventKey<int> MdHeartbeatWarning{}; ///< 行情心跳告警，携带距上次接收数据的秒数。
    inline static constexpr AsterEventKey<AsterError> MdLoginFinished{}; ///< 行情登录结果，包含登录失败。
    inline static constexpr AsterEventKey<AsterError> MdLogoutFinished{}; ///< 行情登出结果。
    /// 组播合约快照、结果、请求编号、是否最后一条。
    inline static constexpr AsterEventKey<AsterMulticastInstrument, AsterError, int, bool> MdMulticastInstrumentQueried{};

    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdSubscribed{}; ///< 行情订阅响应，依次为原生合约编码、结果、是否最后一条。
    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdUnsubscribed{}; ///< 行情退订响应，依次为原生合约编码、结果、是否最后一条。
    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdForQuoteSubscribed{}; ///< 询价订阅响应，依次为原生合约编码、结果、是否最后一条。
    inline static constexpr AsterEventKey<std::string, AsterError, bool> MdForQuoteUnsubscribed{}; ///< 询价退订响应，依次为原生合约编码、结果、是否最后一条。
    inline static constexpr AsterEventKey<std::string> MdForQuoteReceived{}; ///< 收到询价通知，携带原生合约编码。
    inline static constexpr AsterEventKey<AsterError, int, bool> MdError{}; ///< 行情错误，依次为错误、请求编号、是否最后一条。

    inline static constexpr AsterEventKey<AsterTick> MdTickReceived{}; ///< 柜台原始行情快照。
    inline static constexpr AsterEventKey<AsterTick> TickReceived{}; ///< 行情引擎处理后的标准行情快照。

    inline static constexpr AsterEventKey<AsterBar> BarStarted{}; ///< K 线开始时的快照。
    inline static constexpr AsterEventKey<AsterBar> BarUpdated{}; ///< K 线更新后的快照。
    inline static constexpr AsterEventKey<AsterBar> BarCompleted{}; ///< K 线完成时的快照。

    inline static constexpr AsterEventKey<> TdConnected{}; ///< 连接成功。
    inline static constexpr AsterEventKey<int> TdDisconnected{}; ///< 断线原因。
    inline static constexpr AsterEventKey<int> TdHeartbeatWarning{}; ///< 心跳超时秒数。
    inline static constexpr AsterEventKey<AsterError> TdAuthenticationFinished{}; ///< 认证结果。
    inline static constexpr AsterEventKey<AsterError> TdLoginFinished{}; ///< 登录结果。
    inline static constexpr AsterEventKey<AsterError> TdLogoutFinished{}; ///< 登出结果。
    inline static constexpr AsterEventKey<AsterError> TdPasswordUpdated{}; ///< 修改交易密码结果。
    inline static constexpr AsterEventKey<AsterError> TdSettlementConfirmed{}; ///< 确认结算结果。
    inline static constexpr AsterEventKey<AsterError, int, bool> TdError{}; ///< 错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterExchange, AsterError, int, bool> TdExchangeQueried{}; ///< 交易所、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterProduct, AsterError, int, bool> TdProductQueried{}; ///< 品种、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterInstrument, AsterError, int, bool> TdInstrumentQueried{}; ///< 合约、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterInvestor, AsterError, int, bool> TdInvestorQueried{}; ///< 投资者、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterAccount, AsterError, int, bool> TdAccountQueried{}; ///< 资金账户、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterPosition, AsterError, int, bool> TdPositionQueried{}; ///< 持仓、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterPositionDetail, AsterError, int, bool> TdPositionDetailQueried{}; ///< 持仓明细、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterOrder, AsterError, int, bool> TdOrderQueried{}; ///< 委托、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterTrade, AsterError, int, bool> TdTradeQueried{}; ///< 成交、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterMarginRate, AsterError, int, bool> TdMarginRateQueried{}; ///< 保证金率、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterCommissionRate, AsterError, int, bool> TdCommissionRateQueried{}; ///< 手续费率、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<std::string, AsterError, int, bool> TdSettlementInfoQueried{}; ///< 结算单、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterDate, AsterError, int, bool> TdSettlementConfirmationQueried{}; ///< 结算确认记录、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<int, AsterError, int, bool> TdMaxOrderVolumeQueried{}; ///< 最大报单数量、错误、请求编号、是否结束。
    inline static constexpr AsterEventKey<AsterOrder> TdOrderReceived{}; ///< 柜台委托回报。
    inline static constexpr AsterEventKey<AsterTrade> TdTradeReceived{}; ///< 柜台成交回报。
    inline static constexpr AsterEventKey<std::string, AsterError, int> TdOrderInsertFailed{}; ///< 报单引用、错误、请求编号。
    inline static constexpr AsterEventKey<int, AsterError, int> TdOrderActionFailed{}; ///< 操作引用、错误、请求编号。
    inline static constexpr AsterEventKey<std::string, std::string, std::string> TdInstrumentStatusChanged{}; ///< 交易所、原生合约编码、柜台状态代码。

private:
    AsterEvent() = delete;
    AsterEvent(const AsterEvent&) = delete;
    AsterEvent& operator=(const AsterEvent&) = delete;
    AsterEvent(AsterEvent&&) = delete;
    AsterEvent& operator=(AsterEvent&&) = delete;
};
