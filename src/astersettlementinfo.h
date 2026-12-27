#pragma once

#include <string>

#include "asterdate.h"

/**
 * @brief 结算单的一个原始字节片段，由交易引擎按序拼接后解码。
 */
class AsterSettlementInfo
{
public:
    /**
     * @brief 创建空对象。
     */
    AsterSettlementInfo();

public:
    /**
     * @brief 获取交易日。
     *
     * @return 交易日。
     */
    AsterDate tradingDate() const noexcept;

    /**
     * @brief 设置交易日。
     *
     * @param tradingDate 交易日。
     */
    void setTradingDate(AsterDate tradingDate) noexcept;

    /**
     * @brief 获取经纪公司代码。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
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
     * @return 对象持有的只读引用，随对象销毁而失效。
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
     * @return 对象持有的只读引用，随对象销毁而失效。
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
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 复制币种。
     *
     * @param currency 币种。
     */
    void setCurrency(const std::string& currency);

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
     * @brief 获取片段序号。
     *
     * @return 片段序号。
     */
    int sequence() const noexcept;

    /**
     * @brief 设置片段序号。
     *
     * @param sequence 片段序号。
     */
    void setSequence(int sequence) noexcept;

    /**
     * @brief 获取结算单原始字节片段，可跨字符边界。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& content() const noexcept;

    /**
     * @brief 复制结算单原始字节片段，可跨字符边界。
     *
     * @param content 结算单原始字节片段，可跨字符边界。
     */
    void setContent(const std::string& content);

    /**
     * @brief 检查回报字段的完整性。
     *
     * @return 交易日和身份有效，编号及序号非负且片段非空时为真，查询结束由回调单独表示。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查是否仍为默认状态。
     *
     * @return 所有字段均为默认值时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 将全部字段恢复为默认值。
     */
    void clear();

private:
    AsterDate m_tradingDate; ///< 交易日。
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_investorId; ///< 投资者代码。
    std::string m_accountId; ///< 资金账号。
    std::string m_currency; ///< 币种。
    int m_settlementId; ///< 结算编号。
    int m_sequence; ///< 片段序号。
    std::string m_content; ///< 结算单原始字节片段，可跨字符边界。
};
