#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief RCAMS 策略组合单腿持仓。
 */
class AsterRcamsCombinationPosition
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterRcamsCombinationPosition();

public:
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
     * @brief 获取持仓多空方向。
     *
     * @return 持仓多空方向。
     */
    Aster::PositionDirection positionDirection() const noexcept;

    /**
     * @brief 设置持仓多空方向。
     *
     * @param positionDirection 持仓多空方向。
     */
    void setPositionDirection(Aster::PositionDirection positionDirection) noexcept;

    /**
     * @brief 获取组合合约代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& combinationInstrumentCode() const noexcept;

    /**
     * @brief 复制组合合约代码。
     *
     * @param combinationInstrumentCode 组合合约代码。
     */
    void setCombinationInstrumentCode(const std::string& combinationInstrumentCode);

    /**
     * @brief 获取单腿编号。
     *
     * @return 单腿编号，未提供时为 -1。
     */
    int legId() const noexcept;

    /**
     * @brief 设置单腿编号。
     *
     * @param legId 单腿编号。
     */
    void setLegId(int legId) noexcept;

    /**
     * @brief 获取交易所组合合约代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& exchangeCombinationInstrumentCode() const noexcept;

    /**
     * @brief 复制交易所组合合约代码。
     *
     * @param exchangeCombinationInstrumentCode 交易所组合合约代码。
     */
    void setExchangeCombinationInstrumentCode(const std::string& exchangeCombinationInstrumentCode);

    /**
     * @brief 获取持仓量。
     *
     * @return 持仓量。
     */
    int volume() const noexcept;

    /**
     * @brief 设置持仓量。
     *
     * @param volume 持仓量。
     */
    void setVolume(int volume) noexcept;

    /**
     * @brief 获取交易所保证金。
     *
     * @return 交易所保证金，未提供时为 NaN。
     */
    double exchangeMargin() const noexcept;

    /**
     * @brief 设置交易所保证金。
     *
     * @param exchangeMargin 交易所保证金。
     */
    void setExchangeMargin(double exchangeMargin) noexcept;

    /**
     * @brief 获取投资者保证金。
     *
     * @return 投资者保证金，未提供时为 NaN。
     */
    double margin() const noexcept;

    /**
     * @brief 设置投资者保证金。
     *
     * @param margin 投资者保证金。
     */
    void setMargin(double margin) noexcept;

    /**
     * @brief 检查投资者归属、业务标识及主要数值，缺省明细不按零处理。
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
    /**
     * @brief 校验允许缺省的非负明细项。
     *
     * @param value 待检查的金额、数量或比率。
     *
     * @return 缺省的 NaN 或有限非负数通过校验。
     */
    static bool isNonNegativeOrMissing(double value) noexcept;

private:
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_investorId; ///< 投资者代码。
    std::string m_nativeInstrumentCode; ///< 柜台原生合约代码。
    Aster::HedgeFlag m_hedgeFlag; ///< 投保标志。
    Aster::PositionDirection m_positionDirection; ///< 持仓多空方向。
    std::string m_combinationInstrumentCode; ///< 组合合约代码。
    int m_legId; ///< 单腿编号。
    std::string m_exchangeCombinationInstrumentCode; ///< 交易所组合合约代码。
    int m_volume; ///< 持仓量。
    double m_exchangeMargin; ///< 交易所保证金。
    double m_margin; ///< 投资者保证金。
};
