#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 合约保证金率，分别保存多空两侧的金额比例和每手费用。
 */
class AsterMarginRate
{
public:
    /**
     * @brief 创建空对象，枚举默认为未知，浮点字段默认为 NaN。
     */
    AsterMarginRate();

public:
    /**
     * @brief 获取经纪公司代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& brokerId() const noexcept;

    /**
     * @brief 设置经纪公司代码。
     *
     * @param brokerId 经纪公司代码。
     */
    void setBrokerId(const std::string& brokerId);

    /**
     * @brief 获取投资者代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& investorId() const noexcept;

    /**
     * @brief 设置投资者代码。
     *
     * @param investorId 投资者代码。
     */
    void setInvestorId(const std::string& investorId);

    /**
     * @brief 获取投资单元代码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& investUnitId() const noexcept;

    /**
     * @brief 设置投资单元代码。
     *
     * @param investUnitId 投资单元代码。
     */
    void setInvestUnitId(const std::string& investUnitId);

    /**
     * @brief 获取交易所编码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 设置交易所编码。
     *
     * @param exchangeCode 交易所编码。
     */
    void setExchangeCode(const std::string& exchangeCode);

    /**
     * @brief 获取标准合约编码。
     *
     * @return 本对象持有的只读字符串引用。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 设置标准合约编码。
     *
     * @param instrumentCode 标准合约编码。
     */
    void setInstrumentCode(const std::string& instrumentCode);

    /**
     * @brief 获取投资者范围。
     *
     * @return 投资者范围。
     */
    Aster::InvestorRange investorRange() const noexcept;

    /**
     * @brief 设置投资者范围。
     *
     * @param investorRange 投资者范围。
     */
    void setInvestorRange(Aster::InvestorRange investorRange) noexcept;

    /**
     * @brief 获取投机套保标志。
     *
     * @return 投机套保标志。
     */
    Aster::HedgeFlag hedgeFlag() const noexcept;

    /**
     * @brief 设置投机套保标志。
     *
     * @param hedgeFlag 投机套保标志。
     */
    void setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept;

    /**
     * @brief 获取多头按金额保证金率。
     *
     * @return 多头按金额保证金率，缺失时为 NaN。
     */
    double longMarginRatioByMoney() const noexcept;

    /**
     * @brief 设置多头按金额保证金率。
     *
     * @param longMarginRatioByMoney 多头按金额保证金率。
     */
    void setLongMarginRatioByMoney(double longMarginRatioByMoney) noexcept;

    /**
     * @brief 获取多头每手保证金。
     *
     * @return 多头每手保证金，缺失时为 NaN。
     */
    double longMarginRatioByVolume() const noexcept;

    /**
     * @brief 设置多头每手保证金。
     *
     * @param longMarginRatioByVolume 多头每手保证金。
     */
    void setLongMarginRatioByVolume(double longMarginRatioByVolume) noexcept;

    /**
     * @brief 获取空头按金额保证金率。
     *
     * @return 空头按金额保证金率，缺失时为 NaN。
     */
    double shortMarginRatioByMoney() const noexcept;

    /**
     * @brief 设置空头按金额保证金率。
     *
     * @param shortMarginRatioByMoney 空头按金额保证金率。
     */
    void setShortMarginRatioByMoney(double shortMarginRatioByMoney) noexcept;

    /**
     * @brief 获取空头每手保证金。
     *
     * @return 空头每手保证金，缺失时为 NaN。
     */
    double shortMarginRatioByVolume() const noexcept;

    /**
     * @brief 设置空头每手保证金。
     *
     * @param shortMarginRatioByVolume 空头每手保证金。
     */
    void setShortMarginRatioByVolume(double shortMarginRatioByVolume) noexcept;

    /**
     * @brief 获取相对交易所收取标志。
     *
     * @return 相对交易所收取标志。
     */
    bool isRelative() const noexcept;

    /**
     * @brief 设置相对交易所收取标志。
     *
     * @param relative 相对交易所收取标志。
     */
    void setRelative(bool relative) noexcept;

    /**
     * @brief 获取柜台原生合约代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 设置柜台原生合约代码。
     *
     * @param nativeInstrumentCode 柜台原生合约代码，按值复制。
     */
    void setNativeInstrumentCode(const std::string& nativeInstrumentCode);

    /**
     * @brief 要求四项费率均有限，相对调整可为负，绝对费率非负。全体范围可省略投资者编号。
     *
     * @return 字段满足上述条件时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查所有字段是否均为默认值。
     *
     * @return 未填入数据时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 将全部字段恢复为默认值。
     */
    void clear();

private:
    /**
     * @brief 检查费率分量。
     *
     * @param rate 金额比例或每手费用。
     *
     * @return 数值有限且符合当前费率规则时为真。
     */
    bool isValidRate(double rate) const noexcept;

    /**
     * @brief 检查业务编码格式。
     *
     * @param code 待检查的编码。
     *
     * @return 非空且无 ASCII 空白和控制字符时为真。
     */
    static bool isValidCode(const std::string& code) noexcept;

private:
    std::string m_brokerId;                            ///< 经纪公司代码
    std::string m_investorId;                          ///< 投资者代码
    std::string m_investUnitId;                        ///< 投资单元代码
    std::string m_exchangeCode;                        ///< 交易所编码
    std::string m_instrumentCode;                      ///< 标准合约编码

    Aster::InvestorRange m_investorRange;              ///< 投资者范围
    Aster::HedgeFlag m_hedgeFlag;                      ///< 投机套保标志

    double m_longMarginRatioByMoney;                   ///< 多头按金额保证金率
    double m_longMarginRatioByVolume;                  ///< 多头每手保证金

    double m_shortMarginRatioByMoney;                  ///< 空头按金额保证金率
    double m_shortMarginRatioByVolume;                 ///< 空头每手保证金

    bool m_relative;                                   ///< 相对交易所收取标志

    std::string m_nativeInstrumentCode; ///< 柜台原生合约代码。
};
