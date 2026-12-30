#pragma once

#include <cstdint>
#include <string>

#include "asterdate.h"
#include "asterdatetime.h"
#include "asterinterval.h"

/**
 * @brief 真实合约某个周期的一根 K 线，保存结果，不计算窗口或聚合 Tick。
 */
class AsterBar
{
public:
    /**
     * @brief 复制合约身份和周期定义，日期时间初始未设置，数值初始缺失，区间未结束。
     *
     * @param exchangeCode 交易所编码，由资料入口校验。
     * @param instrumentCode 自定义合约编码，由资料入口校验。
     * @param interval 按值保存的周期定义，不借用外部对象。
     */
    AsterBar(const std::string& exchangeCode, const std::string& instrumentCode, const AsterInterval& interval);

public:
    /**
     * @brief 读取交易所编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义合约编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 读取周期定义。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterInterval& interval() const noexcept;

    /**
     * @brief 读取K 线区间开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& beginTime() const noexcept;

    /**
     * @brief 读取K 线区间结束时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& endTime() const noexcept;

    /**
     * @brief 读取区间起始部分所属交易日。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 读取开盘价。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double open() const noexcept;

    /**
     * @brief 读取最高价。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double high() const noexcept;

    /**
     * @brief 读取最低价。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double low() const noexcept;

    /**
     * @brief 读取收盘价。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double close() const noexcept;

    /**
     * @brief 读取本根成交量。
     *
     * @return 本根成交量，未设置时为 -1。
     */
    std::int64_t volume() const noexcept;

    /**
     * @brief 读取本根成交金额。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double turnover() const noexcept;

    /**
     * @brief 读取最后一个有效持仓量。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double openInterest() const noexcept;

    /**
     * @brief 读取区间是否结束。
     *
     * @return 区间结束时返回 true，不表示行情数据完整。
     */
    bool isClosed() const noexcept;

    /**
     * @brief 保存K 线区间开始时间，不校正输入，业务及写入入口负责校验。
     *
     * @param beginTime K 线区间开始时间，允许未设置状态。
     */
    void setBeginTime(const AsterDateTime& beginTime);

    /**
     * @brief 保存K 线区间结束时间，不校正输入，业务及写入入口负责校验。
     *
     * @param endTime K 线区间结束时间，允许未设置状态。
     */
    void setEndTime(const AsterDateTime& endTime);

    /**
     * @brief 保存区间起始部分所属交易日，不校正输入，业务及写入入口负责校验。
     *
     * @param tradingDay 区间起始部分所属交易日，允许未设置状态。
     */
    void setTradingDay(const AsterDate& tradingDay);

    /**
     * @brief 保存开盘价，不校正输入，业务及写入入口负责校验。
     *
     * @param open 开盘价，NaN 表示缺失。
     */
    void setOpen(double open) noexcept;

    /**
     * @brief 保存最高价，不校正输入，业务及写入入口负责校验。
     *
     * @param high 最高价，NaN 表示缺失。
     */
    void setHigh(double high) noexcept;

    /**
     * @brief 保存最低价，不校正输入，业务及写入入口负责校验。
     *
     * @param low 最低价，NaN 表示缺失。
     */
    void setLow(double low) noexcept;

    /**
     * @brief 保存收盘价，不校正输入，业务及写入入口负责校验。
     *
     * @param close 收盘价，NaN 表示缺失。
     */
    void setClose(double close) noexcept;

    /**
     * @brief 保存本根成交量，不校正输入，业务及写入入口负责校验。
     *
     * @param volume 本根成交量，-1 表示缺失。
     */
    void setVolume(std::int64_t volume) noexcept;

    /**
     * @brief 保存本根成交金额，不校正输入，业务及写入入口负责校验。
     *
     * @param turnover 本根成交金额，NaN 表示缺失。
     */
    void setTurnover(double turnover) noexcept;

    /**
     * @brief 保存最后一个有效持仓量，不校正输入，业务及写入入口负责校验。
     *
     * @param openInterest 最后一个有效持仓量，NaN 表示缺失。
     */
    void setOpenInterest(double openInterest) noexcept;

    /**
     * @brief 保存区间是否结束，不代表数据完整性。
     *
     * @param closed 区间是否结束。
     */
    void setClosed(bool closed) noexcept;

private:
    std::string m_exchangeCode; ///< 交易所编码
    std::string m_instrumentCode; ///< 自定义合约编码
    AsterInterval m_interval; ///< 周期定义，按值保存
    AsterDateTime m_beginTime; ///< K 线区间开始时间，默认未设置
    AsterDateTime m_endTime; ///< K 线区间结束时间，默认未设置
    AsterDate m_tradingDay; ///< 区间起始部分所属交易日，默认未设置
    double m_open; ///< 开盘价，默认 NaN
    double m_high; ///< 最高价，默认 NaN
    double m_low; ///< 最低价，默认 NaN
    double m_close; ///< 收盘价，默认 NaN
    std::int64_t m_volume; ///< 本根成交量，默认 -1 表示缺失
    double m_turnover; ///< 本根成交金额，默认 NaN
    double m_openInterest; ///< 最后一个有效持仓量，默认 NaN
    bool m_closed; ///< 区间是否结束，默认 false
};
