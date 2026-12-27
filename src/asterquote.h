#pragma once

#include <string>

#include "asterdate.h"
#include "asterorder.h"
#include "asterquoterequest.h"
#include "astertime.h"

/**
 * @brief 双边报价回报，按值保存原申请及柜台处理结果。
 */
class AsterQuote
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterQuote();

public:
    /**
     * @brief 获取申请回显。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterQuoteRequest& request() const noexcept;

    /**
     * @brief 复制申请回显。
     *
     * @param request 申请回显。
     */
    void setRequest(const AsterQuoteRequest& request);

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
     * @brief 获取标准合约代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 复制标准合约代码。
     *
     * @param instrumentCode 标准合约代码。
     */
    void setInstrumentCode(const std::string& instrumentCode);

    /**
     * @brief 获取交易所合约代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& exchangeInstrumentCode() const noexcept;

    /**
     * @brief 复制交易所合约代码。
     *
     * @param exchangeInstrumentCode 交易所合约代码。
     */
    void setExchangeInstrumentCode(const std::string& exchangeInstrumentCode);

    /**
     * @brief 获取本地业务编号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& quoteLocalId() const noexcept;

    /**
     * @brief 复制本地业务编号。
     *
     * @param quoteLocalId 本地业务编号。
     */
    void setQuoteLocalId(const std::string& quoteLocalId);

    /**
     * @brief 获取交易所业务编号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& quoteSysId() const noexcept;

    /**
     * @brief 复制交易所业务编号。
     *
     * @param quoteSysId 交易所业务编号。
     */
    void setQuoteSysId(const std::string& quoteSysId);

    /**
     * @brief 获取记录请求号。
     *
     * @return 记录请求号。
     */
    int requestId() const noexcept;

    /**
     * @brief 设置记录请求号。
     *
     * @param requestId 记录请求号。
     */
    void setRequestId(int requestId) noexcept;

    /**
     * @brief 获取前置编号。
     *
     * @return 前置编号。
     */
    int frontId() const noexcept;

    /**
     * @brief 设置前置编号。
     *
     * @param frontId 前置编号。
     */
    void setFrontId(int frontId) noexcept;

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
     * @brief 获取提交状态。
     *
     * @return 提交状态。
     */
    AsterOrder::SubmitStatus submitStatus() const noexcept;

    /**
     * @brief 设置提交状态。
     *
     * @param submitStatus 提交状态。
     */
    void setSubmitStatus(AsterOrder::SubmitStatus submitStatus) noexcept;

    /**
     * @brief 获取报价状态。
     *
     * @return 报价状态。
     */
    AsterOrder::Status status() const noexcept;

    /**
     * @brief 设置报价状态。
     *
     * @param status 报价状态。
     */
    void setStatus(AsterOrder::Status status) noexcept;

    /**
     * @brief 获取卖方报单编号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& askOrderSysId() const noexcept;

    /**
     * @brief 复制卖方报单编号。
     *
     * @param askOrderSysId 卖方报单编号。
     */
    void setAskOrderSysId(const std::string& askOrderSysId);

    /**
     * @brief 获取买方报单编号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& bidOrderSysId() const noexcept;

    /**
     * @brief 复制买方报单编号。
     *
     * @param bidOrderSysId 买方报单编号。
     */
    void setBidOrderSysId(const std::string& bidOrderSysId);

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
     * @brief 获取经纪公司业务序号。
     *
     * @return 经纪公司业务序号。
     */
    int brokerSequence() const noexcept;

    /**
     * @brief 设置经纪公司业务序号。
     *
     * @param brokerSequence 经纪公司业务序号。
     */
    void setBrokerSequence(int brokerSequence) noexcept;

    /**
     * @brief 获取操作用户代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& activeUserId() const noexcept;

    /**
     * @brief 复制操作用户代码。
     *
     * @param activeUserId 操作用户代码。
     */
    void setActiveUserId(const std::string& activeUserId);

    /**
     * @brief 获取结算会员编号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& clearingParticipantId() const noexcept;

    /**
     * @brief 复制结算会员编号。
     *
     * @param clearingParticipantId 结算会员编号。
     */
    void setClearingParticipantId(const std::string& clearingParticipantId);

    /**
     * @brief 获取申报日期。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterDate& insertDate() const noexcept;

    /**
     * @brief 复制申报日期。
     *
     * @param insertDate 申报日期。
     */
    void setInsertDate(const AsterDate& insertDate) noexcept;

    /**
     * @brief 获取申报时间。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterTime& insertTime() const noexcept;

    /**
     * @brief 复制申报时间。
     *
     * @param insertTime 申报时间。
     */
    void setInsertTime(const AsterTime& insertTime) noexcept;

    /**
     * @brief 获取撤销时间。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterTime& cancelTime() const noexcept;

    /**
     * @brief 复制撤销时间。
     *
     * @param cancelTime 撤销时间。
     */
    void setCancelTime(const AsterTime& cancelTime) noexcept;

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
     * @brief 获取结算编号。
     *
     * @return 结算编号。
     */
    int settlementId() const noexcept;

    /**
     * @brief 设置结算编号。
     *
     * @param settlementId 结算编号。
     */
    void setSettlementId(int settlementId) noexcept;

    /**
     * @brief 获取业务序号。
     *
     * @return 业务序号。
     */
    int sequence() const noexcept;

    /**
     * @brief 设置业务序号。
     *
     * @param sequence 业务序号。
     */
    void setSequence(int sequence) noexcept;

    /**
     * @brief 获取通知序号。
     *
     * @return 通知序号。
     */
    int notifySequence() const noexcept;

    /**
     * @brief 设置通知序号。
     *
     * @param notifySequence 通知序号。
     */
    void setNotifySequence(int notifySequence) noexcept;

    /**
     * @brief 获取状态说明。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& statusMessage() const noexcept;

    /**
     * @brief 复制状态说明。
     *
     * @param statusMessage 状态说明。
     */
    void setStatusMessage(const std::string& statusMessage);

    /**
     * @brief 获取会员代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& participantId() const noexcept;

    /**
     * @brief 复制会员代码。
     *
     * @param participantId 会员代码。
     */
    void setParticipantId(const std::string& participantId);

    /**
     * @brief 获取交易员代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& traderId() const noexcept;

    /**
     * @brief 复制交易员代码。
     *
     * @param traderId 交易员代码。
     */
    void setTraderId(const std::string& traderId);

    /**
     * @brief 获取安装编号。
     *
     * @return 安装编号。
     */
    int installId() const noexcept;

    /**
     * @brief 设置安装编号。
     *
     * @param installId 安装编号。
     */
    void setInstallId(int installId) noexcept;

    /**
     * @brief 获取营业部编号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& branchId() const noexcept;

    /**
     * @brief 复制营业部编号。
     *
     * @param branchId 营业部编号。
     */
    void setBranchId(const std::string& branchId);

    /**
     * @brief 获取用户端产品信息。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& userProductInfo() const noexcept;

    /**
     * @brief 复制用户端产品信息。
     *
     * @param userProductInfo 用户端产品信息。
     */
    void setUserProductInfo(const std::string& userProductInfo);

    /**
     * @brief 校验归属、合约、引用或柜台编号、数量及状态，允许未分配系统号的回报。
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
    AsterQuoteRequest m_request; ///< 申请回显。
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_investorId; ///< 投资者代码。
    std::string m_userId; ///< 用户代码。
    std::string m_instrumentCode; ///< 标准合约代码。
    std::string m_exchangeInstrumentCode; ///< 交易所合约代码。
    std::string m_quoteLocalId; ///< 本地业务编号。
    std::string m_quoteSysId; ///< 交易所业务编号。
    int m_requestId; ///< 记录请求号。
    int m_frontId; ///< 前置编号。
    int m_sessionId; ///< 会话编号。
    AsterOrder::SubmitStatus m_submitStatus; ///< 提交状态。
    AsterOrder::Status m_status; ///< 报价状态。
    std::string m_askOrderSysId; ///< 卖方报单编号。
    std::string m_bidOrderSysId; ///< 买方报单编号。
    std::string m_accountId; ///< 资金账号。
    std::string m_currency; ///< 币种。
    int m_brokerSequence; ///< 经纪公司业务序号。
    std::string m_activeUserId; ///< 操作用户代码。
    std::string m_clearingParticipantId; ///< 结算会员编号。
    AsterDate m_insertDate; ///< 申报日期。
    AsterTime m_insertTime; ///< 申报时间。
    AsterTime m_cancelTime; ///< 撤销时间。
    AsterDate m_tradingDate; ///< 交易日。
    int m_settlementId; ///< 结算编号。
    int m_sequence; ///< 业务序号。
    int m_notifySequence; ///< 通知序号。
    std::string m_statusMessage; ///< 状态说明。
    std::string m_participantId; ///< 会员代码。
    std::string m_traderId; ///< 交易员代码。
    int m_installId; ///< 安装编号。
    std::string m_branchId; ///< 营业部编号。
    std::string m_userProductInfo; ///< 用户端产品信息。
};
