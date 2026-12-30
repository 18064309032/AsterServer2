#pragma once

#include <string>

#include "asterdate.h"

/**
 * @brief 品种历史主力映射记录，不负责主力选择、行情拼接或持仓移仓。
 */
class AsterMainContractMapping
{
public:
    /**
     * @brief 复制品种身份，日期初始为空，合约编码初始为空，参考价格初始为 NaN。
     *
     * @param exchangeCode 所属交易所编码，由入口校验。
     * @param productCode 自定义品种编码，由入口校验关联关系。
     */
    AsterMainContractMapping(const std::string& exchangeCode, const std::string& productCode);

public:
    /**
     * @brief 读取所属交易所编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义品种编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 读取新主力生效交易日，包含归属该交易日的夜盘，不是作出选择的日期。
     *
     * @return 内部只读引用，默认空日期；有效期至对象被赋值或销毁，setter 会改变内容。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 读取旧主力自定义合约编码。
     *
     * @return 内部只读引用，首次建立时为空；有效期至对象被赋值或销毁，setter 会改变内容。
     */
    const std::string& fromCode() const noexcept;

    /**
     * @brief 读取新主力自定义合约编码。
     *
     * @return 内部只读引用，默认空；有效期至对象被赋值或销毁，setter 会改变内容。
     */
    const std::string& toCode() const noexcept;

    /**
     * @brief 读取作出决定当日旧合约收盘价。
     *
     * @return 保存的参考价格，首次建立或价格缺失时为 NaN。
     */
    double fromPrice() const noexcept;

    /**
     * @brief 读取作出决定当日新合约收盘价。
     *
     * @return 保存的参考价格，价格缺失时为 NaN。
     */
    double toPrice() const noexcept;

    /**
     * @brief 复制生效交易日，不推算夜盘实际日期。
     *
     * @param tradingDay 由交易日历确定的生效交易日，默认空值也可原样保存。
     */
    void setTradingDay(const AsterDate& tradingDay);

    /**
     * @brief 复制旧主力合约编码，由入口校验品种归属。
     *
     * @param fromCode 旧主力自定义合约编码，首次建立时为空。
     */
    void setFromCode(const std::string& fromCode);

    /**
     * @brief 复制新主力合约编码，由入口校验非空及品种归属。
     *
     * @param toCode 新主力自定义合约编码。
     */
    void setToCode(const std::string& toCode);

    /**
     * @brief 保存旧合约参考收盘价，不以其他价格补替缺失值。
     *
     * @param price 决定当日旧合约收盘价，首次建立或缺失时为 NaN。
     */
    void setFromPrice(double price) noexcept;

    /**
     * @brief 保存新合约参考收盘价，不以其他价格补替缺失值。
     *
     * @param price 决定当日新合约收盘价，缺失时为 NaN。
     */
    void setToPrice(double price) noexcept;

private:
    std::string m_exchangeCode; ///< 所属交易所编码
    std::string m_productCode;  ///< 自定义品种编码
    AsterDate m_tradingDay;     ///< 新主力生效交易日，默认空日期

    std::string m_fromCode; ///< 旧主力自定义合约编码，首次建立时为空
    std::string m_toCode;   ///< 新主力自定义合约编码，默认空
    double m_fromPrice;    ///< 决定当日旧合约收盘价，默认 NaN
    double m_toPrice;      ///< 决定当日新合约收盘价，默认 NaN
};
