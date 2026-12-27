#pragma once

#include <string>

#include "asterdate.h"
#include "astertypedef.h"

/**
 * @brief 普通查询或风险结算的持仓回报，保留方向、套保标志和持仓日期类别。
 * 上日持仓独立于当前今仓和总持仓。未提供的浮点字段使用 NaN。
 */
class AsterPosition
{
public:
    enum class DateType
    {
        Unknown, ///< 未知。
        Today,   ///< 今日持仓。
        History  ///< 历史持仓。
    };

public:
    /**
     * @brief 创建标识为空、枚举未知、数量为零的空持仓。
     */
    AsterPosition();

public:
    /**
     * @brief 获取经纪公司代码。
     *
     * @return 本持仓对象持有的只读字符串引用。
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
     * @return 本持仓对象持有的只读字符串引用。
     */
    const std::string& investorId() const noexcept;

    /**
     * @brief 设置投资者代码。
     *
     * @param investorId 投资者代码。
     */
    void setInvestorId(const std::string& investorId);

    /**
     * @brief 获取交易所编码。
     *
     * @return 本持仓对象持有的只读字符串引用。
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
     * @return 本持仓对象持有的只读字符串引用。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 设置标准合约编码。
     *
     * @param instrumentCode 标准合约编码。
     */
    void setInstrumentCode(const std::string& instrumentCode);

    /**
     * @brief 获取原生合约编码。
     *
     * @return 对象持有的原生编码引用，未提供时为空。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 设置原生合约编码。
     *
     * @param nativeInstrumentCode 柜台返回的合约编码，允许为空，不改变标准编码。
     */
    void setNativeInstrumentCode(const std::string& nativeInstrumentCode);

    /**
     * @brief 获取投资单元代码。
     *
     * @return 本持仓对象持有的只读字符串引用。
     */
    const std::string& investUnitId() const noexcept;

    /**
     * @brief 设置投资单元代码。
     *
     * @param investUnitId 投资单元代码。
     */
    void setInvestUnitId(const std::string& investUnitId);

    /**
     * @brief 获取持仓方向。
     *
     * @return 持仓方向。
     */
    Aster::PositionDirection direction() const noexcept;

    /**
     * @brief 设置持仓方向。
     *
     * @param direction 持仓方向。
     */
    void setDirection(Aster::PositionDirection direction) noexcept;

    /**
     * @brief 获取投机套保标志。
     *
     * @return 投机套保标志。
     */
    Aster::HedgeFlag hedgeFlag() const noexcept;

    /**
     * @brief 设置投机套保标志。
     *
     * @param hedgeFlag 投机套保标志。
     */
    void setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept;

    /**
     * @brief 获取持仓日期类别。
     *
     * @return 持仓日期类别。
     */
    DateType positionDate() const noexcept;

    /**
     * @brief 设置持仓日期类别。
     *
     * @param positionDate 持仓日期类别。
     */
    void setPositionDate(DateType positionDate) noexcept;

    /**
     * @brief 获取当前持仓数量。
     *
     * @return 当前持仓数量。
     */
    int volume() const noexcept;

    /**
     * @brief 设置当前持仓数量。
     *
     * @param volume 当前持仓数量。
     */
    void setVolume(int volume) noexcept;

    /**
     * @brief 获取上日持仓数量。
     *
     * @return 上日持仓数量。
     */
    int yesterdayVolume() const noexcept;

    /**
     * @brief 设置上日持仓数量。
     *
     * @param yesterdayVolume 上日持仓数量。
     */
    void setYesterdayVolume(int yesterdayVolume) noexcept;

    /**
     * @brief 获取当前今仓数量。
     *
     * @return 当前今仓数量。
     */
    int todayVolume() const noexcept;

    /**
     * @brief 设置当前今仓数量。
     *
     * @param todayVolume 当前今仓数量。
     */
    void setTodayVolume(int todayVolume) noexcept;

