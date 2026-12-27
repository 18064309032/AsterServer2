#pragma once

#include <string>

#include "asterbanktransferrequest.h"
#include "asterdate.h"
#include "astererror.h"
#include "astertime.h"
#include "astertypedef.h"

/**
 * @brief 银期转账流水、转账及冲正回报，仅保存业务标识与金额，不保存银行账号和凭据。
 */
class AsterBankTransfer
{
public:
    enum class Kind
    {
        Unknown, ///< 未指定。
        Serial, ///< 流水查询。
        Transfer, ///< 转账。
        Repeal ///< 冲正。
    };

    enum class Availability
    {
        Unknown, ///< 未指定。
        Unconfirmed, ///< 未确认。
        Valid, ///< 有效。
        Repealed ///< 已冲正。
    };

    enum class Status
    {
        Unknown, ///< 未指定。
        Normal, ///< 正常。
        Repealed ///< 已被冲正。
    };

    enum class RepealStatus
    {
        Unknown, ///< 未指定。
        NotRequired, ///< 无需冲正。
        Pending, ///< 待冲正。
        Completed ///< 已冲正。
    };

public:
    /**
     * @brief 创建空记录。
     */
    AsterBankTransfer();

public:
    /**
     * @brief 获取记录类型。
     *
     * @return 记录类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 设置记录类型。
     *
     * @param kind 记录类型。
     */
    void setKind(Kind kind) noexcept;

    /**
     * @brief 获取业务功能码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& tradeCode() const noexcept;

    /**
     * @brief 复制业务功能码。
     *
     * @param tradeCode 业务功能码。
     */
    void setTradeCode(const std::string& tradeCode);

    /**
     * @brief 获取发起方日期。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterDate& tradeDate() const noexcept;

    /**
     * @brief 复制发起方日期。
     *
     * @param tradeDate 发起方日期。
     */
    void setTradeDate(const AsterDate& tradeDate) noexcept;

    /**
     * @brief 获取交易时间。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterTime& tradeTime() const noexcept;

    /**
     * @brief 复制交易时间。
     *
     * @param tradeTime 交易时间。
     */
    void setTradeTime(const AsterTime& tradeTime) noexcept;

    /**
     * @brief 获取交易日。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterDate& tradingDate() const noexcept;

    /**
     * @brief 复制交易日。
     *
     * @param tradingDate 交易日。
     */
    void setTradingDate(const AsterDate& tradingDate) noexcept;

    /**
     * @brief 获取银行代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& bankId() const noexcept;

    /**
     * @brief 复制银行代码。
     *
     * @param bankId 银行代码。
     */
    void setBankId(const std::string& bankId);

    /**
     * @brief 获取银行分支代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& bankBranchId() const noexcept;

    /**
     * @brief 复制银行分支代码。
     *
     * @param bankBranchId 银行分支代码。
     */
    void setBankBranchId(const std::string& bankBranchId);

    /**
     * @brief 获取经纪公司代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& brokerId() const noexcept;

    /**
     * @brief 复制经纪公司代码。
     *
     * @param brokerId 经纪公司代码。
     */
    void setBrokerId(const std::string& brokerId);

    /**
     * @brief 获取期货分支代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& brokerBranchId() const noexcept;

    /**
     * @brief 复制期货分支代码。
     *
     * @param brokerBranchId 期货分支代码。
     */
    void setBrokerBranchId(const std::string& brokerBranchId);

    /**
     * @brief 获取资金账号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& accountId() const noexcept;

    /**
     * @brief 复制资金账号。
     *
     * @param accountId 资金账号。
     */
    void setAccountId(const std::string& accountId);

    /**
     * @brief 获取币种。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 复制币种。
     *
     * @param currency 币种。
     */
    void setCurrency(const std::string& currency);

    /**
     * @brief 获取投资者代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& investorId() const noexcept;

    /**
     * @brief 复制投资者代码。
     *
     * @param investorId 投资者代码。
     */
    void setInvestorId(const std::string& investorId);

    /**
     * @brief 获取用户代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 复制用户代码。
     *
     * @param userId 用户代码。
     */
    void setUserId(const std::string& userId);

    /**
     * @brief 获取银行账户类型。
     *
     * @return 银行账户类型。
     */
    Aster::BankAccountType bankAccountType() const noexcept;

    /**
     * @brief 设置银行账户类型。
     *
     * @param bankAccountType 银行账户类型。
     */
    void setBankAccountType(Aster::BankAccountType bankAccountType) noexcept;

