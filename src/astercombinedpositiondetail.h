#pragma once

#include <string>

#include "asterdate.h"
#include "astertypedef.h"

/**
 * @brief 组合持仓的单腿成交明细。
 */
class AsterCombinedPositionDetail
{
public:
    /**
     * @brief 创建空记录。
     */
    AsterCombinedPositionDetail();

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
     * @brief 获取组合成交编号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& combinationTradeId() const noexcept;

    /**
     * @brief 复制组合成交编号。
     *
     * @param combinationTradeId 组合成交编号。
     */
    void setCombinationTradeId(const std::string& combinationTradeId);

    /**
     * @brief 获取单腿成交编号。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& tradeId() const noexcept;

    /**
     * @brief 复制单腿成交编号。
     *
     * @param tradeId 单腿成交编号。
     */
    void setTradeId(const std::string& tradeId);

    /**
     * @brief 获取成交组号。
     *
     * @return 成交组号。
     */
    int tradeGroupId() const noexcept;

    /**
     * @brief 设置成交组号。
     *
     * @param tradeGroupId 成交组号。
     */
    void setTradeGroupId(int tradeGroupId) noexcept;

    /**
     * @brief 获取单腿编号。
     *
     * @return 单腿编号。
     */
    int legId() const noexcept;

    /**
     * @brief 设置单腿编号。
     *
     * @param legId 单腿编号。
     */
    void setLegId(int legId) noexcept;

    /**
     * @brief 获取单腿乘数。
     *
     * @return 单腿乘数。
     */
    int legMultiple() const noexcept;

    /**
     * @brief 设置单腿乘数。
     *
     * @param legMultiple 单腿乘数。
     */
    void setLegMultiple(int legMultiple) noexcept;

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
     * @brief 获取买卖方向。
     *
     * @return 买卖方向。
     */
    Aster::Direction direction() const noexcept;

    /**
     * @brief 设置买卖方向。
     *
     * @param direction 买卖方向。
     */
    void setDirection(Aster::Direction direction) noexcept;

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
     * @brief 获取开仓日期。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterDate& openDate() const noexcept;

    /**
     * @brief 复制开仓日期。
     *
     * @param openDate 开仓日期。
     */
    void setOpenDate(const AsterDate& openDate) noexcept;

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
     * @brief 获取按金额保证金率。
     *
     * @return 按金额保证金率，未提供时为 NaN。
     */
    double marginRateByMoney() const noexcept;

    /**
     * @brief 设置按金额保证金率。
     *
     * @param marginRateByMoney 按金额保证金率。
     */
    void setMarginRateByMoney(double marginRateByMoney) noexcept;

    /**
     * @brief 获取每手保证金。
     *
     * @return 每手保证金，未提供时为 NaN。
     */
    double marginRateByVolume() const noexcept;

    /**
     * @brief 设置每手保证金。
     *
     * @param marginRateByVolume 每手保证金。
     */
    void setMarginRateByVolume(double marginRateByVolume) noexcept;

    /**
     * @brief 检查组合及单腿成交标识、腿乘数、方向与日期，无需开仓价格。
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
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_instrumentCode; ///< 标准合约代码。
    std::string m_nativeInstrumentCode; ///< 柜台原生合约代码。
    std::string m_combinationInstrumentCode; ///< 组合合约代码。
    std::string m_combinationTradeId; ///< 组合成交编号。
    std::string m_tradeId; ///< 单腿成交编号。
    int m_tradeGroupId; ///< 成交组号。
    int m_legId; ///< 单腿编号。
    int m_legMultiple; ///< 单腿乘数。
    int m_volume; ///< 持仓量。
    Aster::Direction m_direction; ///< 买卖方向。
    Aster::HedgeFlag m_hedgeFlag; ///< 投保标志。
    AsterDate m_tradingDate; ///< 交易日。
    int m_settlementId; ///< 结算编号。
    AsterDate m_openDate; ///< 开仓日期。
    double m_margin; ///< 投资者保证金。
    double m_exchangeMargin; ///< 交易所保证金。
    double m_marginRateByMoney; ///< 按金额保证金率。
    double m_marginRateByVolume; ///< 每手保证金。
};
