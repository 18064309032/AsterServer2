#pragma once

#include <string>

/**
 * @brief 投资者的投资单元及资金和费率归属。
 */
class AsterInvestUnit
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterInvestUnit();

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
     * @brief 获取投资单元代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& investUnitId() const noexcept;

    /**
     * @brief 复制投资单元代码。
     *
     * @param investUnitId 投资单元代码。
     */
    void setInvestUnitId(const std::string& investUnitId);

    /**
     * @brief 获取投资单元名称。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 复制投资单元名称。
     *
     * @param name 投资单元名称。
     */
    void setName(const std::string& name);

    /**
     * @brief 获取投资者分组代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& investorGroupId() const noexcept;

    /**
     * @brief 复制投资者分组代码。
     *
     * @param investorGroupId 投资者分组代码。
     */
    void setInvestorGroupId(const std::string& investorGroupId);

    /**
     * @brief 获取手续费率模板代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& commissionModelId() const noexcept;

    /**
     * @brief 复制手续费率模板代码。
     *
     * @param commissionModelId 手续费率模板代码。
     */
    void setCommissionModelId(const std::string& commissionModelId);

    /**
     * @brief 获取保证金率模板代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& marginModelId() const noexcept;

    /**
     * @brief 复制保证金率模板代码。
     *
     * @param marginModelId 保证金率模板代码。
     */
    void setMarginModelId(const std::string& marginModelId);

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
     * @brief 检查投资者及投资单元标识，允许未指定费率模板。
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
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_name; ///< 投资单元名称。
    std::string m_investorGroupId; ///< 投资者分组代码。
    std::string m_commissionModelId; ///< 手续费率模板代码。
    std::string m_marginModelId; ///< 保证金率模板代码。
    std::string m_accountId; ///< 资金账号。
    std::string m_currency; ///< 币种。
};
