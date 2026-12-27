#pragma once

#include <cstddef>
#include <string_view>
#include <utility>

#include "asteraccount.h"
#include "astererror.h"
#include "asterevent.h"
#include "asterinvestor.h"
#include "asterloginresponse.h"
#include "asterorder.h"
#include "asterorderaction.h"
#include "asterorderactionreport.h"
#include "asterorderrequest.h"
#include "asterposition.h"
#include "asterpositiondetail.h"
#include "astersettlementconfirm.h"
#include "astersettlementinfo.h"
#include "astertdrecords.h"
#include "astertrade.h"

namespace AsterTd
{
/** @brief 仅带响应元数据的通知。 */
struct Empty
{
};

/** @brief 按柜台回调区分事件，即使负载相同也可独立订阅。 */
enum class Kind
{
    FrontConnected,
    FrontDisconnected,
    HeartBeatWarning,
    RspAuthenticate,
    RspUserLogin,
    RspUserLogout,
    RspUserPasswordUpdate,
    RspTradingAccountPasswordUpdate,
    RspUserAuthMethod,
    RspGenUserCaptcha,
    RspGenUserText,
    RspOrderInsert,
    RspParkedOrderInsert,
    RspParkedOrderAction,
    RspOrderAction,
    RspQryMaxOrderVolume,
    RspSettlementInfoConfirm,
    RspRemoveParkedOrder,
    RspRemoveParkedOrderAction,
    RspExecOrderInsert,
    RspExecOrderAction,
    RspForQuoteInsert,
    RspQuoteInsert,
    RspQuoteAction,
    RspBatchOrderAction,
    RspOptionSelfCloseInsert,
    RspOptionSelfCloseAction,
    RspCombActionInsert,
    RspQryOrder,
    RspQryTrade,
    RspQryInvestorPosition,
    RspQryTradingAccount,
    RspQryInvestor,
    RspQryTradingCode,
    RspQryInstrumentMarginRate,
    RspQryInstrumentCommissionRate,
    RspQryExchange,
    RspQryProduct,
    RspQryInstrument,
    RspQryDepthMarketData,
    RspQryTraderOffer,
    RspQrySettlementInfo,
    RspQryTransferBank,
    RspQryInvestorPositionDetail,
    RspQryNotice,
    RspQrySettlementInfoConfirm,
    RspQryInvestorPositionCombineDetail,
    RspQryCFMMCTradingAccountKey,
    RspQryEWarrantOffset,
    RspQryInvestorProductGroupMargin,
    RspQryExchangeMarginRate,
    RspQryExchangeMarginRateAdjust,
    RspQryExchangeRate,
    RspQrySecAgentACIDMap,
    RspQryProductExchRate,
    RspQryProductGroup,
    RspQryMMInstrumentCommissionRate,
    RspQryMMOptionInstrCommRate,
    RspQryInstrumentOrderCommRate,
    RspQrySecAgentTradingAccount,
    RspQrySecAgentCheckMode,
    RspQrySecAgentTradeInfo,
    RspQryOptionInstrTradeCost,
    RspQryOptionInstrCommRate,
    RspQryExecOrder,
    RspQryForQuote,
    RspQryQuote,
    RspQryOptionSelfClose,
    RspQryInvestUnit,
    RspQryCombInstrumentGuard,
    RspQryCombAction,
    RspQryTransferSerial,
    RspQryAccountregister,
    RspError,
    RtnOrder,
    RtnTrade,
    ErrRtnOrderInsert,
    ErrRtnOrderAction,
    RtnInstrumentStatus,
    RtnBulletin,
    RtnTradingNotice,
    RtnErrorConditionalOrder,
    RtnExecOrder,
    ErrRtnExecOrderInsert,
    ErrRtnExecOrderAction,
    ErrRtnForQuoteInsert,
    RtnQuote,
    ErrRtnQuoteInsert,
    ErrRtnQuoteAction,
    RtnForQuoteRsp,
    RtnCFMMCTradingAccountToken,
    ErrRtnBatchOrderAction,
    RtnOptionSelfClose,
    ErrRtnOptionSelfCloseInsert,
    ErrRtnOptionSelfCloseAction,
    RtnCombAction,
    ErrRtnCombActionInsert,
    RspQryContractBank,
    RspQryParkedOrder,
    RspQryParkedOrderAction,
    RspQryTradingNotice,
    RspQryBrokerTradingParams,
    RspQryBrokerTradingAlgos,
    RspQueryCFMMCTradingAccountToken,
    RtnFromBankToFutureByBank,
    RtnFromFutureToBankByBank,
    RtnRepealFromBankToFutureByBank,
    RtnRepealFromFutureToBankByBank,
    RtnFromBankToFutureByFuture,
    RtnFromFutureToBankByFuture,
    RtnRepealFromBankToFutureByFutureManual,
    RtnRepealFromFutureToBankByFutureManual,
    RtnQueryBankBalanceByFuture,
    ErrRtnBankToFutureByFuture,
    ErrRtnFutureToBankByFuture,
    ErrRtnRepealBankToFutureByFutureManual,
    ErrRtnRepealFutureToBankByFutureManual,
    ErrRtnQueryBankBalanceByFuture,
    RtnRepealFromBankToFutureByFuture,
    RtnRepealFromFutureToBankByFuture,
    RspFromBankToFutureByFuture,
    RspFromFutureToBankByFuture,
    RspQueryBankAccountMoneyByFuture,
    RtnOpenAccountByBank,
    RtnCancelAccountByBank,
    RtnChangeAccountByBank,
    RspQryClassifiedInstrument,
    RspQryCombPromotionParam,
    RspQryRiskSettleInvstPosition,
    RspQryRiskSettleProductStatus,
    RspQrySPBMFutureParameter,
    RspQrySPBMOptionParameter,
    RspQrySPBMIntraParameter,
    RspQrySPBMInterParameter,
    RspQrySPBMPortfDefinition,
    RspQrySPBMInvestorPortfDef,
    RspQryInvestorPortfMarginRatio,
    RspQryInvestorProdSPBMDetail,
    RspQryInvestorCommoditySPMMMargin,
    RspQryInvestorCommodityGroupSPMMMargin,
    RspQrySPMMInstParam,
    RspQrySPMMProductParam,
    RspQrySPBMAddOnInterParameter,
    RspQryRCAMSCombProductInfo,
    RspQryRCAMSInstrParameter,
    RspQryRCAMSIntraParameter,
    RspQryRCAMSInterParameter,
    RspQryRCAMSShortOptAdjustParam,
    RspQryRCAMSInvestorCombPosition,
    RspQryInvestorProdRCAMSMargin,
    RspQryRULEInstrParameter,
    RspQryRULEIntraParameter,
    RspQryRULEInterParameter,
    RspQryInvestorProdRULEMargin,
    RspQryInvestorPortfSetting,
};

inline constexpr std::string_view descriptions[] =
{
    "前置连接",
    "前置断开",
    "心跳告警",
    "客户端认证响应",
    "登录请求响应",
    "登出请求响应",
    "用户口令更新请求响应",
    "资金账户口令更新请求响应",
    "查询用户当前支持的认证模式的回复",
    "获取图形验证码请求的回复",
    "获取短信验证码请求的回复",
    "报单录入请求响应",
    "预埋单录入请求响应",
    "预埋撤单录入请求响应",
    "报单操作请求响应",
    "查询最大报单数量响应",
    "投资者结算结果确认响应",
    "删除预埋单响应",
    "删除预埋撤单响应",
    "执行宣告录入请求响应",
    "执行宣告操作请求响应",
    "询价录入请求响应",
    "报价录入请求响应",
    "报价操作请求响应",
    "批量报单操作请求响应",
    "期权自对冲录入请求响应",
    "期权自对冲操作请求响应",
    "申请组合录入请求响应",
    "请求查询报单响应",
    "请求查询成交响应",
    "请求查询投资者持仓响应",
    "请求查询资金账户响应",
    "请求查询投资者响应",
    "请求查询交易编码响应",
    "请求查询合约保证金率响应",
    "请求查询合约手续费率响应",
    "请求查询交易所响应",
    "请求查询产品响应",
    "请求查询合约响应",
    "请求查询行情响应",
    "请求查询交易员报盘机响应",
    "请求查询投资者结算结果响应",
    "请求查询转帐银行响应",
    "请求查询投资者持仓明细响应",
    "请求查询客户通知响应",
    "请求查询结算信息确认响应",
    "请求查询投资者持仓明细响应",
    "查询保证金监管系统经纪公司资金账户密钥响应",
    "请求查询仓单折抵信息响应",
    "请求查询投资者品种/跨品种保证金响应",
    "请求查询交易所保证金率响应",
    "请求查询交易所调整保证金率响应",
    "请求查询汇率响应",
    "请求查询二级代理操作员银期权限响应",
    "请求查询产品报价汇率",
    "请求查询产品组",
    "请求查询做市商合约手续费率响应",
    "请求查询做市商期权合约手续费响应",
    "请求查询报单手续费响应",
    "请求查询资金账户响应",
    "请求查询二级代理商资金校验模式响应",
    "请求查询二级代理商信息响应",
    "请求查询期权交易成本响应",
    "请求查询期权合约手续费响应",
    "请求查询执行宣告响应",
    "请求查询询价响应",
    "请求查询报价响应",
    "请求查询期权自对冲响应",
    "请求查询投资单元响应",
    "请求查询组合合约安全系数响应",
    "请求查询申请组合响应",
    "请求查询转帐流水响应",
    "请求查询银期签约关系响应",
    "错误应答",
    "报单通知",
    "成交通知",
    "报单录入错误回报",
    "报单操作错误回报",
    "合约交易状态通知",
    "交易所公告通知",
    "交易通知",
    "提示条件单校验错误",
    "执行宣告通知",
    "执行宣告录入错误回报",
    "执行宣告操作错误回报",
    "询价录入错误回报",
    "报价通知",
    "报价录入错误回报",
    "报价操作错误回报",
    "询价通知",
    "保证金监控中心用户令牌",
    "批量报单操作错误回报",
    "期权自对冲通知",
    "期权自对冲录入错误回报",
    "期权自对冲操作错误回报",
    "申请组合通知",
    "申请组合录入错误回报",
    "请求查询签约银行响应",
    "请求查询预埋单响应",
    "请求查询预埋撤单响应",
    "请求查询交易通知响应",
    "请求查询经纪公司交易参数响应",
    "请求查询经纪公司交易算法响应",
    "请求查询监控中心用户令牌",
    "银行发起银行资金转期货通知",
    "银行发起期货资金转银行通知",
    "银行发起冲正银行转期货通知",
    "银行发起冲正期货转银行通知",
    "期货发起银行资金转期货通知",
    "期货发起期货资金转银行通知",
    "系统运行时期货端手工发起冲正银行转期货请求，银行处理完毕后报盘发回的通知",
    "系统运行时期货端手工发起冲正期货转银行请求，银行处理完毕后报盘发回的通知",
    "期货发起查询银行余额通知",
    "期货发起银行资金转期货错误回报",
    "期货发起期货资金转银行错误回报",
    "系统运行时期货端手工发起冲正银行转期货错误回报",
    "系统运行时期货端手工发起冲正期货转银行错误回报",
    "期货发起查询银行余额错误回报",
    "期货发起冲正银行转期货请求，银行处理完毕后报盘发回的通知",
    "期货发起冲正期货转银行请求，银行处理完毕后报盘发回的通知",
    "期货发起银行资金转期货应答",
    "期货发起期货资金转银行应答",
    "期货发起查询银行余额应答",
    "银行发起银期开户通知",
    "银行发起银期销户通知",
    "银行发起变更银行账号通知",
    "请求查询分类合约响应",
    "请求组合优惠比例响应",
    "投资者风险结算持仓查询响应",
    "风险结算产品查询响应",
    "SPBM期货合约参数查询响应",
    "SPBM期权合约参数查询响应",
    "SPBM品种内对锁仓折扣参数查询响应",
    "SPBM跨品种抵扣参数查询响应",
    "SPBM组合保证金套餐查询响应",
    "投资者SPBM套餐选择查询响应",
    "投资者新型组合保证金系数查询响应",
    "投资者产品SPBM明细查询响应",
    "投资者商品组SPMM记录查询响应",
    "投资者商品群SPMM记录查询响应",
    "SPMM合约参数查询响应",
    "SPMM产品参数查询响应",
    "SPBM附加跨品种抵扣参数查询响应",
    "RCAMS产品组合信息查询响应",
    "RCAMS同合约风险对冲参数查询响应",
    "RCAMS品种内风险对冲参数查询响应",
    "RCAMS跨品种风险折抵参数查询响应",
    "RCAMS空头期权风险调整参数查询响应",
    "RCAMS策略组合持仓查询响应",
    "投资者品种RCAMS保证金查询响应",
    "RULE合约保证金参数查询响应",
    "RULE品种内对锁仓折扣参数查询响应",
    "RULE跨品种抵扣参数查询响应",
    "投资者产品RULE保证金查询响应",
    "投资者投资者新组保设置查询响应",
};

/**
 * @brief 柜台接入事件，按值保存 SDK 回调快照，不代表交易引擎已经核对的业务状态。
 * 请求编号仅用于当前交易会话。只有请求响应携带结束标志。
 */
template<Kind K, typename Record>
class Event final : public AsterEvent
{
public:
    /**
     * @brief 保存回调离开 SDK 线程后仍需使用的数据。
     *
     * @param record 自有记录，连接断开和心跳事件分别携带原因码和秒数。
     * @param present 是否提供了记录或标量，独立于错误码和结束标志。
     * @param error 柜台响应错误，通知内嵌的业务错误保留在记录中。
     * @param requestId 请求编号，无独立编号时取回显中的编号或零。
     * @param isLast 仅用于请求响应。
     */
    Event(Record record, bool present, AsterError error = AsterError(), int requestId = 0, bool isLast = false)
        : m_record(std::move(record))
        , m_present(present)
        , m_error(std::move(error))
        , m_requestId(requestId)
        , m_isLast(isLast)
    {
    }

public:
    /**
     * @brief 获取回调负载。
     *
     * @return 事件拥有的只读引用，未提供记录时为默认对象。
     */
    const Record& record() const noexcept
    {
        return m_record;
    }

