#pragma once

#include <string>

/**
 * @brief 经纪公司对投资者的交易参数。
 */
class AsterBrokerTradingParams
{
public:
    enum class MarginPriceType
    {
        Unknown, ///< 未指定。
        PreviousSettlement, ///< 昨结算价。
        Last, ///< 最新价。
        Average, ///< 成交均价。
        Open ///< 开仓价。
    };

    enum class ProfitAlgorithm
    {
        Unknown, ///< 未指定。
        All, ///< 计算浮盈浮亏。
        OnlyLoss, ///< 仅计算浮亏。
        OnlyGain, ///< 仅计算浮盈。
        Neither ///< 均不计算。
    };

    enum class CloseProfitPolicy
    {
        Unknown, ///< 未指定。
        Include, ///< 包含。
        Exclude ///< 不包含。
    };

    enum class RoyaltyPriceType
    {
        Unknown, ///< 未指定。
        PreviousSettlement, ///< 昨结算价。
        Open, ///< 开仓价。
        MaxLastAndPreviousSettlement ///< 最新价和昨结算价的较大值。
    };

public:
    /**
     * @brief 创建空记录。
     */
    AsterBrokerTradingParams();

public:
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
     * @brief 获取保证金计价方式。
     *
     * @return 保证金计价方式。
     */
    MarginPriceType marginPriceType() const noexcept;

    /**
     * @brief 设置保证金计价方式。
     *
     * @param marginPriceType 保证金计价方式。
     */
    void setMarginPriceType(MarginPriceType marginPriceType) noexcept;

    /**
     * @brief 获取浮动盈亏算法。
     *
     * @return 浮动盈亏算法。
     */
    ProfitAlgorithm profitAlgorithm() const noexcept;

    /**
     * @brief 设置浮动盈亏算法。
     *
     * @param profitAlgorithm 浮动盈亏算法。
     */
    void setProfitAlgorithm(ProfitAlgorithm profitAlgorithm) noexcept;

    /**
     * @brief 获取可用资金是否包含平仓盈利。
     *
     * @return 可用资金是否包含平仓盈利。
     */
    CloseProfitPolicy closeProfitPolicy() const noexcept;

    /**
     * @brief 设置可用资金是否包含平仓盈利。
     *
     * @param closeProfitPolicy 可用资金是否包含平仓盈利。
     */
    void setCloseProfitPolicy(CloseProfitPolicy closeProfitPolicy) noexcept;

    /**
     * @brief 获取期权权利金计价方式。
     *
     * @return 期权权利金计价方式。
     */
    RoyaltyPriceType royaltyPriceType() const noexcept;

    /**
     * @brief 设置期权权利金计价方式。
     *
     * @param royaltyPriceType 期权权利金计价方式。
     */
    void setRoyaltyPriceType(RoyaltyPriceType royaltyPriceType) noexcept;

    /**
     * @brief 检查经纪商、投资者和保证金及盈亏算法，期权计价可未指定。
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
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_investorId; ///< 投资者代码。
    std::string m_accountId; ///< 资金账号。
    std::string m_currency; ///< 币种。
    MarginPriceType m_marginPriceType; ///< 保证金计价方式。
    ProfitAlgorithm m_profitAlgorithm; ///< 浮动盈亏算法。
    CloseProfitPolicy m_closeProfitPolicy; ///< 可用资金是否包含平仓盈利。
    RoyaltyPriceType m_royaltyPriceType; ///< 期权权利金计价方式。
};