    /**
     * @brief 获取期货账户类型。
     *
     * @return 期货账户类型。
     */
    Aster::BankAccountType futureAccountType() const noexcept;

    /**
     * @brief 设置期货账户类型。
     *
     * @param futureAccountType 期货账户类型。
     */
    void setFutureAccountType(Aster::BankAccountType futureAccountType) noexcept;

    /**
     * @brief 获取平台流水号。
     *
     * @return 平台流水号。
     */
    int plateSerial() const noexcept;

    /**
     * @brief 设置平台流水号。
     *
     * @param plateSerial 平台流水号。
     */
    void setPlateSerial(int plateSerial) noexcept;

    /**
     * @brief 获取银行流水号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& bankSerial() const noexcept;

    /**
     * @brief 复制银行流水号。
     *
     * @param bankSerial 银行流水号。
     */
    void setBankSerial(const std::string& bankSerial);

    /**
     * @brief 获取期货流水号。
     *
     * @return 期货流水号。
     */
    int futureSerial() const noexcept;

    /**
     * @brief 设置期货流水号。
     *
     * @param futureSerial 期货流水号。
     */
    void setFutureSerial(int futureSerial) noexcept;

    /**
     * @brief 获取交易编号。
     *
     * @return 交易编号。
     */
    int transactionId() const noexcept;

    /**
     * @brief 设置交易编号。
     *
     * @param transactionId 交易编号。
     */
    void setTransactionId(int transactionId) noexcept;

    /**
     * @brief 获取会话编号。
     *
     * @return 会话编号。
     */
    int sessionId() const noexcept;

    /**
     * @brief 设置会话编号。
     *
     * @param sessionId 会话编号。
     */
    void setSessionId(int sessionId) noexcept;

    /**
     * @brief 获取记录请求编号。
     *
     * @return 记录请求编号。
     */
    int requestId() const noexcept;

    /**
     * @brief 设置记录请求编号。
     *
     * @param requestId 记录请求编号。
     */
    void setRequestId(int requestId) noexcept;

    /**
     * @brief 获取转账金额。
     *
     * @return 转账金额，未提供时为 NaN。
     */
    double tradeAmount() const noexcept;

    /**
     * @brief 设置转账金额。
     *
     * @param tradeAmount 转账金额。
     */
    void setTradeAmount(double tradeAmount) noexcept;

    /**
     * @brief 获取期货可取金额。
     *
     * @return 期货可取金额，未提供时为 NaN。
     */
    double futureFetchAmount() const noexcept;

    /**
     * @brief 设置期货可取金额。
     *
     * @param futureFetchAmount 期货可取金额。
     */
    void setFutureFetchAmount(double futureFetchAmount) noexcept;

    /**
     * @brief 获取客户费用。
     *
     * @return 客户费用，未提供时为 NaN。
     */
    double customerFee() const noexcept;

    /**
     * @brief 设置客户费用。
     *
     * @param customerFee 客户费用。
     */
    void setCustomerFee(double customerFee) noexcept;

    /**
     * @brief 获取经纪商费用。
     *
     * @return 经纪商费用，未提供时为 NaN。
     */
    double brokerFee() const noexcept;

    /**
     * @brief 设置经纪商费用。
     *
     * @param brokerFee 经纪商费用。
     */
    void setBrokerFee(double brokerFee) noexcept;

    /**
     * @brief 获取费用承担方。
     *
     * @return 费用承担方。
     */
    AsterBankTransferRequest::FeePayFlag feePayFlag() const noexcept;

    /**
     * @brief 设置费用承担方。
     *
     * @param feePayFlag 费用承担方。
     */
    void setFeePayFlag(AsterBankTransferRequest::FeePayFlag feePayFlag) noexcept;

    /**
     * @brief 获取查询流水有效性。
     *
     * @return 查询流水有效性。
     */
    Availability availability() const noexcept;

    /**
     * @brief 设置查询流水有效性。
     *
     * @param availability 查询流水有效性。
     */
    void setAvailability(Availability availability) noexcept;

    /**
     * @brief 获取转账状态。
     *
     * @return 转账状态。
     */
    Status status() const noexcept;

    /**
     * @brief 设置转账状态。
     *
     * @param status 转账状态。
     */
    void setStatus(Status status) noexcept;

    /**
     * @brief 获取冲正间隔。
     *
     * @return 冲正间隔。
     */
    int repealTimeInterval() const noexcept;

    /**
     * @brief 设置冲正间隔。
     *
     * @param repealTimeInterval 冲正间隔。
     */
    void setRepealTimeInterval(int repealTimeInterval) noexcept;

