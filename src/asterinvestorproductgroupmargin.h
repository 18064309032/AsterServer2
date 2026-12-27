#pragma once

#include <string>

#include "asterdate.h"
#include "astertypedef.h"

/**
 * @brief 投资者品种组保证金、折抵和盈亏明细。
 */
class AsterInvestorProductGroupMargin
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterInvestorProductGroupMargin();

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
     * @brief 获取品种组代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& productGroupId() const noexcept;

    /**
     * @brief 复制品种组代码。
     *
     * @param productGroupId 品种组代码。
     */
    void setProductGroupId(const std::string& productGroupId);

    /**
     * @brief 获取交易日。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterDate& tradingDate() const noexcept;

    /**
     * @brief 复制交易日。
     *
     * @param tradingDate 交易日。
     */
    void setTradingDate(const AsterDate& tradingDate) noexcept;

    /**
     * @brief 获取结算编号。
     *
     * @return 结算编号。
     */
    int settlementId() const noexcept;

    /**
     * @brief 设置结算编号。
     *
     * @param settlementId 结算编号。
     */
    void setSettlementId(int settlementId) noexcept;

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
     * @brief 获取冻结的保证金。
     *
     * @return 冻结的保证金，未提供时为 NaN。
     */
    double frozenMargin() const noexcept;

    /**
     * @brief 设置冻结的保证金。
     *
     * @param frozenMargin 冻结的保证金。
     */
    void setFrozenMargin(double frozenMargin) noexcept;

    /**
     * @brief 获取多头冻结的保证金。
     *
     * @return 多头冻结的保证金，未提供时为 NaN。
     */
    double longFrozenMargin() const noexcept;

    /**
     * @brief 设置多头冻结的保证金。
     *
     * @param longFrozenMargin 多头冻结的保证金。
     */
    void setLongFrozenMargin(double longFrozenMargin) noexcept;

    /**
     * @brief 获取空头冻结的保证金。
     *
     * @return 空头冻结的保证金，未提供时为 NaN。
     */
    double shortFrozenMargin() const noexcept;

    /**
     * @brief 设置空头冻结的保证金。
     *
     * @param shortFrozenMargin 空头冻结的保证金。
     */
    void setShortFrozenMargin(double shortFrozenMargin) noexcept;

    /**
     * @brief 获取占用的保证金。
     *
     * @return 占用的保证金，未提供时为 NaN。
     */
    double margin() const noexcept;

    /**
     * @brief 设置占用的保证金。
     *
     * @param margin 占用的保证金。
     */
    void setMargin(double margin) noexcept;

    /**
     * @brief 获取多头保证金。
     *
     * @return 多头保证金，未提供时为 NaN。
     */
    double longMargin() const noexcept;

    /**
     * @brief 设置多头保证金。
     *
     * @param longMargin 多头保证金。
     */
    void setLongMargin(double longMargin) noexcept;

    /**
     * @brief 获取空头保证金。
     *
     * @return 空头保证金，未提供时为 NaN。
     */
    double shortMargin() const noexcept;

    /**
     * @brief 设置空头保证金。
     *
     * @param shortMargin 空头保证金。
     */
    void setShortMargin(double shortMargin) noexcept;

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
     * @brief 获取交易所多头保证金。
     *
     * @return 交易所多头保证金，未提供时为 NaN。
     */
    double longExchangeMargin() const noexcept;

    /**
     * @brief 设置交易所多头保证金。
     *
     * @param longExchangeMargin 交易所多头保证金。
     */
    void setLongExchangeMargin(double longExchangeMargin) noexcept;

    /**
     * @brief 获取交易所空头保证金。
     *
     * @return 交易所空头保证金，未提供时为 NaN。
     */
    double shortExchangeMargin() const noexcept;

    /**
     * @brief 设置交易所空头保证金。
     *
     * @param shortExchangeMargin 交易所空头保证金。
     */
    void setShortExchangeMargin(double shortExchangeMargin) noexcept;

    /**
     * @brief 获取平仓盈亏。
     *
     * @return 平仓盈亏，未提供时为 NaN。
     */
    double closeProfit() const noexcept;

    /**
     * @brief 设置平仓盈亏。
     *
     * @param closeProfit 平仓盈亏。
     */
    void setCloseProfit(double closeProfit) noexcept;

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
     * @brief 获取持仓盈亏。
     *
     * @return 持仓盈亏，未提供时为 NaN。
     */
    double positionProfit() const noexcept;

    /**
     * @brief 设置持仓盈亏。
     *
     * @param positionProfit 持仓盈亏。
     */
    void setPositionProfit(double positionProfit) noexcept;

    /**
     * @brief 获取折抵总金额。
     *
     * @return 折抵总金额，未提供时为 NaN。
     */
    double offsetAmount() const noexcept;

    /**
     * @brief 设置折抵总金额。
     *
     * @param offsetAmount 折抵总金额。
     */
    void setOffsetAmount(double offsetAmount) noexcept;

    /**
     * @brief 获取多头折抵总金额。
     *
     * @return 多头折抵总金额，未提供时为 NaN。
     */
    double longOffsetAmount() const noexcept;

    /**
     * @brief 设置多头折抵总金额。
     *
     * @param longOffsetAmount 多头折抵总金额。
     */
    void setLongOffsetAmount(double longOffsetAmount) noexcept;

    /**
     * @brief 获取空头折抵总金额。
     *
     * @return 空头折抵总金额，未提供时为 NaN。
     */
    double shortOffsetAmount() const noexcept;

    /**
     * @brief 设置空头折抵总金额。
     *
     * @param shortOffsetAmount 空头折抵总金额。
     */
    void setShortOffsetAmount(double shortOffsetAmount) noexcept;

    /**
     * @brief 获取交易所折抵总金额。
     *
     * @return 交易所折抵总金额，未提供时为 NaN。
     */
    double exchangeOffsetAmount() const noexcept;

    /**
     * @brief 设置交易所折抵总金额。
     *
     * @param exchangeOffsetAmount 交易所折抵总金额。
     */
    void setExchangeOffsetAmount(double exchangeOffsetAmount) noexcept;

    /**
     * @brief 获取交易所多头折抵总金额。
     *
     * @return 交易所多头折抵总金额，未提供时为 NaN。
     */
    double longExchangeOffsetAmount() const noexcept;

    /**
     * @brief 设置交易所多头折抵总金额。
     *
     * @param longExchangeOffsetAmount 交易所多头折抵总金额。
     */
    void setLongExchangeOffsetAmount(double longExchangeOffsetAmount) noexcept;

    /**
     * @brief 获取交易所空头折抵总金额。
     *
     * @return 交易所空头折抵总金额，未提供时为 NaN。
     */
    double shortExchangeOffsetAmount() const noexcept;

    /**
     * @brief 设置交易所空头折抵总金额。
     *
     * @param shortExchangeOffsetAmount 交易所空头折抵总金额。
     */
    void setShortExchangeOffsetAmount(double shortExchangeOffsetAmount) noexcept;

    /**
     * @brief 检查交易日、品种组及占用保证金，盈亏和资金差额允许为负。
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
     * @brief 检查可缺省的保证金、抵扣金额或费率。
     *
     * @param value 未提供时为 NaN。
     *
     * @return 数值缺省或为非负有限值时为真。
     */
    static bool isNonNegativeOrMissing(double value) noexcept;

