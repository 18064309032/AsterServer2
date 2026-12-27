#pragma once

#include <string>

/**
 * @brief SPMM 投资者商品组风险及保证金。
 */
class AsterSpmmCommodityMargin
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterSpmmCommodityMargin();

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
     * @brief 获取商品组代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& commodityId() const noexcept;

    /**
     * @brief 复制商品组代码。
     *
     * @param commodityId 商品组代码。
     */
    void setCommodityId(const std::string& commodityId);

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
     * @brief 获取多头实仓风险。
     *
     * @return 多头实仓风险，未提供时为 NaN。
     */
    double longPositionRisk() const noexcept;

    /**
     * @brief 设置多头实仓风险。
     *
     * @param longPositionRisk 多头实仓风险。
     */
    void setLongPositionRisk(double longPositionRisk) noexcept;

    /**
     * @brief 获取多头开仓冻结风险。
     *
     * @return 多头开仓冻结风险，未提供时为 NaN。
     */
    double longOpenFrozenRisk() const noexcept;

    /**
     * @brief 设置多头开仓冻结风险。
     *
     * @param longOpenFrozenRisk 多头开仓冻结风险。
     */
    void setLongOpenFrozenRisk(double longOpenFrozenRisk) noexcept;

    /**
     * @brief 获取多头被平冻结风险。
     *
     * @return 多头被平冻结风险，未提供时为 NaN。
     */
    double longCloseFrozenRisk() const noexcept;

    /**
     * @brief 设置多头被平冻结风险。
     *
     * @param longCloseFrozenRisk 多头被平冻结风险。
     */
    void setLongCloseFrozenRisk(double longCloseFrozenRisk) noexcept;

    /**
     * @brief 获取空头实仓风险。
     *
     * @return 空头实仓风险，未提供时为 NaN。
     */
    double shortPositionRisk() const noexcept;

    /**
     * @brief 设置空头实仓风险。
     *
     * @param shortPositionRisk 空头实仓风险。
     */
    void setShortPositionRisk(double shortPositionRisk) noexcept;

    /**
     * @brief 获取空头开仓冻结风险。
     *
     * @return 空头开仓冻结风险，未提供时为 NaN。
     */
    double shortOpenFrozenRisk() const noexcept;

    /**
     * @brief 设置空头开仓冻结风险。
     *
     * @param shortOpenFrozenRisk 空头开仓冻结风险。
     */
    void setShortOpenFrozenRisk(double shortOpenFrozenRisk) noexcept;

    /**
     * @brief 获取空头被平冻结风险。
     *
     * @return 空头被平冻结风险，未提供时为 NaN。
     */
    double shortCloseFrozenRisk() const noexcept;

    /**
     * @brief 设置空头被平冻结风险。
     *
     * @param shortCloseFrozenRisk 空头被平冻结风险。
     */
    void setShortCloseFrozenRisk(double shortCloseFrozenRisk) noexcept;

    /**
     * @brief 获取SPMM品种内跨期优惠系数。
     *
     * @return SPMM品种内跨期优惠系数，未提供时为 NaN。
     */
    double intraCommodityRate() const noexcept;

    /**
     * @brief 设置SPMM品种内跨期优惠系数。
     *
     * @param intraCommodityRate SPMM品种内跨期优惠系数。
     */
    void setIntraCommodityRate(double intraCommodityRate) noexcept;

    /**
     * @brief 获取SPMM期权优惠系数。
     *
     * @return SPMM期权优惠系数，未提供时为 NaN。
     */
    double optionDiscountRate() const noexcept;

    /**
     * @brief 设置SPMM期权优惠系数。
     *
     * @param optionDiscountRate SPMM期权优惠系数。
     */
    void setOptionDiscountRate(double optionDiscountRate) noexcept;

    /**
     * @brief 获取实仓对冲优惠金额。
     *
     * @return 实仓对冲优惠金额，未提供时为 NaN。
     */
    double positionDiscount() const noexcept;

    /**
     * @brief 设置实仓对冲优惠金额。
     *
     * @param positionDiscount 实仓对冲优惠金额。
     */
    void setPositionDiscount(double positionDiscount) noexcept;

    /**
     * @brief 获取开仓报单对冲优惠金额。
     *
     * @return 开仓报单对冲优惠金额，未提供时为 NaN。
     */
    double openFrozenDiscount() const noexcept;

    /**
     * @brief 设置开仓报单对冲优惠金额。
     *
     * @param openFrozenDiscount 开仓报单对冲优惠金额。
     */
    void setOpenFrozenDiscount(double openFrozenDiscount) noexcept;

    /**
     * @brief 获取净风险。
     *
     * @return 净风险，未提供时为 NaN。
     */
    double netRisk() const noexcept;

    /**
     * @brief 设置净风险。
     *
     * @param netRisk 净风险。
     */
    void setNetRisk(double netRisk) noexcept;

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
    std::string m_commodityId; ///< 商品组代码。
    double m_marginBeforeDiscount; ///< 优惠仓位应收保证金。
    double m_marginNoDiscount; ///< 不优惠仓位应收保证金。
    double m_longPositionRisk; ///< 多头实仓风险。
    double m_longOpenFrozenRisk; ///< 多头开仓冻结风险。
    double m_longCloseFrozenRisk; ///< 多头被平冻结风险。
    double m_shortPositionRisk; ///< 空头实仓风险。
    double m_shortOpenFrozenRisk; ///< 空头开仓冻结风险。
    double m_shortCloseFrozenRisk; ///< 空头被平冻结风险。
    double m_intraCommodityRate; ///< SPMM品种内跨期优惠系数。
    double m_optionDiscountRate; ///< SPMM期权优惠系数。
    double m_positionDiscount; ///< 实仓对冲优惠金额。
    double m_openFrozenDiscount; ///< 开仓报单对冲优惠金额。
    double m_netRisk; ///< 净风险。
    double m_closeFrozenMargin; ///< 平仓冻结保证金。
    double m_frozenCommission; ///< 冻结的手续费。
    double m_commission; ///< 手续费。
    double m_frozenCash; ///< 冻结的资金。
    double m_cashIn; ///< 资金差额。
    double m_strikeFrozenMargin; ///< 行权冻结资金。
};