    /**
     * @brief 获取冲正次数。
     *
     * @return 冲正次数。
     */
    int repealedTimes() const noexcept;

    /**
     * @brief 设置冲正次数。
     *
     * @param repealedTimes 冲正次数。
     */
    void setRepealedTimes(int repealedTimes) noexcept;

    /**
     * @brief 获取银行冲正状态。
     *
     * @return 银行冲正状态。
     */
    RepealStatus bankRepealStatus() const noexcept;

    /**
     * @brief 设置银行冲正状态。
     *
     * @param bankRepealStatus 银行冲正状态。
     */
    void setBankRepealStatus(RepealStatus bankRepealStatus) noexcept;

    /**
     * @brief 获取期货公司冲正状态。
     *
     * @return 期货公司冲正状态。
     */
    RepealStatus brokerRepealStatus() const noexcept;

    /**
     * @brief 设置期货公司冲正状态。
     *
     * @param brokerRepealStatus 期货公司冲正状态。
     */
    void setBrokerRepealStatus(RepealStatus brokerRepealStatus) noexcept;

    /**
     * @brief 获取原平台流水号。
     *
     * @return 原平台流水号。
     */
    int plateRepealSerial() const noexcept;

    /**
     * @brief 设置原平台流水号。
     *
     * @param plateRepealSerial 原平台流水号。
     */
    void setPlateRepealSerial(int plateRepealSerial) noexcept;

    /**
     * @brief 获取原银行流水号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& bankRepealSerial() const noexcept;

    /**
     * @brief 复制原银行流水号。
     *
     * @param bankRepealSerial 原银行流水号。
     */
    void setBankRepealSerial(const std::string& bankRepealSerial);

    /**
     * @brief 获取原期货流水号。
     *
     * @return 原期货流水号。
     */
    int futureRepealSerial() const noexcept;

    /**
     * @brief 设置原期货流水号。
     *
     * @param futureRepealSerial 原期货流水号。
     */
    void setFutureRepealSerial(int futureRepealSerial) noexcept;

    /**
     * @brief 获取记录内错误。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 复制记录内错误。
     *
     * @param error 记录内错误。
     */
    void setError(const AsterError& error);

    /**
     * @brief 区分查询有效性和转账状态，冲正须关联原流水。有效只表示记录结构完整，不表示已到账。
     *
     * @return 必需字段完整且已填数据符合约束时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查所有字段是否均为初始值。
     *
     * @return 记录为空时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除记录及其持有的业务数据。
     */
    void clear();

private:
    Kind m_kind; ///< 记录类型。
    std::string m_tradeCode; ///< 业务功能码。
    AsterDate m_tradeDate; ///< 发起方日期。
    AsterTime m_tradeTime; ///< 交易时间。
    AsterDate m_tradingDate; ///< 交易日。
    std::string m_bankId; ///< 银行代码。
    std::string m_bankBranchId; ///< 银行分支代码。
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_brokerBranchId; ///< 期货分支代码。
    std::string m_accountId; ///< 资金账号。
    std::string m_currency; ///< 币种。
    std::string m_investorId; ///< 投资者代码。
    std::string m_userId; ///< 用户代码。
    Aster::BankAccountType m_bankAccountType; ///< 银行账户类型。
    Aster::BankAccountType m_futureAccountType; ///< 期货账户类型。
    int m_plateSerial; ///< 平台流水号。
    std::string m_bankSerial; ///< 银行流水号。
    int m_futureSerial; ///< 期货流水号。
    int m_transactionId; ///< 交易编号。
    int m_sessionId; ///< 会话编号。
    int m_requestId; ///< 记录请求编号。
    double m_tradeAmount; ///< 转账金额。
    double m_futureFetchAmount; ///< 期货可取金额。
    double m_customerFee; ///< 客户费用。
    double m_brokerFee; ///< 经纪商费用。
    AsterBankTransferRequest::FeePayFlag m_feePayFlag; ///< 费用承担方。
    Availability m_availability; ///< 查询流水有效性。
    Status m_status; ///< 转账状态。
    int m_repealTimeInterval; ///< 冲正间隔。
    int m_repealedTimes; ///< 冲正次数。
    RepealStatus m_bankRepealStatus; ///< 银行冲正状态。
    RepealStatus m_brokerRepealStatus; ///< 期货公司冲正状态。
    int m_plateRepealSerial; ///< 原平台流水号。
    std::string m_bankRepealSerial; ///< 原银行流水号。
    int m_futureRepealSerial; ///< 原期货流水号。
    AsterError m_error; ///< 记录内错误。
};
