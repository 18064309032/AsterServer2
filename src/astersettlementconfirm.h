#pragma once

#include <string>

#include "asterdate.h"
#include "astertime.h"

/**
 * @brief 结算确认记录，供确认响应和确认状态查询共用。
 */
class AsterSettlementConfirm
{
public:
    /**
     * @brief 创建空对象。
     */
    AsterSettlementConfirm();

public:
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
     * @brief 获取确认日期。
     *
     * @return 确认日期。
     */
    AsterDate confirmDate() const noexcept;

    /**
     * @brief 设置确认日期。
     *
     * @param confirmDate 确认日期。
     */
    void setConfirmDate(AsterDate confirmDate) noexcept;

    /**
     * @brief 获取确认时间。
     *
     * @return 确认时间。
     */
    AsterTime confirmTime() const noexcept;

    /**
     * @brief 设置确认时间。
     *
     * @param confirmTime 确认时间。
     */
    void setConfirmTime(AsterTime confirmTime) noexcept;

    /**
     * @brief 检查回报字段的完整性。
     *
     * @return 身份、确认日期和时间有效且结算编号非负时为真，不判断是否已确认当前交易日。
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
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_investorId; ///< 投资者代码。
    std::string m_accountId; ///< 资金账号。
    std::string m_currency; ///< 币种。
    int m_settlementId; ///< 结算编号。
    AsterDate m_confirmDate; ///< 确认日期。
    AsterTime m_confirmTime; ///< 确认时间。
};