    /**
     * @brief 获取开仓数量。
     *
     * @return 开仓数量。
     */
    int openVolume() const noexcept;

    /**
     * @brief 设置开仓数量。
     *
     * @param openVolume 开仓数量。
     */
    void setOpenVolume(int openVolume) noexcept;

    /**
     * @brief 获取平仓数量。
     *
     * @return 平仓数量。
     */
    int closeVolume() const noexcept;

    /**
     * @brief 设置平仓数量。
     *
     * @param closeVolume 平仓数量。
     */
    void setCloseVolume(int closeVolume) noexcept;

    /**
     * @brief 获取多头冻结数量。
     *
     * @return 多头冻结数量。
     */
    int longFrozen() const noexcept;

    /**
     * @brief 设置多头冻结数量。
     *
     * @param longFrozen 多头冻结数量。
     */
    void setLongFrozen(int longFrozen) noexcept;

    /**
     * @brief 获取空头冻结数量。
     *
     * @return 空头冻结数量。
     */
    int shortFrozen() const noexcept;

    /**
     * @brief 设置空头冻结数量。
     *
     * @param shortFrozen 空头冻结数量。
     */
    void setShortFrozen(int shortFrozen) noexcept;

    /**
     * @brief 获取多头开仓冻结金额。
     *
     * @return 多头开仓冻结金额，缺失时为 NaN。
     */
    double longFrozenAmount() const noexcept;

    /**
     * @brief 设置多头开仓冻结金额。
     *
     * @param longFrozenAmount 多头开仓冻结金额。
     */
    void setLongFrozenAmount(double longFrozenAmount) noexcept;

    /**
     * @brief 获取空头开仓冻结金额。
     *
     * @return 空头开仓冻结金额，缺失时为 NaN。
     */
    double shortFrozenAmount() const noexcept;

    /**
     * @brief 设置空头开仓冻结金额。
     *
     * @param shortFrozenAmount 空头开仓冻结金额。
     */
    void setShortFrozenAmount(double shortFrozenAmount) noexcept;

    /**
     * @brief 获取冻结保证金。
     *
     * @return 冻结保证金，缺失时为 NaN。
     */
    double frozenMargin() const noexcept;

    /**
     * @brief 设置冻结保证金。
     *
     * @param frozenMargin 冻结保证金。
     */
    void setFrozenMargin(double frozenMargin) noexcept;

    /**
     * @brief 获取冻结资金。
     *
     * @return 冻结资金，缺失时为 NaN。
     */
    double frozenCash() const noexcept;

    /**
     * @brief 设置冻结资金。
     *
     * @param frozenCash 冻结资金。
     */
    void setFrozenCash(double frozenCash) noexcept;

    /**
     * @brief 获取冻结手续费。
     *
     * @return 冻结手续费，缺失时为 NaN。
     */
    double frozenCommission() const noexcept;

    /**
     * @brief 设置冻结手续费。
     *
     * @param frozenCommission 冻结手续费。
     */
    void setFrozenCommission(double frozenCommission) noexcept;

    /**
     * @brief 获取开仓金额。
     *
     * @return 开仓金额，缺失时为 NaN。
     */
    double openAmount() const noexcept;

    /**
     * @brief 设置开仓金额。
     *
     * @param openAmount 开仓金额。
     */
    void setOpenAmount(double openAmount) noexcept;

    /**
     * @brief 获取平仓金额。
     *
     * @return 平仓金额，缺失时为 NaN。
     */
    double closeAmount() const noexcept;

    /**
     * @brief 设置平仓金额。
     *
     * @param closeAmount 平仓金额。
     */
    void setCloseAmount(double closeAmount) noexcept;

    /**
     * @brief 获取开仓成本。
     *
     * @return 开仓成本，缺失时为 NaN。
     */
    double openCost() const noexcept;

