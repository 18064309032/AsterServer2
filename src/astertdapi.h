#pragma once

#include <cstddef>
#include <string>

#include <ThostFtdcTraderApi.h>

#include "asterbankbalancerequest.h"
#include "asterbanktransferrequest.h"
#include "asterbatchorderaction.h"
#include "astercombinationrequest.h"
#include "astererror.h"
#include "asterexecorderaction.h"
#include "asterexecorderrequest.h"
#include "asterfrontinfo.h"
#include "asterinstrumentquery.h"
#include "asteroptioncostquery.h"
#include "asteroptionselfcloseaction.h"
#include "asteroptionselfcloserequest.h"
#include "asterorderaction.h"
#include "asterorderrequest.h"
#include "asterproduct.h"
#include "asterquoteaction.h"
#include "asterquoterequest.h"
#include "astertdconfig.h"
#include "astertime.h"
#include "asterusersysteminfo.h"

class AsterEventEngine;

/**
 * @brief 封装 CTP 交易请求并接收原生回调。主线程管理会话，SDK 线程仅转换和投递快照。
 * 由事件引擎投递交易接入事件，释放实例不会取消已入队的回报。标准合约编码由交易引擎按原生编码和资料映射。
 */
class AsterTdApi : private CThostFtdcTraderSpi
{
public:
    enum class ClientIdType
    {
        Unknown, ///< 未指定。
        Speculation, ///< 投机。
        Arbitrage, ///< 套利。
        Hedge, ///< 套保。
        MarketMaker ///< 做市商。
    };

public:
    /**
     * @brief 创建尚未启动的交易接口。
     *
     * @param eventEngine 借用的非空事件引擎，须比交易接口存活更久。
     */
    explicit AsterTdApi(AsterEventEngine* eventEngine);

    /** @brief 释放交易接口。 */
    ~AsterTdApi();

public:
    /**
     * @brief 使用默认配置启动单个交易前置。
     * @param address TCP 前置地址。
     * @return 启动结果。
     */
    AsterError init(const AsterCtpAddress& address);

    /**
     * @brief 注册前置、订阅公私有流并启动 SDK。
     * @param config 交易接入配置。
     * @return 启动结果，连接由 SDK 异步建立。
     */
    AsterError init(const AsterTdConfig& config);

    /** @brief 注销 SPI 并释放 SDK 实例。 */
    void release();

    /**
     * @brief 检查交易接口是否已初始化。
     * @return 持有 SDK 实例时为真。
     */
    bool isInitialized() const noexcept;

    /**
     * @brief 获取已启动接口的前置信息。
     * @return 连接后地址有效，登录后流控信息有效。
     */
    AsterFrontInfo frontInfo() const;

    /**
     * @brief 读取交易 SDK 版本。
     * @return SDK 版本字符串。
     */
    static std::string version();

public:
    /**
     * @brief 提交客户端认证请求。
     * @return CTP 同步提交结果。
     */
    AsterError authenticate();

    /**
     * @brief 提交普通登录请求。
     * @param userId 登录账户。
     * @param password 交易密码，仅用于本次提交。
     * @return CTP 同步提交结果。
     */
    AsterError login(const std::string& userId, const std::string& password);

    /**
     * @brief 提交登出请求。
     * @return CTP 同步提交结果。
     */
    AsterError logout();

    /**
     * @brief 提交查询认证方式请求。
     * @return CTP 同步提交结果。
     */
    AsterError queryAuthMethods();

    /**
     * @brief 提交申请图形验证码请求。
     * @return CTP 同步提交结果。
     */
    AsterError requestCaptcha();

    /**
     * @brief 提交申请短信验证码请求。
     * @return CTP 同步提交结果。
     */
    AsterError requestLoginSms();

    /**
     * @brief 提交图形验证码登录请求。
     * @param userId 登录账户。
     * @param password 交易密码，仅用于本次提交。
     * @param captcha 图形验证码。
     * @return CTP 同步提交结果。
     */
    AsterError loginWithCaptcha(const std::string& userId, const std::string& password, const std::string& captcha);

    /**
     * @brief 提交短信验证码登录请求。
     * @param userId 登录账户。
     * @param password 交易密码，仅用于本次提交。
     * @param smsCode 短信验证码。
     * @return CTP 同步提交结果。
     */
    AsterError loginWithSms(const std::string& userId, const std::string& password, const std::string& smsCode);

    /**
     * @brief 提交动态口令登录请求。
     * @param userId 登录账户。
     * @param password 交易密码，仅用于本次提交。
     * @param otp 动态口令。
     * @return CTP 同步提交结果。
     */
    AsterError loginWithOtp(const std::string& userId, const std::string& password, const std::string& otp);

public:
    /**
     * @brief 提交交易密码修改请求。
     * @param oldPassword 原交易密码。
     * @param newPassword 新交易密码。
     * @return CTP 同步提交结果。
     */
    AsterError updatePassword(const std::string& oldPassword, const std::string& newPassword);

    /**
     * @brief 提交资金密码修改请求。
     * @param accountId 资金账号。
     * @param oldPassword 原资金密码。
     * @param newPassword 新资金密码。
     * @param currency 币种，默认 CNY。
     * @return CTP 同步提交结果。
     */
    AsterError updateTradingAccountPassword(const std::string& accountId,
                                            const std::string& oldPassword,
                                            const std::string& newPassword,
                                            const std::string& currency = "CNY");

public:
    /**
     * @brief 获取交易柜台的当前交易日。
     * @return 登录成功后有效的交易日。
     */
    AsterDate tradingDate() const;

    /**
     * @brief 查询投资者。
     * @return CTP 同步提交结果。
     */
    AsterError queryInvestor();

public:
    /**
     * @brief 查询结算单。
     * @param tradingDate 交易日，默认不指定。
     * @param accountId 资金账号，默认不指定。
     * @param currency 币种，默认不指定。
     * @return CTP 同步提交结果。
     */
    AsterError querySettlementInfo(
        const AsterDate& tradingDate = AsterDate(),
        const std::string& accountId = std::string(),
        const std::string& currency = std::string());

    /**
     * @brief 查询结算单确认情况。
     * @param accountId 资金账号，默认不指定。
     * @param currency 币种，默认不指定。
     * @return CTP 同步提交结果。
     */
    AsterError querySettlementConfirmation(
        const std::string& accountId = std::string(),
        const std::string& currency = std::string());