    /**
     * @brief 区分无记录与内容全零的记录。
     *
     * @return 提供了负载时为真。
     */
    bool hasRecord() const noexcept
    {
        return m_present;
    }

    /**
     * @brief 获取本次响应的错误。
     *
     * @return 事件持有的错误信息。
     */
    const AsterError& error() const noexcept
    {
        return m_error;
    }

    /**
     * @brief 获取交易会话内的请求编号。
     *
     * @return 柜台请求编号，不是业务请求编号。
     */
    int requestId() const noexcept
    {
        return m_requestId;
    }

    /**
     * @brief 判断请求响应是否结束。
     *
     * @return 柜台的最后一条标志，无此参数的通知返回假。
     */
    bool isLast() const noexcept
    {
        return m_isLast;
    }

public:
    /**
     * @brief 获取事件名称。
     *
     * @return 接入事件模板名称。
     */
    std::string_view name() const noexcept override
    {
        return "AsterTd::Event";
    }

    /**
     * @brief 获取接入事件来源。
     *
     * @return 交易接口名称。
     */
    std::string_view source() const noexcept override
    {
        return "AsterTdApi";
    }

    /**
     * @brief 获取回调说明，不暴露负载。
     *
     * @return 当前回调的中文说明。
     */
    std::string_view description() const noexcept override
    {
        return descriptions[static_cast<std::size_t>(K)];
    }

