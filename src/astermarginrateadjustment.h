#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 交易所保证金率调整，分别保存跟随、交易所和不跟随三组费率。
 */
class AsterMarginRateAdjustment
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterMarginRateAdjustment();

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
     * @brief 获取标准合约代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 复制标准合约代码。
     *
     * @param instrumentCode 标准合约代码。
     */
    void setInstrumentCode(const std::string& instrumentCode);

    /**
     * @brief 获取柜台原生合约代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 复制柜台原生合约代码。
     *
     * @param nativeInstrumentCode 柜台原生合约代码。
     */
    void setNativeInstrumentCode(const std::string& nativeInstrumentCode);

    /**
     * @brief 获取投保标志。
     *
     * @return 投保标志。
     */
    Aster::HedgeFlag hedgeFlag() const noexcept;

    /**
     * @brief 设置投保标志。
     *
     * @param hedgeFlag 投保标志。
     */
    void setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept;

    /**
     * @brief 获取跟随交易所多头按金额保证金率。
     *
     * @return 跟随交易所多头按金额保证金率，未提供时为 NaN。
     */
    double longMarginRatioByMoney() const noexcept;

    /**
     * @brief 设置跟随交易所多头按金额保证金率。
     *
     * @param longMarginRatioByMoney 跟随交易所多头按金额保证金率。
     */
    void setLongMarginRatioByMoney(double longMarginRatioByMoney) noexcept;

    /**
     * @brief 获取跟随交易所多头每手保证金。
     *
     * @return 跟随交易所多头每手保证金，未提供时为 NaN。
     */
    double longMarginRatioByVolume() const noexcept;

    /**
     * @brief 设置跟随交易所多头每手保证金。
     *
     * @param longMarginRatioByVolume 跟随交易所多头每手保证金。
     */
    void setLongMarginRatioByVolume(double longMarginRatioByVolume) noexcept;

    /**
     * @brief 获取跟随交易所空头按金额保证金率。
     *
     * @return 跟随交易所空头按金额保证金率，未提供时为 NaN。
     */
    double shortMarginRatioByMoney() const noexcept;

    /**
     * @brief 设置跟随交易所空头按金额保证金率。
     *
     * @param shortMarginRatioByMoney 跟随交易所空头按金额保证金率。
     */
    void setShortMarginRatioByMoney(double shortMarginRatioByMoney) noexcept;

    /**
     * @brief 获取跟随交易所空头每手保证金。
     *
     * @return 跟随交易所空头每手保证金，未提供时为 NaN。
     */
    double shortMarginRatioByVolume() const noexcept;

    /**
     * @brief 设置跟随交易所空头每手保证金。
     *
     * @param shortMarginRatioByVolume 跟随交易所空头每手保证金。
     */
    void setShortMarginRatioByVolume(double shortMarginRatioByVolume) noexcept;

    /**
     * @brief 获取交易所多头按金额保证金率。
     *
     * @return 交易所多头按金额保证金率，未提供时为 NaN。
     */
    double exchangeLongMarginRatioByMoney() const noexcept;

    /**
     * @brief 设置交易所多头按金额保证金率。
     *
     * @param exchangeLongMarginRatioByMoney 交易所多头按金额保证金率。
     */
    void setExchangeLongMarginRatioByMoney(double exchangeLongMarginRatioByMoney) noexcept;

    /**
     * @brief 获取交易所多头每手保证金。
     *
     * @return 交易所多头每手保证金，未提供时为 NaN。
     */
    double exchangeLongMarginRatioByVolume() const noexcept;

    /**
     * @brief 设置交易所多头每手保证金。
     *
     * @param exchangeLongMarginRatioByVolume 交易所多头每手保证金。
     */
    void setExchangeLongMarginRatioByVolume(double exchangeLongMarginRatioByVolume) noexcept;

    /**
     * @brief 获取交易所空头按金额保证金率。
     *
     * @return 交易所空头按金额保证金率，未提供时为 NaN。
     */
    double exchangeShortMarginRatioByMoney() const noexcept;

    /**
     * @brief 设置交易所空头按金额保证金率。
     *
     * @param exchangeShortMarginRatioByMoney 交易所空头按金额保证金率。
     */
    void setExchangeShortMarginRatioByMoney(double exchangeShortMarginRatioByMoney) noexcept;

    /**
     * @brief 获取交易所空头每手保证金。
     *
     * @return 交易所空头每手保证金，未提供时为 NaN。
     */
    double exchangeShortMarginRatioByVolume() const noexcept;

    /**
     * @brief 设置交易所空头每手保证金。
     *
     * @param exchangeShortMarginRatioByVolume 交易所空头每手保证金。
     */
    void setExchangeShortMarginRatioByVolume(double exchangeShortMarginRatioByVolume) noexcept;

    /**
     * @brief 获取不跟随交易所多头按金额保证金率。
     *
     * @return 不跟随交易所多头按金额保证金率，未提供时为 NaN。
     */
    double independentLongMarginRatioByMoney() const noexcept;

    /**
     * @brief 设置不跟随交易所多头按金额保证金率。
     *
     * @param independentLongMarginRatioByMoney 不跟随交易所多头按金额保证金率。
     */
    void setIndependentLongMarginRatioByMoney(double independentLongMarginRatioByMoney) noexcept;

    /**
     * @brief 获取不跟随交易所多头每手保证金。
     *
     * @return 不跟随交易所多头每手保证金，未提供时为 NaN。
     */
    double independentLongMarginRatioByVolume() const noexcept;

    /**
     * @brief 设置不跟随交易所多头每手保证金。
     *
     * @param independentLongMarginRatioByVolume 不跟随交易所多头每手保证金。
     */
    void setIndependentLongMarginRatioByVolume(double independentLongMarginRatioByVolume) noexcept;

    /**
     * @brief 获取不跟随交易所空头按金额保证金率。
     *
     * @return 不跟随交易所空头按金额保证金率，未提供时为 NaN。
     */
    double independentShortMarginRatioByMoney() const noexcept;

    /**
     * @brief 设置不跟随交易所空头按金额保证金率。
     *
     * @param independentShortMarginRatioByMoney 不跟随交易所空头按金额保证金率。
     */
    void setIndependentShortMarginRatioByMoney(double independentShortMarginRatioByMoney) noexcept;

    /**
     * @brief 获取不跟随交易所空头每手保证金。
     *
     * @return 不跟随交易所空头每手保证金，未提供时为 NaN。
     */
    double independentShortMarginRatioByVolume() const noexcept;

    /**
     * @brief 设置不跟随交易所空头每手保证金。
     *
     * @param independentShortMarginRatioByVolume 不跟随交易所空头每手保证金。
     */
    void setIndependentShortMarginRatioByVolume(double independentShortMarginRatioByVolume) noexcept;

    /**
     * @brief 三组多空按金额和按手费率均须提供，保留调整值的符号。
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
    std::string m_instrumentCode; ///< 标准合约代码。
    std::string m_nativeInstrumentCode; ///< 柜台原生合约代码。
    Aster::HedgeFlag m_hedgeFlag; ///< 投保标志。
    double m_longMarginRatioByMoney; ///< 跟随交易所多头按金额保证金率。
    double m_longMarginRatioByVolume; ///< 跟随交易所多头每手保证金。
    double m_shortMarginRatioByMoney; ///< 跟随交易所空头按金额保证金率。
    double m_shortMarginRatioByVolume; ///< 跟随交易所空头每手保证金。
    double m_exchangeLongMarginRatioByMoney; ///< 交易所多头按金额保证金率。
    double m_exchangeLongMarginRatioByVolume; ///< 交易所多头每手保证金。
    double m_exchangeShortMarginRatioByMoney; ///< 交易所空头按金额保证金率。
    double m_exchangeShortMarginRatioByVolume; ///< 交易所空头每手保证金。
    double m_independentLongMarginRatioByMoney; ///< 不跟随交易所多头按金额保证金率。
    double m_independentLongMarginRatioByVolume; ///< 不跟随交易所多头每手保证金。
    double m_independentShortMarginRatioByMoney; ///< 不跟随交易所空头按金额保证金率。
    double m_independentShortMarginRatioByVolume; ///< 不跟随交易所空头每手保证金。
};