    /**
     * @brief 确认结算单。
     * @param accountId 资金账号，默认不指定。
     * @param currency 币种，默认不指定。
     * @return CTP 同步提交结果。
     */
    AsterError confirmSettlement(
        const std::string& accountId = std::string(),
        const std::string& currency = std::string());

public:
    /**
     * @brief 查询交易所。
     * @param exchangeCode 交易所代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryExchanges(
        const std::string& exchangeCode = std::string());

    /**
     * @brief 查询品种。
     * @param productCode 品种代码。
     * @param exchangeCode 交易所代码。
     * @param productType 品种类型，Unknown 表示不指定。
     * @return CTP 同步提交结果。
     */
    AsterError queryProducts(
        const std::string& productCode = std::string(),
        const std::string& exchangeCode = std::string(),
        AsterProduct::Type productType = AsterProduct::Type::Unknown);

    /**
     * @brief 查询合约。
     * @param instrumentCode CTP 原生合约代码。
     * @param exchangeCode 交易所代码。
     * @param productCode 品种代码。
     * @param exchangeInstrumentCode 交易所合约代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryInstruments(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& productCode = std::string(),
        const std::string& exchangeInstrumentCode = std::string());

    /**
     * @brief 查询分类合约。
     * @param query 合约分类及筛选条件。
     * @return CTP 同步提交结果。
     */
    AsterError queryClassifiedInstruments(
        const AsterInstrumentQuery& query = AsterInstrumentQuery());

    /**
     * @brief 查询深度行情。
     * @param instrumentCode CTP 原生合约代码。
     * @param exchangeCode 交易所代码。
     * @param productType 品种类型，Unknown 表示不指定。
     * @return CTP 同步提交结果。
     */
    AsterError queryDepthMarketData(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        AsterProduct::Type productType = AsterProduct::Type::Unknown);

public:
    /**
     * @brief 查询资金账户。
     * @param accountId 资金账号，默认不指定。
     * @param currency 币种，默认不指定。
     * @param businessType 业务类型，默认不指定。
     * @return CTP 同步提交结果。
     */
    AsterError queryAccounts(
        const std::string& accountId = std::string(),
        const std::string& currency = std::string(),
        Aster::BusinessType businessType = Aster::BusinessType::Unknown);

