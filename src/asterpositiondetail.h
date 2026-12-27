#pragma once

#include <string>

#include "asterdate.h"
#include "astertypedef.h"

/**
 * @brief 一条开仓成交对应的持仓明细。缺失浮点字段为 NaN，已平仓的记录可保留盈亏。
 */
class AsterPositionDetail
{
public:
    enum class SpecialType
    {
        Unknown, ///< 未知。
        Common,  ///< 普通持仓明细。
        TAS      ///< TAS 合约成交产生的标的合约持仓明细。
    };

public:
    /**
     * @brief 创建标识为空、数量为零、枚举未知的空明细。
     */
    AsterPositionDetail();

public:
    /**
     * @brief 获取经纪公司代码。
     *
     * @return 本明细持有的只读字符串引用。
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
     * @return 本明细持有的只读字符串引用。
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
     * @return 本明细持有的只读字符串引用。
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
     * @return 本明细持有的只读字符串引用。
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
     * @return 本明细持有的只读字符串引用。
     */
    const std::string& investUnitId() const noexcept;

    /**
     * @brief 设置投资单元代码。
     *
     * @param investUnitId 投资单元代码。
     */
    void setInvestUnitId(const std::string& investUnitId);

    /**
     * @brief 获取组合合约编码。
     *
     * @return 本明细持有的只读字符串引用。
     */
    const std::string& combinationInstrumentCode() const noexcept;

    /**
     * @brief 设置组合合约编码。
     *
     * @param combinationInstrumentCode 组合合约编码。
     */
    void setCombinationInstrumentCode(const std::string& combinationInstrumentCode);

    /**
     * @brief 获取开仓成交编号。
     *
     * @return 本明细持有的只读字符串引用。
     */
    const std::string& tradeId() const noexcept;

    /**
     * @brief 设置开仓成交编号。
     *
     * @param tradeId 开仓成交编号。
     */
    void setTradeId(const std::string& tradeId);

    /**
     * @brief 获取开仓买卖方向。
     *
     * @return 开仓买卖方向。
     */
    Aster::Direction direction() const noexcept;

    /**
     * @brief 设置开仓买卖方向。
     *
     * @param direction 开仓买卖方向。
     */
    void setDirection(Aster::Direction direction) noexcept;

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
     * @brief 获取成交类型。
     *
     * @return 成交类型。
     */
    Aster::TradeType tradeType() const noexcept;

    /**
     * @brief 设置成交类型。
     *
     * @param tradeType 成交类型。
     */
    void setTradeType(Aster::TradeType tradeType) noexcept;

    /**
     * @brief 获取特殊持仓类型。
     *
     * @return 特殊持仓类型。
     */
    SpecialType specialPositionType() const noexcept;

    /**
     * @brief 设置特殊持仓类型。
     *
     * @param specialPositionType 特殊持仓类型。
     */
    void setSpecialPositionType(SpecialType specialPositionType) noexcept;

    /**
     * @brief 获取开仓日期。
     *
     * @return 开仓日期。
     */
    AsterDate openDate() const noexcept;

    /**
     * @brief 设置开仓日期。
     *
     * @param openDate 开仓日期。
     */
    void setOpenDate(const AsterDate& openDate) noexcept;

    /**
     * @brief 获取开仓价。
     *
     * @return 开仓价，缺失时为 NaN。
     */
    double openPrice() const noexcept;

    /**
     * @brief 设置开仓价。
     *
     * @param openPrice 开仓价。
     */
    void setOpenPrice(double openPrice) noexcept;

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
     * @brief 获取先开先平剩余数量。
     *
     * @return 先开先平剩余数量。
     */
    int timeFirstVolume() const noexcept;

    /**
     * @brief 设置先开先平剩余数量。
     *
     * @param timeFirstVolume 先开先平剩余数量。
     */
    void setTimeFirstVolume(int timeFirstVolume) noexcept;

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
     * @brief 获取逐日盯市持仓盈亏。
     *
     * @return 逐日盯市持仓盈亏，缺失时为 NaN。
     */
    double positionProfitByDate() const noexcept;

    /**
     * @brief 设置逐日盯市持仓盈亏。
     *
     * @param positionProfitByDate 逐日盯市持仓盈亏。
     */
    void setPositionProfitByDate(double positionProfitByDate) noexcept;

    /**
     * @brief 获取逐笔对冲持仓盈亏。
     *
     * @return 逐笔对冲持仓盈亏，缺失时为 NaN。
     */
    double positionProfitByTrade() const noexcept;

    /**
     * @brief 设置逐笔对冲持仓盈亏。
     *
     * @param positionProfitByTrade 逐笔对冲持仓盈亏。
     */
    void setPositionProfitByTrade(double positionProfitByTrade) noexcept;

