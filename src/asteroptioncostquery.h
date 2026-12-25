#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 期权交易成本查询。
 */
class AsterOptionCostQuery
{
public:
    /**
     * @brief 创建默认对象。
     */
    AsterOptionCostQuery();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param nativeInstrumentCode CTP 原生合约代码。
     * @param hedgeFlag 投机套保标志。
     * @param inputPrice 期权合约报价。
     * @param underlyingPrice 标的价格，零表示使用昨结算价。
     */
    AsterOptionCostQuery(
        const std::string& nativeInstrumentCode,
        Aster::HedgeFlag hedgeFlag,
        double inputPrice,
        double underlyingPrice);

public:
    /**
     * @brief 读取投机套保标志。
     *
     * @return 当前字段值。
     */
    Aster::HedgeFlag hedgeFlag() const noexcept;

    /**
     * @brief 设置投机套保标志。
     *
     * @param hedgeFlag 投机套保标志。
     */
    void setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept;

    /**
     * @brief 读取期权合约报价。
     *
     * @return 当前字段值。
     */
    double inputPrice() const noexcept;

    /**
     * @brief 设置期权合约报价。
     *
     * @param inputPrice 期权合约报价。
     */
    void setInputPrice(double inputPrice) noexcept;

    /**
     * @brief 读取标的价格，零表示使用昨结算价。
     *
     * @return 当前字段值。
     */
    double underlyingPrice() const noexcept;

    /**
     * @brief 设置标的价格，零表示使用昨结算价。
     *
     * @param underlyingPrice 标的价格，零表示使用昨结算价。
     */
    void setUnderlyingPrice(double underlyingPrice) noexcept;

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
     * @brief 读取投资单元代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& investUnitId() const noexcept;

    /**
     * @brief 设置投资单元代码。
     *
     * @param investUnitId 投资单元代码，最多 16 字节。
     */
    void setInvestUnitId(const std::string& investUnitId);

    /**
     * @brief 读取CTP 原生合约代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 设置CTP 原生合约代码。
     *
     * @param nativeInstrumentCode CTP 原生合约代码，最多 80 字节。
     */
    void setNativeInstrumentCode(const std::string& nativeInstrumentCode);

    /**
     * @brief 检查字段、枚举及跨字段约束。不判断柜台权限或交易准入。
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
    Aster::HedgeFlag m_hedgeFlag; ///< 投机套保标志。
    double m_inputPrice; ///< 期权合约报价。
    double m_underlyingPrice; ///< 标的价格，零表示使用昨结算价。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_nativeInstrumentCode; ///< CTP 原生合约代码。
};
