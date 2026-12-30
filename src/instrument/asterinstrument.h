#pragma once

#include <string>

#include "asterdate.h"

/**
 * @brief 合约基础资料，对应 instruments 表；盘中交易状态由 AsterInstrumentStatus 独立表达。
 */
class AsterInstrument
{
public:
    /**
     * @brief 复制合约身份，其余属性初始为空值或 false，通过独立 setter 填充。
     *
     * @param exchangeCode 所属交易所编码，由入口校验。
     * @param productCode 自定义品种编码，由入口校验关联关系。
     * @param code 自定义合约编码，保留大小写，由入口校验。
     */
    AsterInstrument(const std::string& exchangeCode, const std::string& productCode, const std::string& code);

public:
    /**
     * @brief 读取所属交易所编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义品种编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 读取自定义合约编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& code() const noexcept;

    /**
     * @brief 读取CTP InstrumentID。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& nativeCode() const noexcept;

    /**
     * @brief 读取合约名称。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 读取产品类别代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& type() const noexcept;

    /**
     * @brief 读取交割年份。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int deliveryYear() const noexcept;

    /**
     * @brief 读取交割月份。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int deliveryMonth() const noexcept;

    /**
     * @brief 读取合约乘数。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int multiplier() const noexcept;

    /**
     * @brief 读取最小变动价位。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double priceTick() const noexcept;

    /**
     * @brief 读取市价单最小数量。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int minMarketVolume() const noexcept;

    /**
     * @brief 读取市价单最大数量。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int maxMarketVolume() const noexcept;

    /**
     * @brief 读取限价单最小数量。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int minLimitVolume() const noexcept;

    /**
     * @brief 读取限价单最大数量。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int maxLimitVolume() const noexcept;

    /**
     * @brief 读取合约创建日期。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& createdOn() const noexcept;

    /**
     * @brief 读取上市日期。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& listedOn() const noexcept;

    /**
     * @brief 读取到期日期。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& expiresOn() const noexcept;

    /**
     * @brief 读取开始交割日期。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& deliveryStart() const noexcept;

    /**
     * @brief 读取结束交割日期。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& deliveryEnd() const noexcept;

    /**
     * @brief 读取合约生命周期阶段代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& phase() const noexcept;

    /**
     * @brief 读取合约资料中的是否交易标志。
     *
     * @return 保存的资料标志，默认 false，不代表盘中开市状态或报单许可。
     */
    bool isTrading() const noexcept;

    /**
     * @brief 读取持仓类型代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& positionType() const noexcept;

    /**
     * @brief 读取今昨仓区分方式代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& positionDateType() const noexcept;

    /**
     * @brief 读取多头保证金率。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double longMarginRatio() const noexcept;

    /**
     * @brief 读取空头保证金率。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double shortMarginRatio() const noexcept;

    /**
     * @brief 读取大额单边保证金算法代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& maxMarginSide() const noexcept;

    /**
     * @brief 读取标的合约原生编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& underlyingCode() const noexcept;

    /**
     * @brief 读取执行价。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double strikePrice() const noexcept;

    /**
     * @brief 读取期权类型代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& optionType() const noexcept;

    /**
     * @brief 读取合约基础商品乘数。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double underlyingMultiplier() const noexcept;

    /**
     * @brief 读取组合类型代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& combinationType() const noexcept;

    /**
     * @brief 保存CTP InstrumentID，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param nativeCode 对应文本，可空字段以空字符串表示缺失。
     */
    void setNativeCode(const std::string& nativeCode);

    /**
     * @brief 保存合约名称，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param name 对应文本，可空字段以空字符串表示缺失。
     */
    void setName(const std::string& name);

    /**
     * @brief 保存产品类别代码，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param type 对应文本，可空字段以空字符串表示缺失。
     */
    void setType(const std::string& type);

    /**
     * @brief 保存交割年份，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param year 对应整数，-1 表示缺失。
     */
    void setDeliveryYear(int year) noexcept;

    /**
     * @brief 保存交割月份，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param month 对应整数，-1 表示缺失。
     */
    void setDeliveryMonth(int month) noexcept;

    /**
     * @brief 保存合约乘数，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param multiplier 对应整数，-1 表示缺失。
     */
    void setMultiplier(int multiplier) noexcept;

    /**
     * @brief 保存最小变动价位，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param priceTick 对应数值，NaN 表示缺失。
     */
    void setPriceTick(double priceTick) noexcept;

    /**
     * @brief 保存市价单最小数量，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param volume 对应整数，-1 表示缺失。
     */
    void setMinMarketVolume(int volume) noexcept;

    /**
     * @brief 保存市价单最大数量，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param volume 对应整数，-1 表示缺失。
     */
    void setMaxMarketVolume(int volume) noexcept;

    /**
     * @brief 保存限价单最小数量，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param volume 对应整数，-1 表示缺失。
     */
    void setMinLimitVolume(int volume) noexcept;

    /**
     * @brief 保存限价单最大数量，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param volume 对应整数，-1 表示缺失。
     */
    void setMaxLimitVolume(int volume) noexcept;

