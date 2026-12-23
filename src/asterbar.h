#pragma once

#include <cstdint>
#include <string>

#include "asterdate.h"
#include "asterdatetime.h"
#include "asterinterval.h"

/**
 * @brief 单个合约在左闭右开区间内的 K 线。浮点字段缺失时为 NaN。
 * 成交量及成交额仅统计本周期，周期边界由调用方根据交易时间指定。
 */
class AsterBar
{
public:
    /**
     * @brief 创建未完成的空 K 线。
     */
    AsterBar();

public:
    /**
     * @brief 获取标准合约编码。
     *
     * @return 本对象持有的只读编码引用。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 设置标准合约编码。
     *
     * @param code 标准合约编码。
     */
    void setInstrumentCode(const std::string& code);

    /**
     * @brief 获取K线周期。
     *
     * @return K线周期。
     */
    AsterInterval interval() const noexcept;

    /**
     * @brief 设置K线周期。
     *
     * @param interval K线周期。
     */
    void setInterval(const AsterInterval& interval) noexcept;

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
     * @brief 获取开始时间（含）。
     *
     * @return 开始时间（含）。
     */
    AsterDateTime startTime() const;

    /**
     * @brief 设置开始时间（含）。
     *
     * @param startTime 开始时间（含）。
     */
    void setStartTime(const AsterDateTime& startTime);

    /**
     * @brief 获取结束时间（不含）。
     *
     * @return 结束时间（不含）。
     */
    AsterDateTime endTime() const;

    /**
     * @brief 设置结束时间（不含）。
     *
     * @param endTime 结束时间（不含）。
     */
    void setEndTime(const AsterDateTime& endTime);

    /**
     * @brief 获取开盘价。
     *
     * @return 开盘价，缺失时返回 NaN。
     */
    double openPrice() const noexcept;

    /**
     * @brief 设置开盘价。
     *
     * @param openPrice 开盘价。
     */
    void setOpenPrice(double openPrice) noexcept;

    /**
     * @brief 获取最高价。
     *
     * @return 最高价，缺失时返回 NaN。
     */
    double highPrice() const noexcept;

    /**
     * @brief 设置最高价。
     *
     * @param highPrice 最高价。
     */
    void setHighPrice(double highPrice) noexcept;

    /**
     * @brief 获取最低价。
     *
     * @return 最低价，缺失时返回 NaN。
     */
    double lowPrice() const noexcept;

    /**
     * @brief 设置最低价。
     *
     * @param lowPrice 最低价。
     */
    void setLowPrice(double lowPrice) noexcept;

    /**
     * @brief 获取收盘价。
     *
     * @return 收盘价，缺失时返回 NaN。
     */
    double closePrice() const noexcept;

    /**
     * @brief 设置收盘价。
     *
     * @param closePrice 收盘价。
     */
    void setClosePrice(double closePrice) noexcept;

    /**
     * @brief 获取上一根K线收盘价。
     *
     * @return 上一根K线收盘价，缺失时返回 NaN。
     */
    double previousClosePrice() const noexcept;

    /**
     * @brief 设置上一根K线收盘价。
     *
     * @param previousClosePrice 上一根K线收盘价。
     */
    void setPreviousClosePrice(double previousClosePrice) noexcept;

    /**
     * @brief 获取本次结算价。
     *
     * @return 本次结算价，缺失时返回 NaN。
     */
    double settlementPrice() const noexcept;

    /**
     * @brief 设置本次结算价。
     *
     * @param settlementPrice 本次结算价。
     */
    void setSettlementPrice(double settlementPrice) noexcept;

    /**
     * @brief 获取上次结算价。
     *
     * @return 上次结算价，缺失时返回 NaN。
     */
    double previousSettlementPrice() const noexcept;

    /**
     * @brief 设置上次结算价。
     *
     * @param previousSettlementPrice 上次结算价。
     */
    void setPreviousSettlementPrice(double previousSettlementPrice) noexcept;

    /**
     * @brief 获取本周期成交量。
     *
     * @return 本周期成交量。
     */
    std::int64_t volume() const noexcept;

    /**
     * @brief 设置本周期成交量。
     *
     * @param volume 本周期成交量。
     */
    void setVolume(std::int64_t volume) noexcept;

    /**
     * @brief 获取本周期成交额。
     *
     * @return 本周期成交额，缺失时返回 NaN。
     */
    double turnover() const noexcept;