    /**
     * @brief 查询持仓。
     * @param instrumentCode CTP 原生合约代码，默认不指定。
     * @param exchangeCode 交易所代码，默认不指定。
     * @param investUnitId 投资单元代码，默认不指定。
     * @return CTP 同步提交结果。
     */
    AsterError queryPositions(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询持仓明细。
     * @param instrumentCode CTP 原生合约代码，默认不指定。
     * @param exchangeCode 交易所代码，默认不指定。
     * @param investUnitId 投资单元代码，默认不指定。
     * @return CTP 同步提交结果。
     */
    AsterError queryPositionDetails(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询组合持仓明细。
     * @param combinationCode 组合合约代码，默认不指定。
     * @param exchangeCode 交易所代码，默认不指定。
     * @param investUnitId 投资单元代码，默认不指定。
     * @return CTP 同步提交结果。
     */
    AsterError queryCombinedPositionDetails(
        const std::string& combinationCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string());

public:
    /**
     * @brief 查询投资单元。
     * @param investUnitId 投资单元代码，默认不指定。
     * @return CTP 同步提交结果。
     */
    AsterError queryInvestUnits(
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询交易编码。
     * @param exchangeCode 交易所代码，默认不指定。
     * @param clientId 客户交易编码，默认不指定。
     * @param clientType 交易编码类型，默认不指定。
     * @param investUnitId 投资单元代码，默认不指定。
     * @return CTP 同步提交结果。
     */
    AsterError queryTradingCodes(
        const std::string& exchangeCode = std::string(),
        const std::string& clientId = std::string(),
        ClientIdType clientType = ClientIdType::Unknown,
        const std::string& investUnitId = std::string());

public:
    /**
     * @brief 提交报单。
     * @param request 使用 CTP 原生合约编码的报单参数。
     * @return CTP 同步提交结果。
     */
    AsterError insertOrder(const AsterOrderRequest& request);

    /**
     * @brief 提交撤单或改单。
     * @param action 委托定位信息及操作参数。
     * @return CTP 同步提交结果。
     */
    AsterError orderAction(const AsterOrderAction& action);

    /**
     * @brief 查询最大报单数量。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param direction 买卖方向。
     * @param offsetFlag 开平标志。
     * @param hedgeFlag 投机套保标志，默认投机。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryMaxOrderVolume(
        const std::string& instrumentCode,
        const std::string& exchangeCode,
        Aster::Direction direction,
        Aster::OffsetFlag offsetFlag,
        Aster::HedgeFlag hedgeFlag = Aster::HedgeFlag::Speculation,
        const std::string& investUnitId = std::string());

public:
    /**
     * @brief 查询委托。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param orderSysId 交易所报单编号。
     * @param startTime 委托起始时间。
     * @param endTime 委托截止时间。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryOrders(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& orderSysId = std::string(),
        const AsterTime& startTime = AsterTime(),
        const AsterTime& endTime = AsterTime(),
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询成交。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param tradeId 成交编号。
     * @param startTime 成交起始时间。
     * @param endTime 成交截止时间。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryTrades(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& tradeId = std::string(),
        const AsterTime& startTime = AsterTime(),
        const AsterTime& endTime = AsterTime(),
        const std::string& investUnitId = std::string());

public:
    /**
     * @brief 查询合约保证金率。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param hedgeFlag 投机套保标志，默认投机。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryMarginRates(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        Aster::HedgeFlag hedgeFlag = Aster::HedgeFlag::Speculation,
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询交易所保证金率。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param hedgeFlag 投机套保标志，默认投机。
     * @return CTP 同步提交结果。
     */
    AsterError queryExchangeMarginRates(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        Aster::HedgeFlag hedgeFlag = Aster::HedgeFlag::Speculation);

    /**
     * @brief 查询交易所调整保证金率。
     * @param instrumentCode CTP 原生合约编码。
     * @param hedgeFlag 投机套保标志，默认投机。
     * @return CTP 同步提交结果。
     */
    AsterError queryExchangeMarginRateAdjustments(
        const std::string& instrumentCode = std::string(),
        Aster::HedgeFlag hedgeFlag = Aster::HedgeFlag::Speculation);

public:
    /**
     * @brief 查询合约手续费率。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryCommissionRates(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询报单手续费率。
     * @param instrumentCode CTP 原生合约编码。
     * @return CTP 同步提交结果。
     */
    AsterError queryOrderCommissionRates(
        const std::string& instrumentCode = std::string());

    /**
     * @brief 查询期权合约手续费率。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryOptionCommissionRates(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询做市商合约手续费率。
     * @param instrumentCode CTP 原生合约编码。
     * @return CTP 同步提交结果。
     */
    AsterError queryMarketMakerCommissionRates(
        const std::string& instrumentCode = std::string());

    /**
     * @brief 查询做市商期权合约手续费率。
     * @param instrumentCode CTP 原生合约编码。
     * @return CTP 同步提交结果。
     */
    AsterError queryMarketMakerOptionCommissionRates(
        const std::string& instrumentCode = std::string());

public:
    /**
     * @brief 注册多连接模式的用户终端信息。
     * @param info 终端采集信息及被上报的用户身份。
     * @return CTP 同步提交结果。
     */
    AsterError registerUserSystemInfo(const AsterUserSystemInfo& info);

    /**
     * @brief 上报操作员模式的用户终端信息。
     * @param info 终端采集信息及被上报的用户身份。
     * @return CTP 同步提交结果。
     */
    AsterError submitUserSystemInfo(const AsterUserSystemInfo& info);

public:
    /**
     * @brief 预埋单录入。
     * @param request 业务请求，预埋接口无备注和会话请求计数字段。
     * @return CTP 同步提交结果。
     */
    AsterError insertParkedOrder(const AsterOrderRequest& request);

    /**
     * @brief 录入预埋撤单。
     * @param action 操作目标，预埋接口无备注和会话请求计数字段。
     * @return CTP 同步提交结果。
     */
    AsterError insertParkedOrderAction(const AsterOrderAction& action);

    /**
     * @brief 删除预埋单。
     * @param parkedOrderId 预埋单编号。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError removeParkedOrder(
        const std::string& parkedOrderId,
        const std::string& investUnitId = std::string());

    /**
     * @brief 删除预埋撤单。
     * @param parkedActionId 预埋撤单编号。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError removeParkedOrderAction(
        const std::string& parkedActionId,
        const std::string& investUnitId = std::string());

public:
    /**
     * @brief 执行宣告录入。
     * @param request 业务请求。
     * @return CTP 同步提交结果。
     */
    AsterError insertExecOrder(const AsterExecOrderRequest& request);

    /**
     * @brief 撤销执行宣告。
     * @param action 操作目标。
     * @return CTP 同步提交结果。
     */
    AsterError cancelExecOrder(const AsterExecOrderAction& action);

public:
    /**
     * @brief 询价录入。
     * @param exchangeCode 交易所代码。
     * @param instrumentCode CTP 原生合约编码。
     * @param forQuoteRef 询价引用。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError insertForQuote(
        const std::string& exchangeCode,
        const std::string& instrumentCode,
        const std::string& forQuoteRef,
        const std::string& investUnitId = std::string());

    /**
     * @brief 报价录入。
     * @param request 业务请求。
     * @return CTP 同步提交结果。
     */
    AsterError insertQuote(const AsterQuoteRequest& request);

    /**
     * @brief 撤销报价。
     * @param action 操作目标。
     * @return CTP 同步提交结果。
     */
    AsterError cancelQuote(const AsterQuoteAction& action);

    /**
     * @brief 批量撤单。
     * @param action 操作目标。
     * @return CTP 同步提交结果。
     */
    AsterError cancelOrders(const AsterBatchOrderAction& action);

public:
    /**
     * @brief 期权自对冲录入。
     * @param request 业务请求。
     * @return CTP 同步提交结果。
     */
    AsterError insertOptionSelfClose(const AsterOptionSelfCloseRequest& request);

    /**
     * @brief 撤销期权自对冲。
     * @param action 操作目标。
     * @return CTP 同步提交结果。
     */
    AsterError cancelOptionSelfClose(const AsterOptionSelfCloseAction& action);

    /**
     * @brief 提交组合申请。
     * @param request 业务请求。
     * @return CTP 同步提交结果。
     */
    AsterError insertCombination(const AsterCombinationRequest& request);

public:
    /**
     * @brief 查询交易员报盘机。
     * @param exchangeCode 交易所代码。
     * @param participantId 会员代码。
     * @param traderId 交易员代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryTraderOffers(
        const std::string& exchangeCode = std::string(),
        const std::string& participantId = std::string(),
        const std::string& traderId = std::string());

    /**
     * @brief 查询转账银行。
     * @param bankId 银行代码。
     * @param branchId 分行代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryTransferBanks(
        const std::string& bankId = std::string(),
        const std::string& branchId = std::string());

    /**
     * @brief 查询客户通知。
     * @return CTP 同步提交结果。
     */
    AsterError queryNotices();

    /**
     * @brief 查询保证金监管系统经纪公司资金账户密钥。
     * @return CTP 同步提交结果。
     */
    AsterError queryCfmmcAccountKey();

    /**
     * @brief 查询仓单折抵信息。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryWarrantOffsets(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询投资者品种/跨品种保证金。
     * @param exchangeCode 交易所代码。
     * @param productGroupId 产品组编号。
     * @param hedgeFlag 投机套保标志，默认投机。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryProductGroupMargins(
        const std::string& exchangeCode = std::string(),
        const std::string& productGroupId = std::string(),
        Aster::HedgeFlag hedgeFlag = Aster::HedgeFlag::Speculation,
        const std::string& investUnitId = std::string());

public:
    /**
     * @brief 查询汇率。
     * @param fromCurrency 原币种。
     * @param toCurrency 目标币种。
     * @return CTP 同步提交结果。
     */
    AsterError queryExchangeRates(
        const std::string& fromCurrency,
        const std::string& toCurrency);

    /**
     * @brief 查询二级代理操作员银期权限。
     * @param userId 用户代码。
     * @param accountId 资金账号。
     * @param currency 币种。
     * @return CTP 同步提交结果。
     */
    AsterError queryAgentAccountMappings(
        const std::string& userId = std::string(),
        const std::string& accountId = std::string(),
        const std::string& currency = std::string());

    /**
     * @brief 查询产品报价汇率。
     * @param exchangeCode 交易所代码。
     * @param productCode 品种代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryProductExchangeRates(
        const std::string& exchangeCode = std::string(),
        const std::string& productCode = std::string());

    /**
     * @brief 查询产品组。
     * @param exchangeCode 交易所代码。
     * @param productCode 品种代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryProductGroups(
        const std::string& exchangeCode = std::string(),
        const std::string& productCode = std::string());

public:
    /**
     * @brief 查询二级代理商资金账户。
     * @param accountId 资金账号。
     * @param currency 币种。
     * @param businessType 业务类型。
     * @return CTP 同步提交结果。
     */
    AsterError queryAgentAccounts(
        const std::string& accountId = std::string(),
        const std::string& currency = std::string(),
        Aster::BusinessType businessType = Aster::BusinessType::Unknown);

    /**
     * @brief 查询二级代理商资金校验模式。
     * @return CTP 同步提交结果。
     */
    AsterError queryAgentCheckModes();

    /**
     * @brief 查询二级代理商信息。
     * @param agentId 代理商代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryAgentTradeInfo(const std::string& agentId = std::string());

public:
    /**
     * @brief 查询期权交易成本。
     * @param query 期权成本参数。
     * @return CTP 同步提交结果。
     */
    AsterError queryOptionTradeCosts(const AsterOptionCostQuery& query);

    /**
     * @brief 查询执行宣告。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param execOrderSysId 执行宣告系统编号。
     * @param startTime 起始时间。
     * @param endTime 截止时间。
     * @return CTP 同步提交结果。
     */
    AsterError queryExecOrders(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& execOrderSysId = std::string(),
        const AsterTime& startTime = AsterTime(),
        const AsterTime& endTime = AsterTime());

    /**
     * @brief 查询询价。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param investUnitId 投资单元代码。
     * @param startTime 起始时间。
     * @param endTime 截止时间。
     * @return CTP 同步提交结果。
     */
    AsterError queryForQuotes(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string(),
        const AsterTime& startTime = AsterTime(),
        const AsterTime& endTime = AsterTime());

    /**
     * @brief 查询报价。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param quoteSysId 报价系统编号。
     * @param investUnitId 投资单元代码。
     * @param startTime 起始时间。
     * @param endTime 截止时间。
     * @return CTP 同步提交结果。
     */
    AsterError queryQuotes(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& quoteSysId = std::string(),
        const std::string& investUnitId = std::string(),
        const AsterTime& startTime = AsterTime(),
        const AsterTime& endTime = AsterTime());

    /**
     * @brief 查询期权自对冲。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param selfCloseSysId 自对冲系统编号。
     * @param startTime 起始时间。
     * @param endTime 截止时间。
     * @return CTP 同步提交结果。
     */
    AsterError queryOptionSelfCloses(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& selfCloseSysId = std::string(),
        const AsterTime& startTime = AsterTime(),
        const AsterTime& endTime = AsterTime());

public:
    /**
     * @brief 查询组合合约安全系数。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryCombinationGuards(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string());

    /**
     * @brief 查询申请组合。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryCombinations(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string());

public:
    /**
     * @brief 查询转账流水。
     * @param accountId 资金账号。
     * @param bankId 银行代码。
     * @param currency 币种。
     * @return CTP 同步提交结果。
     */
    AsterError queryTransferRecords(
        const std::string& accountId = std::string(),
        const std::string& bankId = std::string(),
        const std::string& currency = std::string());

    /**
     * @brief 查询银期签约关系。
     * @param accountId 资金账号。
     * @param bankId 银行代码。
     * @param branchId 分行代码。
     * @param currency 币种。
     * @return CTP 同步提交结果。
     */
    AsterError queryBankRegistrations(
        const std::string& accountId = std::string(),
        const std::string& bankId = std::string(),
        const std::string& branchId = std::string(),
        const std::string& currency = std::string());

    /**
     * @brief 查询签约银行。
     * @param bankId 银行代码。
     * @param branchId 分行代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryContractBanks(
        const std::string& bankId = std::string(),
        const std::string& branchId = std::string());

public:
    /**
     * @brief 查询预埋单。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryParkedOrders(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询预埋撤单。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryParkedOrderActions(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& investUnitId = std::string());

    /**
     * @brief 查询交易通知。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryTradingNotices(const std::string& investUnitId = std::string());

public:
    /**
     * @brief 查询经纪公司交易参数。
     * @param accountId 资金账号。
     * @param currency 币种。
     * @return CTP 同步提交结果。
     */
    AsterError queryBrokerTradingParams(
        const std::string& accountId = std::string(),
        const std::string& currency = std::string());

    /**
     * @brief 查询经纪公司交易算法。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryBrokerTradingAlgos(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string());

    /**
     * @brief 查询监控中心用户令牌。
     * @param investUnitId 投资单元代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryCfmmcAccountToken(const std::string& investUnitId = std::string());

public:
    /**
     * @brief 发起银行转期货。
     * @param request 业务请求。
     * @return CTP 同步提交结果。
     */
    AsterError transferBankToFuture(const AsterBankTransferRequest& request);

    /**
     * @brief 发起期货转银行。
     * @param request 业务请求。
     * @return CTP 同步提交结果。
     */
    AsterError transferFutureToBank(const AsterBankTransferRequest& request);

    /**
     * @brief 查询银行余额。
     * @param request 业务请求。
     * @return CTP 同步提交结果。
     */
    AsterError queryBankBalance(const AsterBankBalanceRequest& request);

public:
    /**
     * @brief 查询组合优惠比例。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryCombinationDiscounts(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string());

    /**
     * @brief 投资者风险结算持仓查询。
     * @param instrumentCode CTP 原生合约编码。
     * @return CTP 同步提交结果。
     */
    AsterError queryRiskSettlementPositions(const std::string& instrumentCode = std::string());

    /**
     * @brief 风险结算产品查询。
     * @param productCode 品种代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryRiskSettlementProductStatus(const std::string& productCode = std::string());

public:
    /**
     * @brief SPBM期货合约参数查询。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param productFamilyCode 产品系列代码。
     * @return CTP 同步提交结果。
     */
    AsterError querySpbmFutureParameters(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& productFamilyCode = std::string());

    /**
     * @brief SPBM期权合约参数查询。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @param productFamilyCode 产品系列代码。
     * @return CTP 同步提交结果。
     */
    AsterError querySpbmOptionParameters(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string(),
        const std::string& productFamilyCode = std::string());

    /**
     * @brief SPBM品种内对锁仓折扣参数查询。
     * @param exchangeCode 交易所代码。
     * @param productFamilyCode 产品系列代码。
     * @return CTP 同步提交结果。
     */
    AsterError querySpbmIntraParameters(
        const std::string& exchangeCode = std::string(),
        const std::string& productFamilyCode = std::string());

    /**
     * @brief SPBM跨品种抵扣参数查询。
     * @param exchangeCode 交易所代码。
     * @param firstFamilyCode 第一产品系列代码。
     * @param secondFamilyCode 第二产品系列代码。
     * @return CTP 同步提交结果。
     */
    AsterError querySpbmInterParameters(
        const std::string& exchangeCode = std::string(),
        const std::string& firstFamilyCode = std::string(),
        const std::string& secondFamilyCode = std::string());

    /**
     * @brief SPBM组合保证金套餐查询。
     * @param exchangeCode 交易所代码。
     * @param portfolioDefinitionId 投资组合定义编号。
     * @param productFamilyCode 产品系列代码。
     * @return CTP 同步提交结果。
     */
    AsterError querySpbmPortfolioDefinitions(
        const std::string& exchangeCode = std::string(),
        int portfolioDefinitionId = 0,
        const std::string& productFamilyCode = std::string());

    /**
     * @brief 投资者SPBM套餐选择查询。
     * @param exchangeCode 交易所代码。
     * @return CTP 同步提交结果。
     */
    AsterError querySpbmInvestorPortfolios(const std::string& exchangeCode = std::string());

    /**
     * @brief 投资者新型组合保证金系数查询。
     * @param exchangeCode 交易所代码。
     * @param productGroupId 产品组编号。
     * @return CTP 同步提交结果。
     */
    AsterError queryInvestorPortfolioMarginRatios(
        const std::string& exchangeCode = std::string(),
        const std::string& productGroupId = std::string());

    /**
     * @brief 投资者产品SPBM明细查询。
     * @param exchangeCode 交易所代码。
     * @param productFamilyCode 产品系列代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryInvestorProductSpbmDetails(
        const std::string& exchangeCode = std::string(),
        const std::string& productFamilyCode = std::string());

public:
    /**
     * @brief 投资者商品组SPMM记录查询。
     * @param commodityId 商品编号。
     * @return CTP 同步提交结果。
     */
    AsterError queryInvestorCommoditySpmmMargins(const std::string& commodityId = std::string());

    /**
     * @brief 投资者商品群SPMM记录查询。
     * @param commodityGroupId 商品群编号。
     * @return CTP 同步提交结果。
     */
    AsterError queryInvestorCommodityGroupSpmmMargins(const std::string& commodityGroupId = std::string());

    /**
     * @brief SPMM合约参数查询。
     * @param instrumentCode CTP 原生合约编码。
     * @return CTP 同步提交结果。
     */
    AsterError querySpmmInstrumentParameters(const std::string& instrumentCode = std::string());

    /**
     * @brief SPMM产品参数查询。
     * @param productCode 品种代码。
     * @return CTP 同步提交结果。
     */
    AsterError querySpmmProductParameters(const std::string& productCode = std::string());

    /**
     * @brief SPBM附加跨品种抵扣参数查询。
     * @param exchangeCode 交易所代码。
     * @param firstFamilyCode 第一产品系列代码。
     * @param secondFamilyCode 第二产品系列代码。
     * @return CTP 同步提交结果。
     */
    AsterError querySpbmAdditionalInterParameters(
        const std::string& exchangeCode = std::string(),
        const std::string& firstFamilyCode = std::string(),
        const std::string& secondFamilyCode = std::string());

public:
    /**
     * @brief RCAMS产品组合信息查询。
     * @param productCode 品种代码。
     * @param combinationProductCode 组合产品编码。
     * @param productGroupId 产品组编号。
     * @return CTP 同步提交结果。
     */
    AsterError queryRcamsCombinationProducts(
        const std::string& productCode = std::string(),
        const std::string& combinationProductCode = std::string(),
        const std::string& productGroupId = std::string());

    /**
     * @brief RCAMS同合约风险对冲参数查询。
     * @param productCode 品种代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryRcamsInstrumentParameters(const std::string& productCode = std::string());

    /**
     * @brief RCAMS品种内风险对冲参数查询。
     * @param combinationProductCode 组合产品编码。
     * @return CTP 同步提交结果。
     */
    AsterError queryRcamsIntraParameters(const std::string& combinationProductCode = std::string());

    /**
     * @brief RCAMS跨品种风险折抵参数查询。
     * @param productGroupId 产品组编号。
     * @param firstCombinationProduct 第一组合产品。
     * @param secondCombinationProduct 第二组合产品。
     * @return CTP 同步提交结果。
     */
    AsterError queryRcamsInterParameters(
        const std::string& productGroupId = std::string(),
        const std::string& firstCombinationProduct = std::string(),
        const std::string& secondCombinationProduct = std::string());

    /**
     * @brief RCAMS空头期权风险调整参数查询。
     * @param combinationProductCode 组合产品编码。
     * @return CTP 同步提交结果。
     */
    AsterError queryRcamsShortOptionAdjustments(const std::string& combinationProductCode = std::string());

    /**
     * @brief RCAMS策略组合持仓查询。
     * @param instrumentCode CTP 原生合约编码。
     * @param combinationCode 组合合约编码。
     * @return CTP 同步提交结果。
     */
    AsterError queryRcamsInvestorCombinationPositions(
        const std::string& instrumentCode = std::string(),
        const std::string& combinationCode = std::string());

    /**
     * @brief 投资者品种RCAMS保证金查询。
     * @param combinationProductCode 组合产品编码。
     * @param productGroupId 产品组编号。
     * @return CTP 同步提交结果。
     */
    AsterError queryInvestorProductRcamsMargins(
        const std::string& combinationProductCode = std::string(),
        const std::string& productGroupId = std::string());

public:
    /**
     * @brief RULE合约保证金参数查询。
     * @param instrumentCode CTP 原生合约编码。
     * @param exchangeCode 交易所代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryRuleInstrumentParameters(
        const std::string& instrumentCode = std::string(),
        const std::string& exchangeCode = std::string());

    /**
     * @brief RULE品种内对锁仓折扣参数查询。
     * @param exchangeCode 交易所代码。
     * @param productFamilyCode 产品系列代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryRuleIntraParameters(
        const std::string& exchangeCode = std::string(),
        const std::string& productFamilyCode = std::string());

    /**
     * @brief RULE跨品种抵扣参数查询。
     * @param exchangeCode 交易所代码。
     * @param firstFamilyCode 第一产品系列代码。
     * @param secondFamilyCode 第二产品系列代码。
     * @param commodityGroupId 商品群编号。
     * @return CTP 同步提交结果。
     */
    AsterError queryRuleInterParameters(
        const std::string& exchangeCode = std::string(),
        const std::string& firstFamilyCode = std::string(),
        const std::string& secondFamilyCode = std::string(),
        int commodityGroupId = 0);

    /**
     * @brief 投资者产品RULE保证金查询。
     * @param exchangeCode 交易所代码。
     * @param productFamilyCode 产品系列代码。
     * @param commodityGroupId 商品群编号。
     * @return CTP 同步提交结果。
     */
    AsterError queryInvestorProductRuleMargins(
        const std::string& exchangeCode = std::string(),
        const std::string& productFamilyCode = std::string(),
        int commodityGroupId = 0);

    /**
     * @brief 查询投资者组合保证金设置。
     * @param exchangeCode 交易所代码。
     * @return CTP 同步提交结果。
     */
    AsterError queryInvestorPortfolioSettings(const std::string& exchangeCode = std::string());

protected:
    /**
     * @brief 发布前置连接。
     */
    void OnFrontConnected() override;

    /**
     * @brief 发布前置断开。
     *
     * @param reason 断线原因码。
     */
    void OnFrontDisconnected(int reason) override;

    /**
     * @brief 发布心跳告警。
     *
     * @param seconds 距上次接收报文的秒数。
     */
    void OnHeartBeatWarning(int seconds) override;

    /**
     * @brief 发布客户端认证响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspAuthenticate(
        CThostFtdcRspAuthenticateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布登录会话。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspUserLogin(
        CThostFtdcRspUserLoginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布登出响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspUserLogout(
        CThostFtdcUserLogoutField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布通用错误。
     *
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspError(CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布结算确认响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspSettlementInfoConfirm(
        CThostFtdcSettlementInfoConfirmField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布结算单原始片段。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySettlementInfo(
        CThostFtdcSettlementInfoField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布结算确认查询结果。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySettlementInfoConfirm(
        CThostFtdcSettlementInfoConfirmField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布委托查询结果。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryOrder(CThostFtdcOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布成交查询结果。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryTrade(CThostFtdcTradeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布持仓查询结果。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorPosition(
        CThostFtdcInvestorPositionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布资金查询结果。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryTradingAccount(
        CThostFtdcTradingAccountField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布持仓明细查询结果。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorPositionDetail(
        CThostFtdcInvestorPositionDetailField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布报单请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspOrderInsert(
        CThostFtdcInputOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布撤改单请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspOrderAction(
        CThostFtdcInputOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 发布委托状态通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnOrder(CThostFtdcOrderField* record) override;

    /**
     * @brief 发布成交通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnTrade(CThostFtdcTradeField* record) override;

    /**
     * @brief 发布报单异步错误。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnOrderInsert(CThostFtdcInputOrderField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 发布撤改单异步错误。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnOrderAction(CThostFtdcOrderActionField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 用户口令更新请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspUserPasswordUpdate(
        CThostFtdcUserPasswordUpdateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 资金账户口令更新请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspTradingAccountPasswordUpdate(
        CThostFtdcTradingAccountPasswordUpdateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 查询用户当前支持的认证模式的回复。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspUserAuthMethod(
        CThostFtdcRspUserAuthMethodField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 获取图形验证码请求的回复。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspGenUserCaptcha(
        CThostFtdcRspGenUserCaptchaField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 获取短信验证码请求的回复。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspGenUserText(
        CThostFtdcRspGenUserTextField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 预埋单录入请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspParkedOrderInsert(
        CThostFtdcParkedOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 预埋撤单录入请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspParkedOrderAction(
        CThostFtdcParkedOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 查询最大报单数量响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryMaxOrderVolume(
        CThostFtdcQryMaxOrderVolumeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 删除预埋单响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspRemoveParkedOrder(
        CThostFtdcRemoveParkedOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 删除预埋撤单响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspRemoveParkedOrderAction(
        CThostFtdcRemoveParkedOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 执行宣告录入请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspExecOrderInsert(
        CThostFtdcInputExecOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 执行宣告操作请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspExecOrderAction(
        CThostFtdcInputExecOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 询价录入请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspForQuoteInsert(
        CThostFtdcInputForQuoteField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 报价录入请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQuoteInsert(
        CThostFtdcInputQuoteField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 报价操作请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQuoteAction(
        CThostFtdcInputQuoteActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 批量报单操作请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspBatchOrderAction(
        CThostFtdcInputBatchOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 期权自对冲录入请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspOptionSelfCloseInsert(
        CThostFtdcInputOptionSelfCloseField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 期权自对冲操作请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspOptionSelfCloseAction(
        CThostFtdcInputOptionSelfCloseActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 申请组合录入请求响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspCombActionInsert(
        CThostFtdcInputCombActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询投资者响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestor(
        CThostFtdcInvestorField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询交易编码响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryTradingCode(
        CThostFtdcTradingCodeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询合约保证金率响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInstrumentMarginRate(
        CThostFtdcInstrumentMarginRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询合约手续费率响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInstrumentCommissionRate(
        CThostFtdcInstrumentCommissionRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询交易所响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryExchange(
        CThostFtdcExchangeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询产品响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryProduct(
        CThostFtdcProductField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询合约响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInstrument(
        CThostFtdcInstrumentField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询行情响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryDepthMarketData(
        CThostFtdcDepthMarketDataField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询交易员报盘机响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryTraderOffer(
        CThostFtdcTraderOfferField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询转帐银行响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryTransferBank(
        CThostFtdcTransferBankField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询客户通知响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryNotice(
        CThostFtdcNoticeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询投资者持仓明细响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorPositionCombineDetail(
        CThostFtdcInvestorPositionCombineDetailField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 查询保证金监管系统经纪公司资金账户密钥响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryCFMMCTradingAccountKey(
        CThostFtdcCFMMCTradingAccountKeyField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询仓单折抵信息响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryEWarrantOffset(
        CThostFtdcEWarrantOffsetField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询投资者品种/跨品种保证金响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorProductGroupMargin(
        CThostFtdcInvestorProductGroupMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询交易所保证金率响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryExchangeMarginRate(
        CThostFtdcExchangeMarginRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询交易所调整保证金率响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryExchangeMarginRateAdjust(
        CThostFtdcExchangeMarginRateAdjustField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询汇率响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryExchangeRate(
        CThostFtdcExchangeRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询二级代理操作员银期权限响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySecAgentACIDMap(
        CThostFtdcSecAgentACIDMapField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询产品报价汇率。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryProductExchRate(
        CThostFtdcProductExchRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询产品组。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryProductGroup(
        CThostFtdcProductGroupField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询做市商合约手续费率响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryMMInstrumentCommissionRate(
        CThostFtdcMMInstrumentCommissionRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询做市商期权合约手续费响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryMMOptionInstrCommRate(
        CThostFtdcMMOptionInstrCommRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询报单手续费响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInstrumentOrderCommRate(
        CThostFtdcInstrumentOrderCommRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询资金账户响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySecAgentTradingAccount(
        CThostFtdcTradingAccountField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询二级代理商资金校验模式响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySecAgentCheckMode(
        CThostFtdcSecAgentCheckModeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询二级代理商信息响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySecAgentTradeInfo(
        CThostFtdcSecAgentTradeInfoField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询期权交易成本响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryOptionInstrTradeCost(
        CThostFtdcOptionInstrTradeCostField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询期权合约手续费响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryOptionInstrCommRate(
        CThostFtdcOptionInstrCommRateField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询执行宣告响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryExecOrder(
        CThostFtdcExecOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询询价响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryForQuote(
        CThostFtdcForQuoteField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询报价响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryQuote(
        CThostFtdcQuoteField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询期权自对冲响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryOptionSelfClose(
        CThostFtdcOptionSelfCloseField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询投资单元响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestUnit(
        CThostFtdcInvestUnitField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询组合合约安全系数响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryCombInstrumentGuard(
        CThostFtdcCombInstrumentGuardField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询申请组合响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryCombAction(
        CThostFtdcCombActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询转帐流水响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryTransferSerial(
        CThostFtdcTransferSerialField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询银期签约关系响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryAccountregister(
        CThostFtdcAccountregisterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 合约交易状态通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnInstrumentStatus(CThostFtdcInstrumentStatusField* record) override;

    /**
     * @brief 交易所公告通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnBulletin(CThostFtdcBulletinField* record) override;

    /**
     * @brief 交易通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnTradingNotice(CThostFtdcTradingNoticeInfoField* record) override;

    /**
     * @brief 提示条件单校验错误。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnErrorConditionalOrder(CThostFtdcErrorConditionalOrderField* record) override;

    /**
     * @brief 执行宣告通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnExecOrder(CThostFtdcExecOrderField* record) override;

    /**
     * @brief 执行宣告录入错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnExecOrderInsert(CThostFtdcInputExecOrderField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 执行宣告操作错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnExecOrderAction(CThostFtdcExecOrderActionField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 询价录入错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnForQuoteInsert(CThostFtdcInputForQuoteField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 报价通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnQuote(CThostFtdcQuoteField* record) override;

    /**
     * @brief 报价录入错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnQuoteInsert(CThostFtdcInputQuoteField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 报价操作错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnQuoteAction(CThostFtdcQuoteActionField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 询价通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnForQuoteRsp(CThostFtdcForQuoteRspField* record) override;

    /**
     * @brief 保证金监控中心用户令牌。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnCFMMCTradingAccountToken(CThostFtdcCFMMCTradingAccountTokenField* record) override;

    /**
     * @brief 批量报单操作错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnBatchOrderAction(CThostFtdcBatchOrderActionField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 期权自对冲通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnOptionSelfClose(CThostFtdcOptionSelfCloseField* record) override;

    /**
     * @brief 期权自对冲录入错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnOptionSelfCloseInsert(
        CThostFtdcInputOptionSelfCloseField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 期权自对冲操作错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnOptionSelfCloseAction(
        CThostFtdcOptionSelfCloseActionField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 申请组合通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnCombAction(CThostFtdcCombActionField* record) override;

    /**
     * @brief 申请组合录入错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnCombActionInsert(CThostFtdcInputCombActionField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 请求查询签约银行响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryContractBank(
        CThostFtdcContractBankField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询预埋单响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryParkedOrder(
        CThostFtdcParkedOrderField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询预埋撤单响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryParkedOrderAction(
        CThostFtdcParkedOrderActionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询交易通知响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryTradingNotice(
        CThostFtdcTradingNoticeField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询经纪公司交易参数响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryBrokerTradingParams(
        CThostFtdcBrokerTradingParamsField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询经纪公司交易算法响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryBrokerTradingAlgos(
        CThostFtdcBrokerTradingAlgosField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求查询监控中心用户令牌。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQueryCFMMCTradingAccountToken(
        CThostFtdcQueryCFMMCTradingAccountTokenField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 银行发起银行资金转期货通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnFromBankToFutureByBank(CThostFtdcRspTransferField* record) override;

    /**
     * @brief 银行发起期货资金转银行通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnFromFutureToBankByBank(CThostFtdcRspTransferField* record) override;

    /**
     * @brief 银行发起冲正银行转期货通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnRepealFromBankToFutureByBank(CThostFtdcRspRepealField* record) override;

    /**
     * @brief 银行发起冲正期货转银行通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnRepealFromFutureToBankByBank(CThostFtdcRspRepealField* record) override;

    /**
     * @brief 期货发起银行资金转期货通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnFromBankToFutureByFuture(CThostFtdcRspTransferField* record) override;

    /**
     * @brief 期货发起期货资金转银行通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnFromFutureToBankByFuture(CThostFtdcRspTransferField* record) override;

    /**
     * @brief 系统运行时期货端手工发起冲正银行转期货请求，银行处理完毕后报盘发回的通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnRepealFromBankToFutureByFutureManual(CThostFtdcRspRepealField* record) override;

    /**
     * @brief 系统运行时期货端手工发起冲正期货转银行请求，银行处理完毕后报盘发回的通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnRepealFromFutureToBankByFutureManual(CThostFtdcRspRepealField* record) override;

    /**
     * @brief 期货发起查询银行余额通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnQueryBankBalanceByFuture(CThostFtdcNotifyQueryAccountField* record) override;

    /**
     * @brief 期货发起银行资金转期货错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnBankToFutureByFuture(CThostFtdcReqTransferField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 期货发起期货资金转银行错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnFutureToBankByFuture(CThostFtdcReqTransferField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 系统运行时期货端手工发起冲正银行转期货错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnRepealBankToFutureByFutureManual(
        CThostFtdcReqRepealField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 系统运行时期货端手工发起冲正期货转银行错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnRepealFutureToBankByFutureManual(
        CThostFtdcReqRepealField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 期货发起查询银行余额错误回报。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     */
    void OnErrRtnQueryBankBalanceByFuture(
        CThostFtdcReqQueryAccountField* record, CThostFtdcRspInfoField* info) override;

    /**
     * @brief 期货发起冲正银行转期货请求，银行处理完毕后报盘发回的通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnRepealFromBankToFutureByFuture(CThostFtdcRspRepealField* record) override;

    /**
     * @brief 期货发起冲正期货转银行请求，银行处理完毕后报盘发回的通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnRepealFromFutureToBankByFuture(CThostFtdcRspRepealField* record) override;

    /**
     * @brief 期货发起银行资金转期货应答。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspFromBankToFutureByFuture(
        CThostFtdcReqTransferField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 期货发起期货资金转银行应答。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspFromFutureToBankByFuture(
        CThostFtdcReqTransferField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 期货发起查询银行余额应答。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQueryBankAccountMoneyByFuture(
        CThostFtdcReqQueryAccountField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 银行发起银期开户通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnOpenAccountByBank(CThostFtdcOpenAccountField* record) override;

    /**
     * @brief 银行发起银期销户通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnCancelAccountByBank(CThostFtdcCancelAccountField* record) override;

    /**
     * @brief 银行发起变更银行账号通知。
     *
     * @param record 柜台记录，仅在回调期间借用。
     */
    void OnRtnChangeAccountByBank(CThostFtdcChangeAccountField* record) override;

    /**
     * @brief 请求查询分类合约响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryClassifiedInstrument(
        CThostFtdcInstrumentField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 请求组合优惠比例响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryCombPromotionParam(
        CThostFtdcCombPromotionParamField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投资者风险结算持仓查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRiskSettleInvstPosition(
        CThostFtdcRiskSettleInvstPositionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 风险结算产品查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRiskSettleProductStatus(
        CThostFtdcRiskSettleProductStatusField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief SPBM期货合约参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySPBMFutureParameter(
        CThostFtdcSPBMFutureParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief SPBM期权合约参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySPBMOptionParameter(
        CThostFtdcSPBMOptionParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief SPBM品种内对锁仓折扣参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySPBMIntraParameter(
        CThostFtdcSPBMIntraParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief SPBM跨品种抵扣参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySPBMInterParameter(
        CThostFtdcSPBMInterParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief SPBM组合保证金套餐查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySPBMPortfDefinition(
        CThostFtdcSPBMPortfDefinitionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投资者SPBM套餐选择查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySPBMInvestorPortfDef(
        CThostFtdcSPBMInvestorPortfDefField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投资者新型组合保证金系数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorPortfMarginRatio(
        CThostFtdcInvestorPortfMarginRatioField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投资者产品SPBM明细查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorProdSPBMDetail(
        CThostFtdcInvestorProdSPBMDetailField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投资者商品组SPMM记录查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorCommoditySPMMMargin(
        CThostFtdcInvestorCommoditySPMMMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投资者商品群SPMM记录查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorCommodityGroupSPMMMargin(
        CThostFtdcInvestorCommodityGroupSPMMMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief SPMM合约参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySPMMInstParam(
        CThostFtdcSPMMInstParamField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief SPMM产品参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySPMMProductParam(
        CThostFtdcSPMMProductParamField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief SPBM附加跨品种抵扣参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQrySPBMAddOnInterParameter(
        CThostFtdcSPBMAddOnInterParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief RCAMS产品组合信息查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRCAMSCombProductInfo(
        CThostFtdcRCAMSCombProductInfoField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief RCAMS同合约风险对冲参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRCAMSInstrParameter(
        CThostFtdcRCAMSInstrParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief RCAMS品种内风险对冲参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRCAMSIntraParameter(
        CThostFtdcRCAMSIntraParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief RCAMS跨品种风险折抵参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRCAMSInterParameter(
        CThostFtdcRCAMSInterParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief RCAMS空头期权风险调整参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRCAMSShortOptAdjustParam(
        CThostFtdcRCAMSShortOptAdjustParamField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief RCAMS策略组合持仓查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRCAMSInvestorCombPosition(
        CThostFtdcRCAMSInvestorCombPositionField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投资者品种RCAMS保证金查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorProdRCAMSMargin(
        CThostFtdcInvestorProdRCAMSMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief RULE合约保证金参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRULEInstrParameter(
        CThostFtdcRULEInstrParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief RULE品种内对锁仓折扣参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRULEIntraParameter(
        CThostFtdcRULEIntraParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief RULE跨品种抵扣参数查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryRULEInterParameter(
        CThostFtdcRULEInterParameterField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投资者产品RULE保证金查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorProdRULEMargin(
        CThostFtdcInvestorProdRULEMarginField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

    /**
     * @brief 投资者投资者新组保设置查询响应。
     *
     * @param record 柜台记录，仅在回调期间借用。
     * @param info 柜台错误信息，可为空。
     * @param requestId CTP 请求编号。
     * @param isLast 是否最后一条响应。
     */
    void OnRspQryInvestorPortfSetting(
        CThostFtdcInvestorPortfSettingField* record, CThostFtdcRspInfoField* info, int requestId, bool isLast) override;

private:
    /**
     * @brief 按固定数组边界复制柜台字段，保留前导空格和原始字节。
     *
     * @param source 原生字符数组。
     *
     * @return 首个空字符前的字节，未终止时最多复制 N 字节。
     */
    template<std::size_t N>
    static std::string field(const char (&source)[N]);

    /**
     * @brief 将柜台中文描述从 GBK 转为 UTF-8。
     *
     * @param source 原生描述字段。
     *
     * @return 空输入返回空串，解码失败返回空串。
     */
    template<std::size_t N>
    static std::string decode(const char (&source)[N]);

    /**
     * @brief 提取柜台响应错误，不保留原生指针。
     *
     * @param info 可为空的错误信息。
     *
     * @return 无错误信息或错误码为零时返回成功。
     */
    static AsterError responseError(const CThostFtdcRspInfoField* info);

    /**
     * @brief 统一处理 CTP 浮点无效值。
     *
     * @param value 柜台数值。
     *
     * @return 非有限数及最大值哨兵转为 NaN。
     */
    static double number(double value);

private:
    AsterTdApi(const AsterTdApi&) = delete;
    AsterTdApi& operator=(const AsterTdApi&) = delete;

private:
    AsterEventEngine* m_eventEngine; ///< 借用的主循环调度器。
    CThostFtdcTraderApi* m_api; ///< 由 Release 释放的交易实例。
    AsterTdConfig m_config; ///< 当前接入配置及最近一次提交成功的登录账户。
    int m_requestId; ///< 本实例的请求编号。
};