    /**
     * @brief 设置开仓成本。
     *
     * @param openCost 开仓成本。
     */
    void setOpenCost(double openCost) noexcept;

    /**
     * @brief 获取持仓成本。
     *
     * @return 持仓成本，缺失时为 NaN。
     */
    double positionCost() const noexcept;

    /**
     * @brief 设置持仓成本。
     *
     * @param positionCost 持仓成本。
     */
    void setPositionCost(double positionCost) noexcept;

    /**
     * @brief 获取持仓成本差值。
     *
     * @return 持仓成本差值，缺失时为 NaN。
     */
    double positionCostOffset() const noexcept;

    /**
     * @brief 设置持仓成本差值。
     *
     * @param positionCostOffset 持仓成本差值。
     */
    void setPositionCostOffset(double positionCostOffset) noexcept;

    /**
     * @brief 获取上次占用的保证金。
     *
     * @return 上次占用的保证金，缺失时为 NaN。
     */
    double previousMargin() const noexcept;

    /**
     * @brief 设置上次占用的保证金。
     *
     * @param previousMargin 上次占用的保证金。
     */
    void setPreviousMargin(double previousMargin) noexcept;

    /**
     * @brief 获取占用的保证金。
     *
     * @return 占用的保证金，缺失时为 NaN。
     */
    double margin() const noexcept;

    /**
     * @brief 设置占用的保证金。
     *
     * @param margin 占用的保证金。
     */
    void setMargin(double margin) noexcept;

    /**
     * @brief 获取交易所保证金。
     *
     * @return 交易所保证金，缺失时为 NaN。
     */
    double exchangeMargin() const noexcept;

    /**
     * @brief 设置交易所保证金。
     *
     * @param exchangeMargin 交易所保证金。
     */
    void setExchangeMargin(double exchangeMargin) noexcept;

    /**
     * @brief 获取按金额计算的保证金率。
     *
     * @return 按金额计算的保证金率，缺失时为 NaN。
     */
    double marginRateByMoney() const noexcept;

    /**
     * @brief 设置按金额计算的保证金率。
     *
     * @param marginRateByMoney 按金额计算的保证金率。
     */
    void setMarginRateByMoney(double marginRateByMoney) noexcept;

    /**
     * @brief 获取每手保证金。
     *
     * @return 每手保证金，缺失时为 NaN。
     */
    double marginRateByVolume() const noexcept;

    /**
     * @brief 设置每手保证金。
     *
     * @param marginRateByVolume 每手保证金。
     */
    void setMarginRateByVolume(double marginRateByVolume) noexcept;

    /**
     * @brief 获取资金差额。
     *
     * @return 资金差额，缺失时为 NaN。
     */
    double cashIn() const noexcept;

    /**
     * @brief 设置资金差额。
     *
     * @param cashIn 资金差额。
     */
    void setCashIn(double cashIn) noexcept;

    /**
     * @brief 获取手续费。
     *
     * @return 手续费，缺失时为 NaN。
     */
    double commission() const noexcept;

    /**
     * @brief 设置手续费。
     *
     * @param commission 手续费。
     */
    void setCommission(double commission) noexcept;

    /**
     * @brief 获取平仓盈亏。
     *
     * @return 平仓盈亏，缺失时为 NaN。
     */
    double closeProfit() const noexcept;

    /**
     * @brief 设置平仓盈亏。
     *
     * @param closeProfit 平仓盈亏。
     */
    void setCloseProfit(double closeProfit) noexcept;

    /**
     * @brief 获取持仓盈亏。
     *
     * @return 持仓盈亏，缺失时为 NaN。
     */
    double positionProfit() const noexcept;

    /**
     * @brief 设置持仓盈亏。
     *
     * @param positionProfit 持仓盈亏。
     */
    void setPositionProfit(double positionProfit) noexcept;

