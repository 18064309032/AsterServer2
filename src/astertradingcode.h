#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 投资者在交易所的交易编码。
 */
class AsterTradingCode
{
public:
    enum class ClientType
    {
        Unknown, ///< 未指定。
        Speculation, ///< 投机。
        Arbitrage, ///< 套利。
        Hedge, ///< 套保。
        MarketMaker ///< 做市商。
    };

public:
    /**
     * @brief 创建空记录。
     */
    AsterTradingCode();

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
     * @brief 获取交易所代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 复制交易所代码。
     *
     * @param exchangeCode 交易所代码。
     */
    void setExchangeCode(const std::string& exchangeCode);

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
     * @brief 获取营业部代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& branchId() const noexcept;

    /**
     * @brief 复制营业部代码。
     *
     * @param branchId 营业部代码。
     */
    void setBranchId(const std::string& branchId);

    /**
     * @brief 获取活跃标志。
     *
     * @return 活跃标志。
     */
    bool isActive() const noexcept;

    /**
     * @brief 设置活跃标志。
     *
     * @param active 活跃标志。
     */
    void setActive(bool active) noexcept;

    /**
     * @brief 获取交易编码类别。
     *
     * @return 交易编码类别。
     */
    ClientType clientType() const noexcept;

    /**
     * @brief 设置交易编码类别。
     *
     * @param clientType 交易编码类别。
     */
    void setClientType(ClientType clientType) noexcept;

    /**
     * @brief 获取业务类型。
     *
     * @return 业务类型。
     */
    Aster::BusinessType businessType() const noexcept;

    /**
     * @brief 设置业务类型。
     *
     * @param businessType 业务类型。
     */
    void setBusinessType(Aster::BusinessType businessType) noexcept;

    /**
     * @brief 校验投资者、交易所及客户编码，停用记录仍可保存。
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
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_clientId; ///< 交易编码。
    std::string m_branchId; ///< 营业部代码。
    bool m_active; ///< 活跃标志。
    ClientType m_clientType; ///< 交易编码类别。
    Aster::BusinessType m_businessType; ///< 业务类型。
};