    /**
     * @brief 获取投资者保证金。
     *
     * @return 投资者保证金，缺失时为 NaN。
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
     * @brief 检查身份、开仓成交、日期及已填数值，允许特殊持仓类型未知和当前持仓为零。
     *
     * @return 标识完整、开仓价为正、分类与数量金额有效且开仓日期不晚于交易日时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查所有字段是否处于初始状态。
     *
     * @return 全部字段为默认值时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 按开仓买卖方向推导持仓方向。
     *
     * @return 买入为多头，卖出为空头，其他情况为未知。
     */
    Aster::PositionDirection positionDirection() const noexcept;

    /**
     * @brief 判断明细是否为多头。
     *
     * @return 满足条件时为真。
     */
    bool isLong() const noexcept;

    /**
     * @brief 判断明细是否为空头。
     *
     * @return 满足条件时为真。
     */
    bool isShort() const noexcept;

    /**
     * @brief 判断明细是否为投机。
     *
     * @return 满足条件时为真。
     */
    bool isSpeculation() const noexcept;

    /**
     * @brief 判断明细是否为套利。
     *
     * @return 满足条件时为真。
     */
    bool isArbitrage() const noexcept;

    /**
     * @brief 判断明细是否为套保。
     *
     * @return 满足条件时为真。
     */
    bool isHedge() const noexcept;

    /**
     * @brief 判断明细是否当前持仓数量大于零。
     *
     * @return 满足条件时为真。
     */
    bool hasPosition() const noexcept;

    /**
     * @brief 判断明细是否存在组合合约编码。
     *
     * @return 满足条件时为真。
     */
    bool isCombination() const noexcept;

    /**
     * @brief 判断明细是否为TAS 成交产生的持仓。
     *
     * @return 满足条件时为真。
     */
    bool isTas() const noexcept;

    /**
     * @brief 按逐日盯市口径合计平仓及持仓盈亏，不扣除手续费。
     *
     * @return 合计盈亏，数据缺失或结果非有限时返回 NaN。
     */
    double totalProfitByDate() const noexcept;

    /**
     * @brief 按逐笔对冲口径合计平仓及持仓盈亏，不扣除手续费。
     *
     * @return 合计盈亏，数据缺失或结果非有限时返回 NaN。
     */
    double totalProfitByTrade() const noexcept;

    /**
     * @brief 按普通线性期货公式计算当前剩余持仓的开仓成本。
     *
     * @param multiplier 正的合约乘数。
     *
     * @return 开仓价乘当前手数及乘数，输入无效或结果溢出时返回 NaN。
     */
    double openCost(int multiplier) const noexcept;

    /**
     * @brief 恢复为空明细，清除开仓资料及盈亏。
     */
    void clear();

private:
    /**
     * @brief 检查编号，允许保留前导空格。
     *
     * @param text 原始编号。
     *
     * @return 含非空白字符且无内嵌空字符时为真。
     */
    static bool hasText(const std::string& text) noexcept;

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
    std::string m_brokerId;                             ///< 经纪公司代码
    std::string m_investorId;                           ///< 投资者代码
    std::string m_exchangeCode;                         ///< 交易所编码
    std::string m_instrumentCode;                       ///< 标准合约编码
    std::string m_nativeInstrumentCode;                 ///< 原生合约编码
    std::string m_investUnitId;                         ///< 投资单元代码
    std::string m_combinationInstrumentCode;            ///< 组合合约编码
    std::string m_tradeId;                              ///< 开仓成交编号

    Aster::Direction m_direction;                       ///< 开仓买卖方向
    Aster::HedgeFlag m_hedgeFlag;                       ///< 投机套保标志
    Aster::TradeType m_tradeType;                       ///< 成交类型
    SpecialType m_specialPositionType;   ///< 特殊持仓类型

    AsterDate m_openDate;                               ///< 开仓日期
    double m_openPrice;                                 ///< 开仓价
    int m_volume;                                       ///< 当前持仓数量

    int m_closeVolume;                                  ///< 平仓数量
    double m_closeAmount;                               ///< 平仓金额
    int m_timeFirstVolume;                              ///< 先开先平剩余数量

    double m_closeProfitByDate;                         ///< 逐日盯市平仓盈亏
    double m_closeProfitByTrade;                        ///< 逐笔对冲平仓盈亏
    double m_positionProfitByDate;                      ///< 逐日盯市持仓盈亏
    double m_positionProfitByTrade;                     ///< 逐笔对冲持仓盈亏

    double m_margin;                                    ///< 投资者保证金
    double m_exchangeMargin;                            ///< 交易所保证金
    double m_marginRateByMoney;                         ///< 按金额计算的保证金率
    double m_marginRateByVolume;                        ///< 每手保证金

    double m_previousSettlementPrice;                   ///< 上次结算价
    double m_settlementPrice;                           ///< 本次结算价

    AsterDate m_tradingDate;                            ///< 交易日
    int m_settlementId;                                 ///< 结算编号
};
