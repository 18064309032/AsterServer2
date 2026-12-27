#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 合约手续费率，分别保存开仓、平仓和平今两种计费分量。
 */
class AsterCommissionRate
{
public:
    /**
     * @brief 创建空对象，枚举默认为未知，浮点字段默认为 NaN。
     */
    AsterCommissionRate();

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
     * @brief 获取开仓按金额手续费率。
     *
     * @return 开仓按金额手续费率，缺失时为 NaN。
     */
    double openRatioByMoney() const noexcept;

    /**
     * @brief 设置开仓按金额手续费率。
     *
     * @param openRatioByMoney 开仓按金额手续费率。
     */
    void setOpenRatioByMoney(double openRatioByMoney) noexcept;

    /**
     * @brief 获取开仓每手手续费。
     *
     * @return 开仓每手手续费，缺失时为 NaN。
     */
    double openRatioByVolume() const noexcept;

    /**
     * @brief 设置开仓每手手续费。
     *
     * @param openRatioByVolume 开仓每手手续费。
     */
    void setOpenRatioByVolume(double openRatioByVolume) noexcept;

    /**
     * @brief 获取平仓按金额手续费率。
     *
     * @return 平仓按金额手续费率，缺失时为 NaN。
     */
    double closeRatioByMoney() const noexcept;

    /**
     * @brief 设置平仓按金额手续费率。
     *
     * @param closeRatioByMoney 平仓按金额手续费率。
     */
    void setCloseRatioByMoney(double closeRatioByMoney) noexcept;

    /**
     * @brief 获取平仓每手手续费。
     *
     * @return 平仓每手手续费，缺失时为 NaN。
     */
    double closeRatioByVolume() const noexcept;

    /**
     * @brief 设置平仓每手手续费。
     *
     * @param closeRatioByVolume 平仓每手手续费。
     */
    void setCloseRatioByVolume(double closeRatioByVolume) noexcept;

    /**
     * @brief 获取平今按金额手续费率。
     *
     * @return 平今按金额手续费率，缺失时为 NaN。
     */
    double closeTodayRatioByMoney() const noexcept;

    /**
     * @brief 设置平今按金额手续费率。
     *
     * @param closeTodayRatioByMoney 平今按金额手续费率。
     */
    void setCloseTodayRatioByMoney(double closeTodayRatioByMoney) noexcept;

    /**
     * @brief 获取平今每手手续费。
     *
     * @return 平今每手手续费，缺失时为 NaN。
     */
    double closeTodayRatioByVolume() const noexcept;

    /**
     * @brief 设置平今每手手续费。
     *
     * @param closeTodayRatioByVolume 平今每手手续费。
     */
    void setCloseTodayRatioByVolume(double closeTodayRatioByVolume) noexcept;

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
     * @brief 获取行权按金额手续费率。
     *
     * @return 行权按金额手续费率，未提供时为 NaN。
     */
    double strikeRatioByMoney() const noexcept;

    /**
     * @brief 设置行权按金额手续费率。
     *
     * @param strikeRatioByMoney 行权按金额手续费率。
     */
    void setStrikeRatioByMoney(double strikeRatioByMoney) noexcept;

    /**
     * @brief 获取行权每手手续费。
     *
     * @return 行权每手手续费，未提供时为 NaN。
     */
    double strikeRatioByVolume() const noexcept;

    /**
     * @brief 设置行权每手手续费。
     *
     * @param strikeRatioByVolume 行权每手手续费。
     */
    void setStrikeRatioByVolume(double strikeRatioByVolume) noexcept;

    /**
     * @brief 六个分量需为有限非负数，零表示明确免收该分量。全体范围可省略投资者编号。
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
    static bool isValidRate(double rate) noexcept;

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
    Aster::BusinessType m_businessType;                ///< 业务类型

    double m_openRatioByMoney;                         ///< 开仓按金额手续费率
    double m_openRatioByVolume;                        ///< 开仓每手手续费

    double m_closeRatioByMoney;                        ///< 平仓按金额手续费率
    double m_closeRatioByVolume;                       ///< 平仓每手手续费

    double m_closeTodayRatioByMoney;                   ///< 平今按金额手续费率
    double m_closeTodayRatioByVolume;                  ///< 平今每手手续费

    std::string m_nativeInstrumentCode; ///< 柜台原生合约代码。
    double m_strikeRatioByMoney; ///< 行权按金额手续费率。
    double m_strikeRatioByVolume; ///< 行权每手手续费。
};
