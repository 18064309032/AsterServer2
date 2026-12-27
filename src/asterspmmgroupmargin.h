#pragma once

#include <string>

/**
 * @brief SPMM 投资者商品群风险及保证金。
 */
class AsterSpmmGroupMargin
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterSpmmGroupMargin();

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
     * @brief 获取商品群标识。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& commodityGroupId() const noexcept;

    /**
     * @brief 复制商品群标识。
     *
     * @param commodityGroupId 商品群标识。
     */
    void setCommodityGroupId(const std::string& commodityGroupId);

    /**
     * @brief 获取优惠仓位应收保证金。
     *
     * @return 优惠仓位应收保证金，未提供时为 NaN。
     */
    double marginBeforeDiscount() const noexcept;

    /**
     * @brief 设置优惠仓位应收保证金。
     *
     * @param marginBeforeDiscount 优惠仓位应收保证金。
     */
    void setMarginBeforeDiscount(double marginBeforeDiscount) noexcept;

    /**
     * @brief 获取不优惠仓位应收保证金。
     *
     * @return 不优惠仓位应收保证金，未提供时为 NaN。
     */
    double marginNoDiscount() const noexcept;

    /**
     * @brief 设置不优惠仓位应收保证金。
     *
     * @param marginNoDiscount 不优惠仓位应收保证金。
     */
    void setMarginNoDiscount(double marginNoDiscount) noexcept;

    /**
     * @brief 获取多头风险。
     *
     * @return 多头风险，未提供时为 NaN。
     */
    double longRisk() const noexcept;

    /**
     * @brief 设置多头风险。
     *
     * @param longRisk 多头风险。
     */
    void setLongRisk(double longRisk) noexcept;

    /**
     * @brief 获取空头风险。
     *
     * @return 空头风险，未提供时为 NaN。
     */
    double shortRisk() const noexcept;

    /**
     * @brief 设置空头风险。
     *
     * @param shortRisk 空头风险。
     */
    void setShortRisk(double shortRisk) noexcept;

    /**
     * @brief 获取商品群平仓冻结保证金。
     *
     * @return 商品群平仓冻结保证金，未提供时为 NaN。
     */
    double closeFrozenMargin() const noexcept;

    /**
     * @brief 设置商品群平仓冻结保证金。
     *
     * @param closeFrozenMargin 商品群平仓冻结保证金。
     */
    void setCloseFrozenMargin(double closeFrozenMargin) noexcept;

    /**
     * @brief 获取SPMM跨品种优惠系数。
     *
     * @return SPMM跨品种优惠系数，未提供时为 NaN。
     */
    double interCommodityRate() const noexcept;

    /**
     * @brief 设置SPMM跨品种优惠系数。
     *
     * @param interCommodityRate SPMM跨品种优惠系数。
     */
    void setInterCommodityRate(double interCommodityRate) noexcept;

    /**
     * @brief 获取商品群最小保证金比例。
     *
     * @return 商品群最小保证金比例，未提供时为 NaN。
     */
    double minimumMarginRatio() const noexcept;

    /**
     * @brief 设置商品群最小保证金比例。
     *
     * @param minimumMarginRatio 商品群最小保证金比例。
     */
    void setMinimumMarginRatio(double minimumMarginRatio) noexcept;

    /**
     * @brief 获取投资者保证金和交易所保证金的比例。
     *
     * @return 投资者保证金和交易所保证金的比例，未提供时为 NaN。
     */
    double adjustRatio() const noexcept;

    /**
     * @brief 设置投资者保证金和交易所保证金的比例。
     *
     * @param adjustRatio 投资者保证金和交易所保证金的比例。
     */
    void setAdjustRatio(double adjustRatio) noexcept;

    /**
     * @brief 获取SPMM品种内优惠汇总。
     *
     * @return SPMM品种内优惠汇总，未提供时为 NaN。
     */
    double intraCommodityDiscount() const noexcept;

    /**
     * @brief 设置SPMM品种内优惠汇总。
     *
     * @param intraCommodityDiscount SPMM品种内优惠汇总。
     */
    void setIntraCommodityDiscount(double intraCommodityDiscount) noexcept;

    /**
     * @brief 获取SPMM跨品种优惠。
     *
     * @return SPMM跨品种优惠，未提供时为 NaN。
     */
    double interCommodityDiscount() const noexcept;

    /**
     * @brief 设置SPMM跨品种优惠。
     *
     * @param interCommodityDiscount SPMM跨品种优惠。
     */
    void setInterCommodityDiscount(double interCommodityDiscount) noexcept;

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
    double investorMargin() const noexcept;

    /**
     * @brief 设置投资者保证金。
     *
     * @param investorMargin 投资者保证金。
     */
    void setInvestorMargin(double investorMargin) noexcept;

    /**
     * @brief 获取冻结的手续费。
     *
     * @return 冻结的手续费，未提供时为 NaN。
     */
    double frozenCommission() const noexcept;

    /**
     * @brief 设置冻结的手续费。
     *
     * @param frozenCommission 冻结的手续费。
     */
    void setFrozenCommission(double frozenCommission) noexcept;

    /**
     * @brief 获取手续费。
     *
     * @return 手续费，未提供时为 NaN。
     */
    double commission() const noexcept;

    /**
     * @brief 设置手续费。
     *
     * @param commission 手续费。
     */
    void setCommission(double commission) noexcept;

    /**
     * @brief 获取冻结的资金。
     *
     * @return 冻结的资金，未提供时为 NaN。
     */
    double frozenCash() const noexcept;

    /**
     * @brief 设置冻结的资金。
     *
     * @param frozenCash 冻结的资金。
     */
    void setFrozenCash(double frozenCash) noexcept;

    /**
     * @brief 获取资金差额。
     *
     * @return 资金差额，未提供时为 NaN。
     */
    double cashIn() const noexcept;

    /**
     * @brief 设置资金差额。
     *
     * @param cashIn 资金差额。
     */
    void setCashIn(double cashIn) noexcept;

    /**
     * @brief 获取行权冻结资金。
     *
     * @return 行权冻结资金，未提供时为 NaN。
     */
    double strikeFrozenMargin() const noexcept;

    /**
     * @brief 设置行权冻结资金。
     *
     * @param strikeFrozenMargin 行权冻结资金。
     */
    void setStrikeFrozenMargin(double strikeFrozenMargin) noexcept;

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
    std::string m_commodityGroupId; ///< 商品群标识。
    double m_marginBeforeDiscount; ///< 优惠仓位应收保证金。
    double m_marginNoDiscount; ///< 不优惠仓位应收保证金。
    double m_longRisk; ///< 多头风险。
    double m_shortRisk; ///< 空头风险。
    double m_closeFrozenMargin; ///< 商品群平仓冻结保证金。
    double m_interCommodityRate; ///< SPMM跨品种优惠系数。
    double m_minimumMarginRatio; ///< 商品群最小保证金比例。
    double m_adjustRatio; ///< 投资者保证金和交易所保证金的比例。
    double m_intraCommodityDiscount; ///< SPMM品种内优惠汇总。
    double m_interCommodityDiscount; ///< SPMM跨品种优惠。
    double m_exchangeMargin; ///< 交易所保证金。
    double m_investorMargin; ///< 投资者保证金。
    double m_frozenCommission; ///< 冻结的手续费。
    double m_commission; ///< 手续费。
    double m_frozenCash; ///< 冻结的资金。
    double m_cashIn; ///< 资金差额。
    double m_strikeFrozenMargin; ///< 行权冻结资金。
};
