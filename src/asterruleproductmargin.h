#pragma once

#include <string>

#include "asterruleparameter.h"

/**
 * @brief RULE 投资者产品族标准持仓及保证金。
 */
class AsterRuleProductMargin
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterRuleProductMargin();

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
     * @brief 获取产品族代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& productFamilyCode() const noexcept;

    /**
     * @brief 复制产品族代码。
     *
     * @param productFamilyCode 产品族代码。
     */
    void setProductFamilyCode(const std::string& productFamilyCode);

    /**
     * @brief 获取合约类别。
     *
     * @return 合约类别。
     */
    AsterRuleParameter::InstrumentClass instrumentClass() const noexcept;

    /**
     * @brief 设置合约类别。
     *
     * @param instrumentClass 合约类别。
     */
    void setInstrumentClass(AsterRuleParameter::InstrumentClass instrumentClass) noexcept;

    /**
     * @brief 获取商品群标识。
     *
     * @return 商品群标识，未提供时为 -1。
     */
    int commodityGroupId() const noexcept;

    /**
     * @brief 设置商品群标识。
     *
     * @param commodityGroupId 商品群标识。
     */
    void setCommodityGroupId(int commodityGroupId) noexcept;

    /**
     * @brief 获取买标准持仓。
     *
     * @return 买标准持仓，未提供时为 NaN。
     */
    double buyStandardPosition() const noexcept;

    /**
     * @brief 设置买标准持仓。
     *
     * @param buyStandardPosition 买标准持仓。
     */
    void setBuyStandardPosition(double buyStandardPosition) noexcept;

    /**
     * @brief 获取卖标准持仓。
     *
     * @return 卖标准持仓，未提供时为 NaN。
     */
    double sellStandardPosition() const noexcept;

    /**
     * @brief 设置卖标准持仓。
     *
     * @param sellStandardPosition 卖标准持仓。
     */
    void setSellStandardPosition(double sellStandardPosition) noexcept;

    /**
     * @brief 获取买标准开仓冻结。
     *
     * @return 买标准开仓冻结，未提供时为 NaN。
     */
    double buyStandardOpenFrozen() const noexcept;

    /**
     * @brief 设置买标准开仓冻结。
     *
     * @param buyStandardOpenFrozen 买标准开仓冻结。
     */
    void setBuyStandardOpenFrozen(double buyStandardOpenFrozen) noexcept;

    /**
     * @brief 获取卖标准开仓冻结。
     *
     * @return 卖标准开仓冻结，未提供时为 NaN。
     */
    double sellStandardOpenFrozen() const noexcept;

    /**
     * @brief 设置卖标准开仓冻结。
     *
     * @param sellStandardOpenFrozen 卖标准开仓冻结。
     */
    void setSellStandardOpenFrozen(double sellStandardOpenFrozen) noexcept;

    /**
     * @brief 获取买标准平仓冻结。
     *
     * @return 买标准平仓冻结，未提供时为 NaN。
     */
    double buyStandardCloseFrozen() const noexcept;

    /**
     * @brief 设置买标准平仓冻结。
     *
     * @param buyStandardCloseFrozen 买标准平仓冻结。
     */
    void setBuyStandardCloseFrozen(double buyStandardCloseFrozen) noexcept;

    /**
     * @brief 获取卖标准平仓冻结。
     *
     * @return 卖标准平仓冻结，未提供时为 NaN。
     */
    double sellStandardCloseFrozen() const noexcept;

    /**
     * @brief 设置卖标准平仓冻结。
     *
     * @param sellStandardCloseFrozen 卖标准平仓冻结。
     */
    void setSellStandardCloseFrozen(double sellStandardCloseFrozen) noexcept;

    /**
     * @brief 获取品种内对冲标准持仓。
     *
     * @return 品种内对冲标准持仓，未提供时为 NaN。
     */
    double intraProductStandardPosition() const noexcept;

    /**
     * @brief 设置品种内对冲标准持仓。
     *
     * @param intraProductStandardPosition 品种内对冲标准持仓。
     */
    void setIntraProductStandardPosition(double intraProductStandardPosition) noexcept;

    /**
     * @brief 获取品种内单腿标准持仓。
     *
     * @return 品种内单腿标准持仓，未提供时为 NaN。
     */
    double netStandardPosition() const noexcept;

    /**
     * @brief 设置品种内单腿标准持仓。
     *
     * @param netStandardPosition 品种内单腿标准持仓。
     */
    void setNetStandardPosition(double netStandardPosition) noexcept;

    /**
     * @brief 获取品种间对冲标准持仓。
     *
     * @return 品种间对冲标准持仓，未提供时为 NaN。
     */
    double interProductStandardPosition() const noexcept;

    /**
     * @brief 设置品种间对冲标准持仓。
     *
     * @param interProductStandardPosition 品种间对冲标准持仓。
     */
    void setInterProductStandardPosition(double interProductStandardPosition) noexcept;

    /**
     * @brief 获取单腿标准持仓。
     *
     * @return 单腿标准持仓，未提供时为 NaN。
     */
    double singleStandardPosition() const noexcept;

    /**
     * @brief 设置单腿标准持仓。
     *
     * @param singleStandardPosition 单腿标准持仓。
     */
    void setSingleStandardPosition(double singleStandardPosition) noexcept;

    /**
     * @brief 获取品种内对锁保证金。
     *
     * @return 品种内对锁保证金，未提供时为 NaN。
     */
    double intraProductMargin() const noexcept;

    /**
     * @brief 设置品种内对锁保证金。
     *
     * @param intraProductMargin 品种内对锁保证金。
     */
    void setIntraProductMargin(double intraProductMargin) noexcept;

    /**
     * @brief 获取品种间对锁保证金。
     *
     * @return 品种间对锁保证金，未提供时为 NaN。
     */
    double interProductMargin() const noexcept;

    /**
     * @brief 设置品种间对锁保证金。
     *
     * @param interProductMargin 品种间对锁保证金。
     */
    void setInterProductMargin(double interProductMargin) noexcept;

    /**
     * @brief 获取跨品种单腿保证金。
     *
     * @return 跨品种单腿保证金，未提供时为 NaN。
     */
    double singleMargin() const noexcept;

    /**
     * @brief 设置跨品种单腿保证金。
     *
     * @param singleMargin 跨品种单腿保证金。
     */
    void setSingleMargin(double singleMargin) noexcept;

    /**
     * @brief 获取非组合合约保证金。
     *
     * @return 非组合合约保证金，未提供时为 NaN。
     */
    double nonCombinationMargin() const noexcept;

    /**
     * @brief 设置非组合合约保证金。
     *
     * @param nonCombinationMargin 非组合合约保证金。
     */
    void setNonCombinationMargin(double nonCombinationMargin) noexcept;

    /**
     * @brief 获取附加保证金。
     *
     * @return 附加保证金，未提供时为 NaN。
     */
    double addOnMargin() const noexcept;

    /**
     * @brief 设置附加保证金。
     *
     * @param addOnMargin 附加保证金。
     */
    void setAddOnMargin(double addOnMargin) noexcept;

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
     * @brief 获取附加冻结保证金。
     *
     * @return 附加冻结保证金，未提供时为 NaN。
     */
    double addOnFrozenMargin() const noexcept;

    /**
     * @brief 设置附加冻结保证金。
     *
     * @param addOnFrozenMargin 附加冻结保证金。
     */
    void setAddOnFrozenMargin(double addOnFrozenMargin) noexcept;

    /**
     * @brief 获取开仓冻结保证金。
     *
     * @return 开仓冻结保证金，未提供时为 NaN。
     */
    double openFrozenMargin() const noexcept;

    /**
     * @brief 设置开仓冻结保证金。
     *
     * @param openFrozenMargin 开仓冻结保证金。
     */
    void setOpenFrozenMargin(double openFrozenMargin) noexcept;

    /**
     * @brief 获取平仓冻结保证金。
     *
     * @return 平仓冻结保证金，未提供时为 NaN。
     */
    double closeFrozenMargin() const noexcept;

    /**
     * @brief 设置平仓冻结保证金。
     *
     * @param closeFrozenMargin 平仓冻结保证金。
     */
    void setCloseFrozenMargin(double closeFrozenMargin) noexcept;

    /**
     * @brief 获取品种保证金。
     *
     * @return 品种保证金，未提供时为 NaN。
     */
    double margin() const noexcept;

    /**
     * @brief 设置品种保证金。
     *
     * @param margin 品种保证金。
     */
    void setMargin(double margin) noexcept;

    /**
     * @brief 获取冻结保证金。
     *
     * @return 冻结保证金，未提供时为 NaN。
     */
    double frozenMargin() const noexcept;

    /**
     * @brief 设置冻结保证金。
     *
     * @param frozenMargin 冻结保证金。
     */
    void setFrozenMargin(double frozenMargin) noexcept;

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
    std::string m_productFamilyCode; ///< 产品族代码。
    AsterRuleParameter::InstrumentClass m_instrumentClass; ///< 合约类别。
    int m_commodityGroupId; ///< 商品群标识。
    double m_buyStandardPosition; ///< 买标准持仓。
    double m_sellStandardPosition; ///< 卖标准持仓。
    double m_buyStandardOpenFrozen; ///< 买标准开仓冻结。
    double m_sellStandardOpenFrozen; ///< 卖标准开仓冻结。
    double m_buyStandardCloseFrozen; ///< 买标准平仓冻结。
    double m_sellStandardCloseFrozen; ///< 卖标准平仓冻结。
    double m_intraProductStandardPosition; ///< 品种内对冲标准持仓。
    double m_netStandardPosition; ///< 品种内单腿标准持仓。
    double m_interProductStandardPosition; ///< 品种间对冲标准持仓。
    double m_singleStandardPosition; ///< 单腿标准持仓。
    double m_intraProductMargin; ///< 品种内对锁保证金。
    double m_interProductMargin; ///< 品种间对锁保证金。
    double m_singleMargin; ///< 跨品种单腿保证金。
    double m_nonCombinationMargin; ///< 非组合合约保证金。
    double m_addOnMargin; ///< 附加保证金。
    double m_exchangeMargin; ///< 交易所保证金。
    double m_addOnFrozenMargin; ///< 附加冻结保证金。
    double m_openFrozenMargin; ///< 开仓冻结保证金。
    double m_closeFrozenMargin; ///< 平仓冻结保证金。
    double m_margin; ///< 品种保证金。
    double m_frozenMargin; ///< 冻结保证金。
};