    /**
     * @brief 获取逐日盯市平仓盈亏。
     *
     * @return 逐日盯市平仓盈亏，缺失时为 NaN。
     */
    double closeProfitByDate() const noexcept;

    /**
     * @brief 设置逐日盯市平仓盈亏。
     *
     * @param closeProfitByDate 逐日盯市平仓盈亏。
     */
    void setCloseProfitByDate(double closeProfitByDate) noexcept;

    /**
     * @brief 获取逐笔对冲平仓盈亏。
     *
     * @return 逐笔对冲平仓盈亏，缺失时为 NaN。
     */
    double closeProfitByTrade() const noexcept;

    /**
     * @brief 设置逐笔对冲平仓盈亏。
     *
     * @param closeProfitByTrade 逐笔对冲平仓盈亏。
     */
    void setCloseProfitByTrade(double closeProfitByTrade) noexcept;

    /**
     * @brief 获取上次结算价。
     *
     * @return 上次结算价，缺失时为 NaN。
     */
    double previousSettlementPrice() const noexcept;

    /**
     * @brief 设置上次结算价。
     *
     * @param previousSettlementPrice 上次结算价。
     */
    void setPreviousSettlementPrice(double previousSettlementPrice) noexcept;

    /**
     * @brief 获取本次结算价。
     *
     * @return 本次结算价，缺失时为 NaN。
     */
    double settlementPrice() const noexcept;

    /**
     * @brief 设置本次结算价。
     *
     * @param settlementPrice 本次结算价。
     */
    void setSettlementPrice(double settlementPrice) noexcept;

    /**
     * @brief 获取交易日。
     *
     * @return 交易日。
     */
    AsterDate tradingDate() const noexcept;

    /**
     * @brief 设置交易日。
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
     * @brief 获取组合持仓量。
     *
     * @return 组合持仓量。
     */
    int combinationVolume() const noexcept;

    /**
     * @brief 设置组合持仓量。
     *
     * @param combinationVolume 组合持仓量。
     */
    void setCombinationVolume(int combinationVolume) noexcept;

    /**
     * @brief 获取组合多头冻结量。
     *
     * @return 组合多头冻结量。
     */
    int combinationLongFrozen() const noexcept;

    /**
     * @brief 设置组合多头冻结量。
     *
     * @param combinationLongFrozen 组合多头冻结量。
     */
    void setCombinationLongFrozen(int combinationLongFrozen) noexcept;

    /**
     * @brief 获取组合空头冻结量。
     *
     * @return 组合空头冻结量。
     */
    int combinationShortFrozen() const noexcept;

    /**
     * @brief 设置组合空头冻结量。
     *
     * @param combinationShortFrozen 组合空头冻结量。
     */
    void setCombinationShortFrozen(int combinationShortFrozen) noexcept;

    /**
     * @brief 获取行权冻结量。
     *
     * @return 行权冻结量。
     */
    int strikeFrozen() const noexcept;

    /**
     * @brief 设置行权冻结量。
     *
     * @param strikeFrozen 行权冻结量。
     */
    void setStrikeFrozen(int strikeFrozen) noexcept;

    /**
     * @brief 获取行权冻结金额。
     *
     * @return 行权冻结金额，未提供时为 NaN。
     */
    double strikeFrozenAmount() const noexcept;

    /**
     * @brief 设置行权冻结金额。
     *
     * @param strikeFrozenAmount 行权冻结金额。
     */
    void setStrikeFrozenAmount(double strikeFrozenAmount) noexcept;

    /**
     * @brief 获取放弃行权冻结量。
     *
     * @return 放弃行权冻结量。
     */
    int abandonFrozen() const noexcept;

    /**
     * @brief 设置放弃行权冻结量。
     *
     * @param abandonFrozen 放弃行权冻结量。
     */
    void setAbandonFrozen(int abandonFrozen) noexcept;

    /**
     * @brief 获取昨仓行权冻结量。
     *
     * @return 昨仓行权冻结量。
     */
    int yesterdayStrikeFrozen() const noexcept;