    /**
     * @brief 设置本周期成交额。
     *
     * @param turnover 本周期成交额。
     */
    void setTurnover(double turnover) noexcept;

    /**
     * @brief 获取期末持仓量。
     *
     * @return 期末持仓量，缺失时返回 NaN。
     */
    double openInterest() const noexcept;

    /**
     * @brief 设置期末持仓量。
     *
     * @param openInterest 期末持仓量。
     */
    void setOpenInterest(double openInterest) noexcept;

    /**
     * @brief 获取上一根K线期末持仓量。
     *
     * @return 上一根K线期末持仓量，缺失时返回 NaN。
     */
    double previousOpenInterest() const noexcept;

    /**
     * @brief 设置上一根K线期末持仓量。
     *
     * @param previousOpenInterest 上一根K线期末持仓量。
     */
    void setPreviousOpenInterest(double previousOpenInterest) noexcept;

    /**
     * @brief 获取完成标志。
     *
     * @return 完成标志。
     */
    bool isCompleted() const noexcept;

    /**
     * @brief 设置完成标志。
     *
     * @param completed 完成标志。
     */
    void setCompleted(bool completed) noexcept;

    /**
     * @brief 检查合约编码、周期、交易日、时间边界、价格关系和非负统计量。
     *
     * @return 基本资料和开高低收完整且其余已填字段有效时为真，允许尚未完成。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查全部字段是否处于初始状态。
     *
     * @return 空 K 线返回真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 只按有效起止时间判断归属，不检查价格或交易时段。
     *
     * @param dateTime 待检查的时刻。
     *
     * @return 时间位于开始时刻至结束时刻之间且不含结束时刻时为真。
     */
    bool contains(const AsterDateTime& dateTime) const noexcept;

    /**
     * @brief 计算收盘价减上一根收盘价。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double priceChange() const noexcept;

    /**
     * @brief 计算相对上一根收盘价的涨跌幅，以小数表示。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double changeRate() const noexcept;

    /**
     * @brief 计算高低价差相对上一根收盘价的振幅，以小数表示。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double amplitude() const noexcept;

    /**
     * @brief 计算最高价减最低价。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double range() const noexcept;

    /**
     * @brief 计算开收盘价差的绝对值。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double bodySize() const noexcept;

    /**
     * @brief 计算上影线长度。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double upperShadow() const noexcept;

    /**
     * @brief 计算下影线长度。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double lowerShadow() const noexcept;

    /**
     * @brief 计算相对上一根期末持仓量的增减量。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double openInterestChange() const noexcept;

    /**
     * @brief 判断是否为阳线。
     *
     * @return 开收盘价有效且收盘价高于开盘价时为真。
     */
    bool isBullish() const noexcept;

    /**
     * @brief 判断是否为阴线。
     *
     * @return 开收盘价有效且收盘价低于开盘价时为真。
     */
    bool isBearish() const noexcept;

    /**
     * @brief 判断是否为十字线。
     *
     * @return 开收盘价有效且收盘价严格等于开盘价时为真。
     */
    bool isDoji() const noexcept;

    /**
     * @brief 重置为未完成的空 K 线。
     */
    void clear();

private:
    /**
     * @brief 检查价格。
     *
     * @param value 待检查的数值。
     *
     * @return 有限且大于零时为真。
     */
    static bool isPrice(double value) noexcept;

    /**
     * @brief 检查成交额或持仓量。
     *
     * @param value 待检查的数值。
     *
     * @return 有限且非负时为真。
     */
    static bool isAmount(double value) noexcept;

private:
    std::string m_instrumentCode;       ///< 标准合约编码
    AsterInterval m_interval;           ///< K线周期

    AsterDate m_tradingDate;            ///< 交易日
    AsterDateTime m_startTime;          ///< 开始时间（含）
    AsterDateTime m_endTime;            ///< 结束时间（不含）

    double m_openPrice;                 ///< 开盘价
    double m_highPrice;                 ///< 最高价
    double m_lowPrice;                  ///< 最低价
    double m_closePrice;                ///< 收盘价
    double m_previousClosePrice;        ///< 上一根K线收盘价
    double m_settlementPrice;           ///< 本次结算价
    double m_previousSettlementPrice;   ///< 上次结算价

    std::int64_t m_volume;              ///< 本周期成交量
    double m_turnover;                  ///< 本周期成交额
    double m_openInterest;              ///< 期末持仓量
    double m_previousOpenInterest;      ///< 上一根K线期末持仓量

    bool m_completed;                   ///< 完成标志
};
