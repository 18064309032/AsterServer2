#pragma once

#include <string>

/**
 * @brief SPBM 投资者产品族保证金明细。
 */
class AsterSpbmMarginDetail
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterSpbmMarginDetail();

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
     * @brief 获取合约内对锁保证金。
     *
     * @return 合约内对锁保证金，未提供时为 NaN。
     */
    double intraInstrumentMargin() const noexcept;

    /**
     * @brief 设置合约内对锁保证金。
     *
     * @param intraInstrumentMargin 合约内对锁保证金。
     */
    void setIntraInstrumentMargin(double intraInstrumentMargin) noexcept;

    /**
     * @brief 获取买归集保证金。
     *
     * @return 买归集保证金，未提供时为 NaN。
     */
    double buyCollectingMargin() const noexcept;

    /**
     * @brief 设置买归集保证金。
     *
     * @param buyCollectingMargin 买归集保证金。
     */
    void setBuyCollectingMargin(double buyCollectingMargin) noexcept;

    /**
     * @brief 获取卖归集保证金。
     *
     * @return 卖归集保证金，未提供时为 NaN。
     */
    double sellCollectingMargin() const noexcept;

    /**
     * @brief 设置卖归集保证金。
     *
     * @param sellCollectingMargin 卖归集保证金。
     */
    void setSellCollectingMargin(double sellCollectingMargin) noexcept;

    /**
     * @brief 获取品种内合约间对锁保证金。
     *
     * @return 品种内合约间对锁保证金，未提供时为 NaN。
     */
    double intraProductMargin() const noexcept;

    /**
     * @brief 设置品种内合约间对锁保证金。
     *
     * @param intraProductMargin 品种内合约间对锁保证金。
     */
    void setIntraProductMargin(double intraProductMargin) noexcept;

    /**
     * @brief 获取净保证金。
     *
     * @return 净保证金，未提供时为 NaN。
     */
    double netMargin() const noexcept;

    /**
     * @brief 设置净保证金。
     *
     * @param netMargin 净保证金。
     */
    void setNetMargin(double netMargin) noexcept;

    /**
     * @brief 获取产品间对锁保证金。
     *
     * @return 产品间对锁保证金，未提供时为 NaN。
     */
    double interProductMargin() const noexcept;

    /**
     * @brief 设置产品间对锁保证金。
     *
     * @param interProductMargin 产品间对锁保证金。
     */
    void setInterProductMargin(double interProductMargin) noexcept;

    /**
     * @brief 获取裸保证金。
     *
     * @return 裸保证金，未提供时为 NaN。
     */
    double singleMargin() const noexcept;

    /**
     * @brief 设置裸保证金。
     *
     * @param singleMargin 裸保证金。
     */
    void setSingleMargin(double singleMargin) noexcept;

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
     * @brief 获取交割月保证金。
     *
     * @return 交割月保证金，未提供时为 NaN。
     */
    double deliveryMargin() const noexcept;

    /**
     * @brief 设置交割月保证金。
     *
     * @param deliveryMargin 交割月保证金。
     */
    void setDeliveryMargin(double deliveryMargin) noexcept;

    /**
     * @brief 获取看涨期权最低风险。
     *
     * @return 看涨期权最低风险，未提供时为 NaN。
     */
    double callOptionMinRisk() const noexcept;

    /**
     * @brief 设置看涨期权最低风险。
     *
     * @param callOptionMinRisk 看涨期权最低风险。
     */
    void setCallOptionMinRisk(double callOptionMinRisk) noexcept;

    /**
     * @brief 获取看跌期权最低风险。
     *
     * @return 看跌期权最低风险，未提供时为 NaN。
     */
    double putOptionMinRisk() const noexcept;

    /**
     * @brief 设置看跌期权最低风险。
     *
     * @param putOptionMinRisk 看跌期权最低风险。
     */
    void setPutOptionMinRisk(double putOptionMinRisk) noexcept;

    /**
     * @brief 获取卖方期权最低风险。
     *
     * @return 卖方期权最低风险，未提供时为 NaN。
     */
    double optionMinRisk() const noexcept;

    /**
     * @brief 设置卖方期权最低风险。
     *
     * @param optionMinRisk 卖方期权最低风险。
     */
    void setOptionMinRisk(double optionMinRisk) noexcept;

    /**
     * @brief 获取买方期权冲抵价值。
     *
     * @return 买方期权冲抵价值，未提供时为 NaN。
     */
    double optionValueOffset() const noexcept;

    /**
     * @brief 设置买方期权冲抵价值。
     *
     * @param optionValueOffset 买方期权冲抵价值。
     */
    void setOptionValueOffset(double optionValueOffset) noexcept;

    /**
     * @brief 获取卖方期权权利金。
     *
     * @return 卖方期权权利金，未提供时为 NaN。
     */
    double optionRoyalty() const noexcept;

    /**
     * @brief 设置卖方期权权利金。
     *
     * @param optionRoyalty 卖方期权权利金。
     */
    void setOptionRoyalty(double optionRoyalty) noexcept;

    /**
     * @brief 获取价值冲抵。
     *
     * @return 价值冲抵，未提供时为 NaN。
     */
    double realOptionValueOffset() const noexcept;

    /**
     * @brief 设置价值冲抵。
     *
     * @param realOptionValueOffset 价值冲抵。
     */
    void setRealOptionValueOffset(double realOptionValueOffset) noexcept;

    /**
     * @brief 获取保证金。
     *
     * @return 保证金，未提供时为 NaN。
     */
    double margin() const noexcept;

    /**
     * @brief 设置保证金。
     *
     * @param margin 保证金。
     */
    void setMargin(double margin) noexcept;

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
    double m_intraInstrumentMargin; ///< 合约内对锁保证金。
    double m_buyCollectingMargin; ///< 买归集保证金。
    double m_sellCollectingMargin; ///< 卖归集保证金。
    double m_intraProductMargin; ///< 品种内合约间对锁保证金。
    double m_netMargin; ///< 净保证金。
    double m_interProductMargin; ///< 产品间对锁保证金。
    double m_singleMargin; ///< 裸保证金。
    double m_addOnMargin; ///< 附加保证金。
    double m_deliveryMargin; ///< 交割月保证金。
    double m_callOptionMinRisk; ///< 看涨期权最低风险。
    double m_putOptionMinRisk; ///< 看跌期权最低风险。
    double m_optionMinRisk; ///< 卖方期权最低风险。
    double m_optionValueOffset; ///< 买方期权冲抵价值。
    double m_optionRoyalty; ///< 卖方期权权利金。
    double m_realOptionValueOffset; ///< 价值冲抵。
    double m_margin; ///< 保证金。
    double m_exchangeMargin; ///< 交易所保证金。
};
