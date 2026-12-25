#pragma once

#include <string>

/**
 * @brief 分类合约查询，默认不限制类别或交易状态。
 */
class AsterInstrumentQuery
{
public:
    enum class TradingType
    {
        All, ///< 全部。
        Trading, ///< 可交易。
        NotTrading ///< 不可交易。
    };

    enum class InstrumentClass
    {
        All, ///< 全部。
        Futures, ///< 期货。
        Option, ///< 期权。
        Combination ///< 组合。
    };

public:
    /**
     * @brief 创建默认对象。
     */
    AsterInstrumentQuery();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param instrumentClass 合约分类类型。
     * @param tradingType 合约交易状态。
     */
    AsterInstrumentQuery(InstrumentClass instrumentClass, TradingType tradingType);

public:
    /**
     * @brief 读取合约代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 设置合约代码。
     *
     * @param nativeInstrumentCode 合约代码，最多 80 字节。
     */
    void setNativeInstrumentCode(const std::string& nativeInstrumentCode);

    /**
     * @brief 读取交易所代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 设置交易所代码。
     *
     * @param exchangeCode 交易所代码，最多 8 字节。
     */
    void setExchangeCode(const std::string& exchangeCode);

    /**
     * @brief 读取合约在交易所的代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& exchangeInstrumentCode() const noexcept;

    /**
     * @brief 设置合约在交易所的代码。
     *
     * @param exchangeInstrumentCode 合约在交易所的代码，最多 80 字节。
     */
    void setExchangeInstrumentCode(const std::string& exchangeInstrumentCode);

    /**
     * @brief 读取产品代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 设置产品代码。
     *
     * @param productCode 产品代码，最多 80 字节。
     */
    void setProductCode(const std::string& productCode);

    /**
     * @brief 读取合约交易状态。
     *
     * @return 当前字段值。
     */
    TradingType tradingType() const noexcept;

    /**
     * @brief 设置合约交易状态。
     *
     * @param tradingType 合约交易状态。
     */
    void setTradingType(TradingType tradingType) noexcept;

    /**
     * @brief 读取合约分类类型。
     *
     * @return 当前字段值。
     */
    InstrumentClass instrumentClass() const noexcept;

    /**
     * @brief 设置合约分类类型。
     *
     * @param instrumentClass 合约分类类型。
     */
    void setInstrumentClass(InstrumentClass instrumentClass) noexcept;

    /**
     * @brief 检查字段、枚举及跨字段约束。空条件表示查询全部。
     *
     * @return 本地格式和业务约束均满足时返回 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断所有字段是否仍取默认值。
     *
     * @return 全部字段与默认构造一致时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除本次数据并恢复默认状态。
     */
    void clear();

private:
    std::string m_nativeInstrumentCode; ///< 合约代码。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_exchangeInstrumentCode; ///< 合约在交易所的代码。
    std::string m_productCode; ///< 产品代码。
    TradingType m_tradingType; ///< 合约交易状态。
    InstrumentClass m_instrumentClass; ///< 合约分类类型。
};