    /**
     * @brief 保存合约创建日期，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param date 对应日期，空日期表示缺失。
     */
    void setCreatedOn(const AsterDate& date);

    /**
     * @brief 保存上市日期，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param date 对应日期，空日期表示缺失。
     */
    void setListedOn(const AsterDate& date);

    /**
     * @brief 保存到期日期，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param date 对应日期，空日期表示缺失。
     */
    void setExpiresOn(const AsterDate& date);

    /**
     * @brief 保存开始交割日期，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param date 对应日期，空日期表示缺失。
     */
    void setDeliveryStart(const AsterDate& date);

    /**
     * @brief 保存结束交割日期，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param date 对应日期，空日期表示缺失。
     */
    void setDeliveryEnd(const AsterDate& date);

    /**
     * @brief 保存合约生命周期阶段代码，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param phase 对应文本，可空字段以空字符串表示缺失。
     */
    void setPhase(const std::string& phase);

    /**
     * @brief 保存合约资料中的是否交易标志，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param trading 是否交易；未知来源按 false 读取，不保留未知状态。
     */
    void setTrading(bool trading) noexcept;

    /**
     * @brief 保存持仓类型代码，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param positionType 对应文本，可空字段以空字符串表示缺失。
     */
    void setPositionType(const std::string& positionType);

    /**
     * @brief 保存今昨仓区分方式代码，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param positionDateType 对应文本，可空字段以空字符串表示缺失。
     */
    void setPositionDateType(const std::string& positionDateType);

    /**
     * @brief 保存多头保证金率，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param ratio 对应数值，NaN 表示缺失。
     */
    void setLongMarginRatio(double ratio) noexcept;

    /**
     * @brief 保存空头保证金率，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param ratio 对应数值，NaN 表示缺失。
     */
    void setShortMarginRatio(double ratio) noexcept;

    /**
     * @brief 保存大额单边保证金算法代码，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param maxMarginSide 对应文本，可空字段以空字符串表示缺失。
     */
    void setMaxMarginSide(const std::string& maxMarginSide);

    /**
     * @brief 保存标的合约原生编码，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param underlyingCode 对应文本，可空字段以空字符串表示缺失。
     */
    void setUnderlyingCode(const std::string& underlyingCode);

    /**
     * @brief 保存执行价，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param price 对应数值，NaN 表示缺失。
     */
    void setStrikePrice(double price) noexcept;

    /**
     * @brief 保存期权类型代码，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param optionType 对应文本，可空字段以空字符串表示缺失。
     */
    void setOptionType(const std::string& optionType);

    /**
     * @brief 保存合约基础商品乘数，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param multiplier 对应数值，NaN 表示缺失。
     */
    void setUnderlyingMultiplier(double multiplier) noexcept;

    /**
     * @brief 保存组合类型代码，不自动校正输入，入口负责格式、范围和关联约束校验。
     *
     * @param combinationType 对应文本，可空字段以空字符串表示缺失。
     */
    void setCombinationType(const std::string& combinationType);

private:
    std::string m_exchangeCode; ///< 所属交易所编码
    std::string m_productCode; ///< 自定义品种编码
    std::string m_code; ///< 自定义合约编码
    std::string m_nativeCode; ///< CTP InstrumentID
    std::string m_name; ///< 合约名称
    std::string m_type; ///< 产品类别代码
    int m_deliveryYear; ///< 交割年份，默认 -1
    int m_deliveryMonth; ///< 交割月份，默认 -1
    int m_multiplier; ///< 合约乘数，默认 -1
    double m_priceTick; ///< 最小变动价位，默认 NaN
    int m_minMarketVolume; ///< 市价单最小数量，默认 -1
    int m_maxMarketVolume; ///< 市价单最大数量，默认 -1
    int m_minLimitVolume; ///< 限价单最小数量，默认 -1
    int m_maxLimitVolume; ///< 限价单最大数量，默认 -1
    AsterDate m_createdOn; ///< 合约创建日期，默认空日期
    AsterDate m_listedOn; ///< 上市日期，默认空日期
    AsterDate m_expiresOn; ///< 到期日期，默认空日期
    AsterDate m_deliveryStart; ///< 开始交割日期，默认空日期
    AsterDate m_deliveryEnd; ///< 结束交割日期，默认空日期
    std::string m_phase; ///< 合约生命周期阶段代码
    bool m_trading; ///< 合约资料中的是否交易标志，默认 false
    std::string m_positionType; ///< 持仓类型代码
    std::string m_positionDateType; ///< 今昨仓区分方式代码
    double m_longMarginRatio; ///< 多头保证金率，默认 NaN
    double m_shortMarginRatio; ///< 空头保证金率，默认 NaN
    std::string m_maxMarginSide; ///< 大额单边保证金算法代码
    std::string m_underlyingCode; ///< 标的合约原生编码
    double m_strikePrice; ///< 执行价，默认 NaN
    std::string m_optionType; ///< 期权类型代码
    double m_underlyingMultiplier; ///< 合约基础商品乘数，默认 NaN
    std::string m_combinationType; ///< 组合类型代码
};