private:
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_investorId; ///< 投资者代码。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_productGroupId; ///< 品种组代码。
    AsterDate m_tradingDate; ///< 交易日。
    int m_settlementId; ///< 结算编号。
    Aster::HedgeFlag m_hedgeFlag; ///< 投保标志。
    double m_frozenMargin; ///< 冻结的保证金。
    double m_longFrozenMargin; ///< 多头冻结的保证金。
    double m_shortFrozenMargin; ///< 空头冻结的保证金。
    double m_margin; ///< 占用的保证金。
    double m_longMargin; ///< 多头保证金。
    double m_shortMargin; ///< 空头保证金。
    double m_exchangeMargin; ///< 交易所保证金。
    double m_longExchangeMargin; ///< 交易所多头保证金。
    double m_shortExchangeMargin; ///< 交易所空头保证金。
    double m_closeProfit; ///< 平仓盈亏。
    double m_frozenCommission; ///< 冻结的手续费。
    double m_commission; ///< 手续费。
    double m_frozenCash; ///< 冻结的资金。
    double m_cashIn; ///< 资金差额。
    double m_positionProfit; ///< 持仓盈亏。
    double m_offsetAmount; ///< 折抵总金额。
    double m_longOffsetAmount; ///< 多头折抵总金额。
    double m_shortOffsetAmount; ///< 空头折抵总金额。
    double m_exchangeOffsetAmount; ///< 交易所折抵总金额。
    double m_longExchangeOffsetAmount; ///< 交易所多头折抵总金额。
    double m_shortExchangeOffsetAmount; ///< 交易所空头折抵总金额。
};
