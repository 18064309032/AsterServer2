#pragma once

#include <string>

#include "astercombinationrequest.h"
#include "asterdate.h"
#include "asterorderactionreport.h"

/**
 * @brief 组合申请回报，按值保存原申请及柜台处理结果。
 */
class AsterCombinationAction
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterCombinationAction();

public:
    /**
     * @brief 获取申请回显。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterCombinationRequest& request() const noexcept;

    /**
     * @brief 复制申请回显。
     *
     * @param request 申请回显。
     */
    void setRequest(const AsterCombinationRequest& request);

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
    const std::string& actionLocalId() const noexcept;

    /**
     * @brief 复制本地业务编号。
     *
     * @param actionLocalId 本地业务编号。
     */
    void setActionLocalId(const std::string& actionLocalId);

    /**
     * @brief 获取交易编码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& clientId() const noexcept;

    /**
     * @brief 复制交易编码。
     *
     * @param clientId 交易编码。
     */
    void setClientId(const std::string& clientId);

    /**
     * @brief 获取组合成交编号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& combinationTradeId() const noexcept;

    /**
     * @brief 复制组合成交编号。
     *
     * @param combinationTradeId 组合成交编号。
     */
    void setCombinationTradeId(const std::string& combinationTradeId);

    /**
     * @brief 获取组合操作状态。
     *
     * @return 组合操作状态。
     */
    AsterOrderActionReport::Status status() const noexcept;

    /**
     * @brief 设置组合操作状态。
     *
     * @param status 组合操作状态。
     */
    void setStatus(AsterOrderActionReport::Status status) noexcept;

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
    AsterCombinationRequest m_request; ///< 申请回显。
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_investorId; ///< 投资者代码。
    std::string m_userId; ///< 用户代码。
    std::string m_instrumentCode; ///< 标准合约代码。
    std::string m_exchangeInstrumentCode; ///< 交易所合约代码。
    std::string m_actionLocalId; ///< 本地业务编号。
    std::string m_clientId; ///< 交易编码。
    std::string m_combinationTradeId; ///< 组合成交编号。
    AsterOrderActionReport::Status m_status; ///< 组合操作状态。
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