    /**
     * @brief 设置昨仓行权冻结量。
     *
     * @param yesterdayStrikeFrozen 昨仓行权冻结量。
     */
    void setYesterdayStrikeFrozen(int yesterdayStrikeFrozen) noexcept;

    /**
     * @brief 获取TAS持仓量。
     *
     * @return TAS持仓量。
     */
    int tasVolume() const noexcept;

    /**
     * @brief 设置TAS持仓量。
     *
     * @param tasVolume TAS持仓量。
     */
    void setTasVolume(int tasVolume) noexcept;

    /**
     * @brief 获取TAS持仓成本。
     *
     * @return TAS持仓成本，未提供时为 NaN。
     */
    double tasPositionCost() const noexcept;

    /**
     * @brief 设置TAS持仓成本。
     *
     * @param tasPositionCost TAS持仓成本。
     */
    void setTasPositionCost(double tasPositionCost) noexcept;

    /**
     * @brief 检查标识、持仓分类、交易日和数量金额，允许持仓为零及盈亏为负。
     *
     * @return 必填资料完整且已填数值有效时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查所有字段是否为初始值，已平仓记录仍可保留盈亏。
     *
     * @return 全部字段为默认值时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 判断是否为多头。
     *
     * @return 对应分类匹配时为真。
     */
    bool isLong() const noexcept;

    /**
     * @brief 判断是否为空头。
     *
     * @return 对应分类匹配时为真。
     */
    bool isShort() const noexcept;

    /**
     * @brief 判断是否为净持仓。
     *
     * @return 对应分类匹配时为真。
     */
    bool isNet() const noexcept;

    /**
     * @brief 判断是否为今日持仓。
     *
     * @return 对应分类匹配时为真。
     */
    bool isToday() const noexcept;

    /**
     * @brief 判断是否为历史持仓。
     *
     * @return 对应分类匹配时为真。
     */
    bool isHistory() const noexcept;

    /**
     * @brief 判断是否为投机。
     *
     * @return 对应分类匹配时为真。
     */
    bool isSpeculation() const noexcept;

    /**
     * @brief 判断是否为套利。
     *
     * @return 对应分类匹配时为真。
     */
    bool isArbitrage() const noexcept;

    /**
     * @brief 判断是否为套保。
     *
     * @return 对应分类匹配时为真。
     */
    bool isHedge() const noexcept;

    /**
     * @brief 判断当前是否持仓。
     *
     * @return 持仓手数为正时为真。
     */
    bool hasPosition() const noexcept;

    /**
     * @brief 检查当前持仓的平仓冻结，不含资金冻结。
     *
     * @return 方向可判定且冻结量为正时为真。
     */
    bool hasFrozen() const noexcept;

    /**
     * @brief 多头取空头冻结量，空头取多头冻结量。
     *
     * @return 平仓冻结手数，净持仓、未知方向或负冻结量返回 -1。
     */
    int frozenVolume() const noexcept;

    /**
     * @brief 从当前持仓扣除对应方向的平仓冻结量。
     *
     * @return 可用手数，冻结量未知或数量矛盾时返回 -1。
     */
    int availableVolume() const noexcept;

    /**
     * @brief 按开仓成本和当前手数计算普通期货均价。
     *
     * @param multiplier 合约乘数。
     *
     * @return 开仓均价，成本缺失或无效、持仓或乘数非正时返回 NaN。
     */
    double openPrice(int multiplier) const noexcept;

    /**
     * @brief 按持仓成本和当前手数计算普通期货均价。
     *
     * @param multiplier 合约乘数。
     *
     * @return 持仓均价，成本缺失或无效、持仓或乘数非正时返回 NaN。
     */
    double positionPrice(int multiplier) const noexcept;

