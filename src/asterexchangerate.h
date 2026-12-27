#pragma once

#include <string>

/**
 * @brief 币种汇率或交易所品种折算汇率。
 */
class AsterExchangeRate
{
public:
    enum class Kind
    {
        Unknown, ///< 未指定。
        Currency, ///< 币种兑换。
        Product ///< 品种折算。
    };

public:
    /**
     * @brief 创建空记录。
     */
    AsterExchangeRate();

public:
    /**
     * @brief 获取汇率类别。
     *
     * @return 汇率类别。
     */
    Kind kind() const noexcept;

    /**
     * @brief 设置汇率类别。
     *
     * @param kind 汇率类别。
     */
    void setKind(Kind kind) noexcept;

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
     * @brief 获取源币种。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& fromCurrency() const noexcept;

    /**
     * @brief 复制源币种。
     *
     * @param fromCurrency 源币种。
     */
    void setFromCurrency(const std::string& fromCurrency);

    /**
     * @brief 获取源币种单位数量。
     *
     * @return 源币种单位数量，未提供时为 NaN。
     */
    double fromCurrencyUnit() const noexcept;

    /**
     * @brief 设置源币种单位数量。
     *
     * @param fromCurrencyUnit 源币种单位数量。
     */
    void setFromCurrencyUnit(double fromCurrencyUnit) noexcept;

    /**
     * @brief 获取目标币种。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& toCurrency() const noexcept;

    /**
     * @brief 复制目标币种。
     *
     * @param toCurrency 目标币种。
     */
    void setToCurrency(const std::string& toCurrency);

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
     * @brief 获取品种代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 复制品种代码。
     *
     * @param productCode 品种代码。
     */
    void setProductCode(const std::string& productCode);

    /**
     * @brief 获取报价币种。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& quoteCurrency() const noexcept;

    /**
     * @brief 复制报价币种。
     *
     * @param quoteCurrency 报价币种。
     */
    void setQuoteCurrency(const std::string& quoteCurrency);

    /**
     * @brief 获取汇率。
     *
     * @return 汇率，未提供时为 NaN。
     */
    double rate() const noexcept;

    /**
     * @brief 设置汇率。
     *
     * @param rate 汇率。
     */
    void setRate(double rate) noexcept;

    /**
     * @brief 按类别校验币种对或交易所品种，禁止混用两套标识。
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
    Kind m_kind; ///< 汇率类别。
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_fromCurrency; ///< 源币种。
    double m_fromCurrencyUnit; ///< 源币种单位数量。
    std::string m_toCurrency; ///< 目标币种。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_productCode; ///< 品种代码。
    std::string m_quoteCurrency; ///< 报价币种。
    double m_rate; ///< 汇率。
};
