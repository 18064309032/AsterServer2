#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief RCAMS 投资者组合产品风险及保证金。
 */
class AsterRcamsProductMargin
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterRcamsProductMargin();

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
     * @brief 获取产品组合代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& combinationProductCode() const noexcept;

    /**
     * @brief 复制产品组合代码。
     *
     * @param combinationProductCode 产品组合代码。
     */
    void setCombinationProductCode(const std::string& combinationProductCode);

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
     * @brief 获取商品群代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& productGroupId() const noexcept;

    /**
     * @brief 复制商品群代码。
     *
     * @param productGroupId 商品群代码。
     */
    void setProductGroupId(const std::string& productGroupId);

    /**
     * @brief 获取品种组合前风险。
     *
     * @return 品种组合前风险，未提供时为 NaN。
     */
    double riskBeforeDiscount() const noexcept;

    /**
     * @brief 设置品种组合前风险。
     *
     * @param riskBeforeDiscount 品种组合前风险。
     */
    void setRiskBeforeDiscount(double riskBeforeDiscount) noexcept;

    /**
     * @brief 获取同合约对冲风险。
     *
     * @return 同合约对冲风险，未提供时为 NaN。
     */
    double intraInstrumentRisk() const noexcept;

    /**
     * @brief 设置同合约对冲风险。
     *
     * @param intraInstrumentRisk 同合约对冲风险。
     */
    void setIntraInstrumentRisk(double intraInstrumentRisk) noexcept;

    /**
     * @brief 获取品种买持仓风险。
     *
     * @return 品种买持仓风险，未提供时为 NaN。
     */
    double buyPositionRisk() const noexcept;

    /**
     * @brief 设置品种买持仓风险。
     *
     * @param buyPositionRisk 品种买持仓风险。
     */
    void setBuyPositionRisk(double buyPositionRisk) noexcept;

    /**
     * @brief 获取品种卖持仓风险。
     *
     * @return 品种卖持仓风险，未提供时为 NaN。
     */
    double sellPositionRisk() const noexcept;

    /**
     * @brief 设置品种卖持仓风险。
     *
     * @param sellPositionRisk 品种卖持仓风险。
     */
    void setSellPositionRisk(double sellPositionRisk) noexcept;

    /**
     * @brief 获取品种内对冲风险。
     *
     * @return 品种内对冲风险，未提供时为 NaN。
     */
    double intraProductRisk() const noexcept;

    /**
     * @brief 设置品种内对冲风险。
     *
     * @param intraProductRisk 品种内对冲风险。
     */
    void setIntraProductRisk(double intraProductRisk) noexcept;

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
     * @brief 获取品种间对冲风险。
     *
     * @return 品种间对冲风险，未提供时为 NaN。
     */
    double interProductRisk() const noexcept;

    /**
     * @brief 设置品种间对冲风险。
     *
     * @param interProductRisk 品种间对冲风险。
     */
    void setInterProductRisk(double interProductRisk) noexcept;

    /**
     * @brief 获取空头期权风险调整。
     *
     * @return 空头期权风险调整，未提供时为 NaN。
     */
    double shortOptionRiskAdjustment() const noexcept;

    /**
     * @brief 设置空头期权风险调整。
     *
     * @param shortOptionRiskAdjustment 空头期权风险调整。
     */
    void setShortOptionRiskAdjustment(double shortOptionRiskAdjustment) noexcept;

    /**
     * @brief 获取空头期权权利金。
     *
     * @return 空头期权权利金，未提供时为 NaN。
     */
    double optionRoyalty() const noexcept;

    /**
     * @brief 设置空头期权权利金。
     *
     * @param optionRoyalty 空头期权权利金。
     */
    void setOptionRoyalty(double optionRoyalty) noexcept;

    /**
     * @brief 获取大边组合平仓冻结保证金。
     *
     * @return 大边组合平仓冻结保证金，未提供时为 NaN。
     */
    double largeSideCloseFrozenMargin() const noexcept;

    /**
     * @brief 设置大边组合平仓冻结保证金。
     *
     * @param largeSideCloseFrozenMargin 大边组合平仓冻结保证金。
     */
    void setLargeSideCloseFrozenMargin(double largeSideCloseFrozenMargin) noexcept;

    /**
     * @brief 获取策略组合平仓/行权冻结保证金。
     *
     * @return 策略组合平仓/行权冻结保证金，未提供时为 NaN。
     */
    double combinationCloseFrozenMargin() const noexcept;

    /**
     * @brief 设置策略组合平仓/行权冻结保证金。
     *
     * @param combinationCloseFrozenMargin 策略组合平仓/行权冻结保证金。
     */
    void setCombinationCloseFrozenMargin(double combinationCloseFrozenMargin) noexcept;

    /**
     * @brief 获取平仓/行权冻结保证金。
     *
     * @return 平仓/行权冻结保证金，未提供时为 NaN。
     */
    double closeFrozenMargin() const noexcept;

    /**
     * @brief 设置平仓/行权冻结保证金。
     *
     * @param closeFrozenMargin 平仓/行权冻结保证金。
     */
    void setCloseFrozenMargin(double closeFrozenMargin) noexcept;

    /**
     * @brief 获取大边组合开仓冻结保证金。
     *
     * @return 大边组合开仓冻结保证金，未提供时为 NaN。
     */
    double largeSideOpenFrozenMargin() const noexcept;

    /**
     * @brief 设置大边组合开仓冻结保证金。
     *
     * @param largeSideOpenFrozenMargin 大边组合开仓冻结保证金。
     */
    void setLargeSideOpenFrozenMargin(double largeSideOpenFrozenMargin) noexcept;

    /**
     * @brief 获取交割月期货开仓冻结保证金。
     *
     * @return 交割月期货开仓冻结保证金，未提供时为 NaN。
     */
    double deliveryOpenFrozenMargin() const noexcept;

    /**
     * @brief 设置交割月期货开仓冻结保证金。
     *
     * @param deliveryOpenFrozenMargin 交割月期货开仓冻结保证金。
     */
    void setDeliveryOpenFrozenMargin(double deliveryOpenFrozenMargin) noexcept;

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
     * @brief 获取投资者冻结保证金。
     *
     * @return 投资者冻结保证金，未提供时为 NaN。
     */
    double frozenMargin() const noexcept;

    /**
     * @brief 设置投资者冻结保证金。
     *
     * @param frozenMargin 投资者冻结保证金。
     */
    void setFrozenMargin(double frozenMargin) noexcept;

    /**
     * @brief 获取大边组合交易所持仓保证金。
     *
     * @return 大边组合交易所持仓保证金，未提供时为 NaN。
     */
    double largeSideExchangeMargin() const noexcept;

    /**
     * @brief 设置大边组合交易所持仓保证金。
     *
     * @param largeSideExchangeMargin 大边组合交易所持仓保证金。
     */
    void setLargeSideExchangeMargin(double largeSideExchangeMargin) noexcept;

    /**
     * @brief 获取交割月期货交易所持仓保证金。
     *
     * @return 交割月期货交易所持仓保证金，未提供时为 NaN。
     */
    double deliveryExchangeMargin() const noexcept;

    /**
     * @brief 设置交割月期货交易所持仓保证金。
     *
     * @param deliveryExchangeMargin 交割月期货交易所持仓保证金。
     */
    void setDeliveryExchangeMargin(double deliveryExchangeMargin) noexcept;

    /**
     * @brief 获取策略组合交易所保证金。
     *
     * @return 策略组合交易所保证金，未提供时为 NaN。
     */
    double combinationExchangeMargin() const noexcept;

    /**
     * @brief 设置策略组合交易所保证金。
     *
     * @param combinationExchangeMargin 策略组合交易所保证金。
     */
    void setCombinationExchangeMargin(double combinationExchangeMargin) noexcept;

    /**
     * @brief 获取交易所持仓保证金。
     *
     * @return 交易所持仓保证金，未提供时为 NaN。
     */
    double exchangeMargin() const noexcept;

    /**
     * @brief 设置交易所持仓保证金。
     *
     * @param exchangeMargin 交易所持仓保证金。
     */
    void setExchangeMargin(double exchangeMargin) noexcept;

    /**
     * @brief 获取投资者持仓保证金。
     *
     * @return 投资者持仓保证金，未提供时为 NaN。
     */
    double margin() const noexcept;

    /**
     * @brief 设置投资者持仓保证金。
     *
     * @param margin 投资者持仓保证金。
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
    std::string m_combinationProductCode; ///< 产品组合代码。
    Aster::HedgeFlag m_hedgeFlag; ///< 投保标志。
    std::string m_productGroupId; ///< 商品群代码。
    double m_riskBeforeDiscount; ///< 品种组合前风险。
    double m_intraInstrumentRisk; ///< 同合约对冲风险。
    double m_buyPositionRisk; ///< 品种买持仓风险。
    double m_sellPositionRisk; ///< 品种卖持仓风险。
    double m_intraProductRisk; ///< 品种内对冲风险。
    double m_netRisk; ///< 净风险。
    double m_interProductRisk; ///< 品种间对冲风险。
    double m_shortOptionRiskAdjustment; ///< 空头期权风险调整。
    double m_optionRoyalty; ///< 空头期权权利金。
    double m_largeSideCloseFrozenMargin; ///< 大边组合平仓冻结保证金。
    double m_combinationCloseFrozenMargin; ///< 策略组合平仓/行权冻结保证金。
    double m_closeFrozenMargin; ///< 平仓/行权冻结保证金。
    double m_largeSideOpenFrozenMargin; ///< 大边组合开仓冻结保证金。
    double m_deliveryOpenFrozenMargin; ///< 交割月期货开仓冻结保证金。
    double m_openFrozenMargin; ///< 开仓冻结保证金。
    double m_frozenMargin; ///< 投资者冻结保证金。
    double m_largeSideExchangeMargin; ///< 大边组合交易所持仓保证金。
    double m_deliveryExchangeMargin; ///< 交割月期货交易所持仓保证金。
    double m_combinationExchangeMargin; ///< 策略组合交易所保证金。
    double m_exchangeMargin; ///< 交易所持仓保证金。
    double m_margin; ///< 投资者持仓保证金。
};