    /**
     * @brief 合计平仓盈亏与持仓盈亏，不扣除手续费。
     *
     * @return 盈亏合计，数据缺失或结果非有限时返回 NaN。
     */
    double totalProfit() const noexcept;

    /**
     * @brief 恢复为空持仓，清除标识及盈亏等全部字段。
     */
    void clear();

private:
    /**
     * @brief 检查持仓标识的格式。
     *
     * @param code 待检查的编码。
     *
     * @return 非空且不含 ASCII 空白和控制字符时为真。
     */
    static bool isValidCode(const std::string& code) noexcept;

    /**
     * @brief 检查可缺省的非负字段。
     *
     * @param value 待检查的字段。
     *
     * @return 值为 NaN 或有限非负数时为真。
     */
    static bool isNonNegativeOrMissing(double value) noexcept;

private:
    std::string m_brokerId;                    ///< 经纪公司代码
    std::string m_investorId;                  ///< 投资者代码
    std::string m_exchangeCode;                ///< 交易所编码
    std::string m_instrumentCode;              ///< 标准合约编码
    std::string m_nativeInstrumentCode;        ///< 原生合约编码
    std::string m_investUnitId;                ///< 投资单元代码

    Aster::PositionDirection m_direction;      ///< 持仓方向
    Aster::HedgeFlag m_hedgeFlag;              ///< 投机套保标志
    DateType m_positionDate;        ///< 持仓日期类别

    int m_volume;                              ///< 当前持仓数量
    int m_yesterdayVolume;                     ///< 上日持仓数量
    int m_todayVolume;                         ///< 当前今仓数量
    int m_openVolume;                          ///< 开仓数量
    int m_closeVolume;                         ///< 平仓数量

    int m_longFrozen;                          ///< 多头冻结数量
    int m_shortFrozen;                         ///< 空头冻结数量

    double m_longFrozenAmount;                 ///< 多头开仓冻结金额
    double m_shortFrozenAmount;                ///< 空头开仓冻结金额
    double m_frozenMargin;                     ///< 冻结保证金
    double m_frozenCash;                       ///< 冻结资金
    double m_frozenCommission;                 ///< 冻结手续费

    double m_openAmount;                       ///< 开仓金额
    double m_closeAmount;                      ///< 平仓金额
    double m_openCost;                         ///< 开仓成本
    double m_positionCost;                     ///< 持仓成本
    double m_positionCostOffset;               ///< 持仓成本差值

    double m_previousMargin;                   ///< 上次占用的保证金
    double m_margin;                           ///< 占用的保证金
    double m_exchangeMargin;                   ///< 交易所保证金
    double m_marginRateByMoney;                ///< 按金额计算的保证金率
    double m_marginRateByVolume;               ///< 每手保证金

    double m_cashIn;                           ///< 资金差额
    double m_commission;                       ///< 手续费
    double m_closeProfit;                      ///< 平仓盈亏
    double m_positionProfit;                   ///< 持仓盈亏
    double m_closeProfitByDate;                ///< 逐日盯市平仓盈亏
    double m_closeProfitByTrade;               ///< 逐笔对冲平仓盈亏

    double m_previousSettlementPrice;          ///< 上次结算价
    double m_settlementPrice;                  ///< 本次结算价

    AsterDate m_tradingDate;                   ///< 交易日
    int m_settlementId;                        ///< 结算编号

    int m_combinationVolume; ///< 组合持仓量。
    int m_combinationLongFrozen; ///< 组合多头冻结量。
    int m_combinationShortFrozen; ///< 组合空头冻结量。
    int m_strikeFrozen; ///< 行权冻结量。
    double m_strikeFrozenAmount; ///< 行权冻结金额。
    int m_abandonFrozen; ///< 放弃行权冻结量。
    int m_yesterdayStrikeFrozen; ///< 昨仓行权冻结量。
    int m_tasVolume; ///< TAS持仓量。
    double m_tasPositionCost; ///< TAS持仓成本。
};