    /**
     * @brief 获取事件类别。
     *
     * @return 交易类别。
     */
    Category category() const noexcept override
    {
        return Category::Trade;
    }

private:
    Record m_record; ///< 回报快照。
    bool m_present; ///< 是否收到原生记录。
    AsterError m_error; ///< 响应错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 末条响应标志。
};

using FrontConnectedEvent = Event<Kind::FrontConnected, Empty>;
using FrontDisconnectedEvent = Event<Kind::FrontDisconnected, int>;
using HeartBeatWarningEvent = Event<Kind::HeartBeatWarning, int>;
using RspAuthenticateEvent = Event<Kind::RspAuthenticate, Empty>;
using RspUserLoginEvent = Event<Kind::RspUserLogin, AsterLoginResponse>;
using RspUserLogoutEvent = Event<Kind::RspUserLogout, Empty>;
using RspUserPasswordUpdateEvent = Event<Kind::RspUserPasswordUpdate, UserPasswordUpdate>;
using RspTradingAccountPasswordUpdateEvent = Event<Kind::RspTradingAccountPasswordUpdate, TradingAccountPasswordUpdate>;
using RspUserAuthMethodEvent = Event<Kind::RspUserAuthMethod, RspUserAuthMethod>;
using RspGenUserCaptchaEvent = Event<Kind::RspGenUserCaptcha, RspGenUserCaptcha>;
using RspGenUserTextEvent = Event<Kind::RspGenUserText, RspGenUserText>;
using RspOrderInsertEvent = Event<Kind::RspOrderInsert, AsterOrderRequest>;
using RspParkedOrderInsertEvent = Event<Kind::RspParkedOrderInsert, ParkedOrder>;
using RspParkedOrderActionEvent = Event<Kind::RspParkedOrderAction, ParkedOrderAction>;
using RspOrderActionEvent = Event<Kind::RspOrderAction, AsterOrderAction>;
using RspQryMaxOrderVolumeEvent = Event<Kind::RspQryMaxOrderVolume, QryMaxOrderVolume>;
using RspSettlementInfoConfirmEvent = Event<Kind::RspSettlementInfoConfirm, AsterSettlementConfirm>;
using RspRemoveParkedOrderEvent = Event<Kind::RspRemoveParkedOrder, RemoveParkedOrder>;
using RspRemoveParkedOrderActionEvent = Event<Kind::RspRemoveParkedOrderAction, RemoveParkedOrderAction>;
using RspExecOrderInsertEvent = Event<Kind::RspExecOrderInsert, InputExecOrder>;
using RspExecOrderActionEvent = Event<Kind::RspExecOrderAction, InputExecOrderAction>;
using RspForQuoteInsertEvent = Event<Kind::RspForQuoteInsert, InputForQuote>;
using RspQuoteInsertEvent = Event<Kind::RspQuoteInsert, InputQuote>;
using RspQuoteActionEvent = Event<Kind::RspQuoteAction, InputQuoteAction>;
using RspBatchOrderActionEvent = Event<Kind::RspBatchOrderAction, InputBatchOrderAction>;
using RspOptionSelfCloseInsertEvent = Event<Kind::RspOptionSelfCloseInsert, InputOptionSelfClose>;
using RspOptionSelfCloseActionEvent = Event<Kind::RspOptionSelfCloseAction, InputOptionSelfCloseAction>;
using RspCombActionInsertEvent = Event<Kind::RspCombActionInsert, InputCombAction>;
using RspQryOrderEvent = Event<Kind::RspQryOrder, AsterOrder>;
using RspQryTradeEvent = Event<Kind::RspQryTrade, AsterTrade>;
using RspQryInvestorPositionEvent = Event<Kind::RspQryInvestorPosition, AsterPosition>;
using RspQryTradingAccountEvent = Event<Kind::RspQryTradingAccount, AsterAccount>;
using RspQryInvestorEvent = Event<Kind::RspQryInvestor, AsterInvestor>;
using RspQryTradingCodeEvent = Event<Kind::RspQryTradingCode, TradingCode>;
using RspQryInstrumentMarginRateEvent = Event<Kind::RspQryInstrumentMarginRate, InstrumentMarginRate>;
using RspQryInstrumentCommissionRateEvent = Event<Kind::RspQryInstrumentCommissionRate, InstrumentCommissionRate>;
using RspQryExchangeEvent = Event<Kind::RspQryExchange, Exchange>;
using RspQryProductEvent = Event<Kind::RspQryProduct, Product>;
using RspQryInstrumentEvent = Event<Kind::RspQryInstrument, Instrument>;
using RspQryDepthMarketDataEvent = Event<Kind::RspQryDepthMarketData, DepthMarketData>;
using RspQryTraderOfferEvent = Event<Kind::RspQryTraderOffer, TraderOffer>;
using RspQrySettlementInfoEvent = Event<Kind::RspQrySettlementInfo, AsterSettlementInfo>;
using RspQryTransferBankEvent = Event<Kind::RspQryTransferBank, TransferBank>;
using RspQryInvestorPositionDetailEvent = Event<Kind::RspQryInvestorPositionDetail, AsterPositionDetail>;
using RspQryNoticeEvent = Event<Kind::RspQryNotice, Notice>;
using RspQrySettlementInfoConfirmEvent = Event<Kind::RspQrySettlementInfoConfirm, AsterSettlementConfirm>;
using RspQryInvestorPositionCombineDetailEvent = Event<Kind::RspQryInvestorPositionCombineDetail, InvestorPositionCombineDetail>;
using RspQryCFMMCTradingAccountKeyEvent = Event<Kind::RspQryCFMMCTradingAccountKey, CFMMCTradingAccountKey>;
using RspQryEWarrantOffsetEvent = Event<Kind::RspQryEWarrantOffset, EWarrantOffset>;
using RspQryInvestorProductGroupMarginEvent = Event<Kind::RspQryInvestorProductGroupMargin, InvestorProductGroupMargin>;
using RspQryExchangeMarginRateEvent = Event<Kind::RspQryExchangeMarginRate, ExchangeMarginRate>;
using RspQryExchangeMarginRateAdjustEvent = Event<Kind::RspQryExchangeMarginRateAdjust, ExchangeMarginRateAdjust>;
using RspQryExchangeRateEvent = Event<Kind::RspQryExchangeRate, ExchangeRate>;
using RspQrySecAgentACIDMapEvent = Event<Kind::RspQrySecAgentACIDMap, SecAgentACIDMap>;
using RspQryProductExchRateEvent = Event<Kind::RspQryProductExchRate, ProductExchRate>;
using RspQryProductGroupEvent = Event<Kind::RspQryProductGroup, ProductGroup>;
using RspQryMMInstrumentCommissionRateEvent = Event<Kind::RspQryMMInstrumentCommissionRate, MMInstrumentCommissionRate>;
using RspQryMMOptionInstrCommRateEvent = Event<Kind::RspQryMMOptionInstrCommRate, MMOptionInstrCommRate>;
using RspQryInstrumentOrderCommRateEvent = Event<Kind::RspQryInstrumentOrderCommRate, InstrumentOrderCommRate>;
using RspQrySecAgentTradingAccountEvent = Event<Kind::RspQrySecAgentTradingAccount, AsterAccount>;
using RspQrySecAgentCheckModeEvent = Event<Kind::RspQrySecAgentCheckMode, SecAgentCheckMode>;
using RspQrySecAgentTradeInfoEvent = Event<Kind::RspQrySecAgentTradeInfo, SecAgentTradeInfo>;
using RspQryOptionInstrTradeCostEvent = Event<Kind::RspQryOptionInstrTradeCost, OptionInstrTradeCost>;
using RspQryOptionInstrCommRateEvent = Event<Kind::RspQryOptionInstrCommRate, OptionInstrCommRate>;
using RspQryExecOrderEvent = Event<Kind::RspQryExecOrder, ExecOrder>;
using RspQryForQuoteEvent = Event<Kind::RspQryForQuote, ForQuote>;
using RspQryQuoteEvent = Event<Kind::RspQryQuote, Quote>;
using RspQryOptionSelfCloseEvent = Event<Kind::RspQryOptionSelfClose, OptionSelfClose>;
using RspQryInvestUnitEvent = Event<Kind::RspQryInvestUnit, InvestUnit>;
using RspQryCombInstrumentGuardEvent = Event<Kind::RspQryCombInstrumentGuard, CombInstrumentGuard>;
using RspQryCombActionEvent = Event<Kind::RspQryCombAction, CombAction>;
using RspQryTransferSerialEvent = Event<Kind::RspQryTransferSerial, TransferSerial>;
using RspQryAccountregisterEvent = Event<Kind::RspQryAccountregister, Accountregister>;
using RspErrorEvent = Event<Kind::RspError, Empty>;
using RtnOrderEvent = Event<Kind::RtnOrder, AsterOrder>;
using RtnTradeEvent = Event<Kind::RtnTrade, AsterTrade>;
using ErrRtnOrderInsertEvent = Event<Kind::ErrRtnOrderInsert, AsterOrderRequest>;
using ErrRtnOrderActionEvent = Event<Kind::ErrRtnOrderAction, AsterOrderActionReport>;
using RtnInstrumentStatusEvent = Event<Kind::RtnInstrumentStatus, InstrumentStatus>;
using RtnBulletinEvent = Event<Kind::RtnBulletin, Bulletin>;
using RtnTradingNoticeEvent = Event<Kind::RtnTradingNotice, TradingNoticeInfo>;
using RtnErrorConditionalOrderEvent = Event<Kind::RtnErrorConditionalOrder, ErrorConditionalOrder>;
using RtnExecOrderEvent = Event<Kind::RtnExecOrder, ExecOrder>;
using ErrRtnExecOrderInsertEvent = Event<Kind::ErrRtnExecOrderInsert, InputExecOrder>;
using ErrRtnExecOrderActionEvent = Event<Kind::ErrRtnExecOrderAction, ExecOrderAction>;
using ErrRtnForQuoteInsertEvent = Event<Kind::ErrRtnForQuoteInsert, InputForQuote>;
using RtnQuoteEvent = Event<Kind::RtnQuote, Quote>;
using ErrRtnQuoteInsertEvent = Event<Kind::ErrRtnQuoteInsert, InputQuote>;
using ErrRtnQuoteActionEvent = Event<Kind::ErrRtnQuoteAction, QuoteAction>;
using RtnForQuoteRspEvent = Event<Kind::RtnForQuoteRsp, ForQuoteRsp>;
using RtnCFMMCTradingAccountTokenEvent = Event<Kind::RtnCFMMCTradingAccountToken, CFMMCTradingAccountToken>;
using ErrRtnBatchOrderActionEvent = Event<Kind::ErrRtnBatchOrderAction, BatchOrderAction>;
using RtnOptionSelfCloseEvent = Event<Kind::RtnOptionSelfClose, OptionSelfClose>;
using ErrRtnOptionSelfCloseInsertEvent = Event<Kind::ErrRtnOptionSelfCloseInsert, InputOptionSelfClose>;
using ErrRtnOptionSelfCloseActionEvent = Event<Kind::ErrRtnOptionSelfCloseAction, OptionSelfCloseAction>;
using RtnCombActionEvent = Event<Kind::RtnCombAction, CombAction>;
using ErrRtnCombActionInsertEvent = Event<Kind::ErrRtnCombActionInsert, InputCombAction>;
using RspQryContractBankEvent = Event<Kind::RspQryContractBank, ContractBank>;
using RspQryParkedOrderEvent = Event<Kind::RspQryParkedOrder, ParkedOrder>;
using RspQryParkedOrderActionEvent = Event<Kind::RspQryParkedOrderAction, ParkedOrderAction>;
using RspQryTradingNoticeEvent = Event<Kind::RspQryTradingNotice, TradingNotice>;
using RspQryBrokerTradingParamsEvent = Event<Kind::RspQryBrokerTradingParams, BrokerTradingParams>;
using RspQryBrokerTradingAlgosEvent = Event<Kind::RspQryBrokerTradingAlgos, BrokerTradingAlgos>;
using RspQueryCFMMCTradingAccountTokenEvent = Event<Kind::RspQueryCFMMCTradingAccountToken, QueryCFMMCTradingAccountToken>;
using RtnFromBankToFutureByBankEvent = Event<Kind::RtnFromBankToFutureByBank, RspTransfer>;
using RtnFromFutureToBankByBankEvent = Event<Kind::RtnFromFutureToBankByBank, RspTransfer>;
using RtnRepealFromBankToFutureByBankEvent = Event<Kind::RtnRepealFromBankToFutureByBank, RspRepeal>;
using RtnRepealFromFutureToBankByBankEvent = Event<Kind::RtnRepealFromFutureToBankByBank, RspRepeal>;
using RtnFromBankToFutureByFutureEvent = Event<Kind::RtnFromBankToFutureByFuture, RspTransfer>;
using RtnFromFutureToBankByFutureEvent = Event<Kind::RtnFromFutureToBankByFuture, RspTransfer>;
using RtnRepealFromBankToFutureByFutureManualEvent = Event<Kind::RtnRepealFromBankToFutureByFutureManual, RspRepeal>;
using RtnRepealFromFutureToBankByFutureManualEvent = Event<Kind::RtnRepealFromFutureToBankByFutureManual, RspRepeal>;
using RtnQueryBankBalanceByFutureEvent = Event<Kind::RtnQueryBankBalanceByFuture, NotifyQueryAccount>;
using ErrRtnBankToFutureByFutureEvent = Event<Kind::ErrRtnBankToFutureByFuture, ReqTransfer>;
using ErrRtnFutureToBankByFutureEvent = Event<Kind::ErrRtnFutureToBankByFuture, ReqTransfer>;
using ErrRtnRepealBankToFutureByFutureManualEvent = Event<Kind::ErrRtnRepealBankToFutureByFutureManual, ReqRepeal>;
using ErrRtnRepealFutureToBankByFutureManualEvent = Event<Kind::ErrRtnRepealFutureToBankByFutureManual, ReqRepeal>;
using ErrRtnQueryBankBalanceByFutureEvent = Event<Kind::ErrRtnQueryBankBalanceByFuture, ReqQueryAccount>;
using RtnRepealFromBankToFutureByFutureEvent = Event<Kind::RtnRepealFromBankToFutureByFuture, RspRepeal>;
using RtnRepealFromFutureToBankByFutureEvent = Event<Kind::RtnRepealFromFutureToBankByFuture, RspRepeal>;
using RspFromBankToFutureByFutureEvent = Event<Kind::RspFromBankToFutureByFuture, ReqTransfer>;
using RspFromFutureToBankByFutureEvent = Event<Kind::RspFromFutureToBankByFuture, ReqTransfer>;
using RspQueryBankAccountMoneyByFutureEvent = Event<Kind::RspQueryBankAccountMoneyByFuture, ReqQueryAccount>;
using RtnOpenAccountByBankEvent = Event<Kind::RtnOpenAccountByBank, OpenAccount>;
using RtnCancelAccountByBankEvent = Event<Kind::RtnCancelAccountByBank, CancelAccount>;
using RtnChangeAccountByBankEvent = Event<Kind::RtnChangeAccountByBank, ChangeAccount>;
using RspQryClassifiedInstrumentEvent = Event<Kind::RspQryClassifiedInstrument, Instrument>;
using RspQryCombPromotionParamEvent = Event<Kind::RspQryCombPromotionParam, CombPromotionParam>;
using RspQryRiskSettleInvstPositionEvent = Event<Kind::RspQryRiskSettleInvstPosition, RiskSettleInvstPosition>;
using RspQryRiskSettleProductStatusEvent = Event<Kind::RspQryRiskSettleProductStatus, RiskSettleProductStatus>;
using RspQrySPBMFutureParameterEvent = Event<Kind::RspQrySPBMFutureParameter, SPBMFutureParameter>;
using RspQrySPBMOptionParameterEvent = Event<Kind::RspQrySPBMOptionParameter, SPBMOptionParameter>;
using RspQrySPBMIntraParameterEvent = Event<Kind::RspQrySPBMIntraParameter, SPBMIntraParameter>;
using RspQrySPBMInterParameterEvent = Event<Kind::RspQrySPBMInterParameter, SPBMInterParameter>;
using RspQrySPBMPortfDefinitionEvent = Event<Kind::RspQrySPBMPortfDefinition, SPBMPortfDefinition>;
using RspQrySPBMInvestorPortfDefEvent = Event<Kind::RspQrySPBMInvestorPortfDef, SPBMInvestorPortfDef>;
using RspQryInvestorPortfMarginRatioEvent = Event<Kind::RspQryInvestorPortfMarginRatio, InvestorPortfMarginRatio>;
using RspQryInvestorProdSPBMDetailEvent = Event<Kind::RspQryInvestorProdSPBMDetail, InvestorProdSPBMDetail>;
using RspQryInvestorCommoditySPMMMarginEvent = Event<Kind::RspQryInvestorCommoditySPMMMargin, InvestorCommoditySPMMMargin>;
using RspQryInvestorCommodityGroupSPMMMarginEvent = Event<Kind::RspQryInvestorCommodityGroupSPMMMargin, InvestorCommodityGroupSPMMMargin>;
using RspQrySPMMInstParamEvent = Event<Kind::RspQrySPMMInstParam, SPMMInstParam>;
using RspQrySPMMProductParamEvent = Event<Kind::RspQrySPMMProductParam, SPMMProductParam>;
using RspQrySPBMAddOnInterParameterEvent = Event<Kind::RspQrySPBMAddOnInterParameter, SPBMAddOnInterParameter>;
using RspQryRCAMSCombProductInfoEvent = Event<Kind::RspQryRCAMSCombProductInfo, RCAMSCombProductInfo>;
using RspQryRCAMSInstrParameterEvent = Event<Kind::RspQryRCAMSInstrParameter, RCAMSInstrParameter>;
using RspQryRCAMSIntraParameterEvent = Event<Kind::RspQryRCAMSIntraParameter, RCAMSIntraParameter>;
using RspQryRCAMSInterParameterEvent = Event<Kind::RspQryRCAMSInterParameter, RCAMSInterParameter>;
using RspQryRCAMSShortOptAdjustParamEvent = Event<Kind::RspQryRCAMSShortOptAdjustParam, RCAMSShortOptAdjustParam>;
using RspQryRCAMSInvestorCombPositionEvent = Event<Kind::RspQryRCAMSInvestorCombPosition, RCAMSInvestorCombPosition>;
using RspQryInvestorProdRCAMSMarginEvent = Event<Kind::RspQryInvestorProdRCAMSMargin, InvestorProdRCAMSMargin>;
using RspQryRULEInstrParameterEvent = Event<Kind::RspQryRULEInstrParameter, RULEInstrParameter>;
using RspQryRULEIntraParameterEvent = Event<Kind::RspQryRULEIntraParameter, RULEIntraParameter>;
using RspQryRULEInterParameterEvent = Event<Kind::RspQryRULEInterParameter, RULEInterParameter>;
using RspQryInvestorProdRULEMarginEvent = Event<Kind::RspQryInvestorProdRULEMargin, InvestorProdRULEMargin>;
using RspQryInvestorPortfSettingEvent = Event<Kind::RspQryInvestorPortfSetting, InvestorPortfSetting>;
}
