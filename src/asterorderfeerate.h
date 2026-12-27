#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 报单与撤单费用，区分按手和按笔收费。
 */
class AsterOrderFeeRate
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterOrderFeeRate();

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
     * @brief 获取适用范围。
     *
     * @return 适用范围。
     */
    Aster::InvestorRange investorRange() const noexcept;

    /**
     * @brief 设置适用范围。
     *
     * @param investorRange 适用范围。
     */
    void setInvestorRange(Aster::InvestorRange investorRange) noexcept;

    /**
     * @brief 获取每手报单费用。
     *
     * @return 每手报单费用，未提供时为 NaN。
     */
    double orderByVolume() const noexcept;

    /**
     * @brief 设置每手报单费用。
     *
     * @param orderByVolume 每手报单费用。
     */
    void setOrderByVolume(double orderByVolume) noexcept;

    /**
     * @brief 获取每手撤单费用。
     *
     * @return 每手撤单费用，未提供时为 NaN。
     */
    double cancelByVolume() const noexcept;

    /**
     * @brief 设置每手撤单费用。
     *
     * @param cancelByVolume 每手撤单费用。
     */
    void setCancelByVolume(double cancelByVolume) noexcept;

    /**
     * @brief 获取每笔报单费用。
     *
     * @return 每笔报单费用，未提供时为 NaN。
     */
    double orderByTrade() const noexcept;

    /**
     * @brief 设置每笔报单费用。
     *
     * @param orderByTrade 每笔报单费用。
     */
    void setOrderByTrade(double orderByTrade) noexcept;

    /**
     * @brief 获取每笔撤单费用。
     *
     * @return 每笔撤单费用，未提供时为 NaN。
     */
    double cancelByTrade() const noexcept;

    /**
     * @brief 设置每笔撤单费用。
     *
     * @param cancelByTrade 每笔撤单费用。
     */
    void setCancelByTrade(double cancelByTrade) noexcept;

    /**
     * @brief 四项费用均须非负，仅全体范围允许没有投资者编号。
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
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_instrumentCode; ///< 标准合约代码。
    std::string m_nativeInstrumentCode; ///< 柜台原生合约代码。
    Aster::HedgeFlag m_hedgeFlag; ///< 投保标志。
    Aster::InvestorRange m_investorRange; ///< 适用范围。
    double m_orderByVolume; ///< 每手报单费用。
    double m_cancelByVolume; ///< 每手撤单费用。
    double m_orderByTrade; ///< 每笔报单费用。
    double m_cancelByTrade; ///< 每笔撤单费用。
};
