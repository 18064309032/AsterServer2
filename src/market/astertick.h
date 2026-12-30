#pragma once

#include <string>

#include "asterdate.h"
#include "asterdatetime.h"
#include "asterorderbook.h"

/**
 * @brief 真实合约的一次行情快照，不持有数据库记录编号或外部合约引用。
 */
class AsterTick
{
public:
    /**
     * @brief 复制合约身份，其余行情字段初始为未设置状态。
     *
     * @param exchangeCode 交易所编码，入口负责校验。
     * @param instrumentCode 合约编码，柜台回调传入原生编码。
     */
    AsterTick(const std::string& exchangeCode, const std::string& instrumentCode);

public:
    /**
     * @brief 用匹配到的交易所及内部合约编码更新合约身份。
     *
     * @param exchangeCode 交易所编码。
     * @param instrumentCode 内部合约编码。
     */
    void setInstrument(const std::string& exchangeCode, const std::string& instrumentCode);

    /**
     * @brief 读取交易所编码，不替换未设置值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会更新内容。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义合约编码，不替换未设置值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会更新内容。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 读取行情所属交易日，不替换未设置值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会更新内容。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 读取CTP 原始业务日期，不替换未设置值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会更新内容。
     */
    const AsterDate& actionDay() const noexcept;

    /**
     * @brief 读取经日历核验的实际行情时间，不替换未设置值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会更新内容。
     */
    const AsterDateTime& time() const noexcept;

    /**
     * @brief 读取本地进入行情回调时的接收时间，不替换未设置值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会更新内容。
     */
    const AsterDateTime& receivedAt() const noexcept;

    /**
     * @brief 读取最新价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double lastPrice() const noexcept;

    /**
     * @brief 读取昨结算价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double preSettlementPrice() const noexcept;

    /**
     * @brief 读取昨收盘价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double preClosePrice() const noexcept;

    /**
     * @brief 读取昨持仓量，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double preOpenInterest() const noexcept;

    /**
     * @brief 读取开盘价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double openPrice() const noexcept;

    /**
     * @brief 读取当日最高价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double highestPrice() const noexcept;

    /**
     * @brief 读取当日最低价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double lowestPrice() const noexcept;

    /**
     * @brief 读取累计成交量，不替换未设置值。
     *
     * @return 累计成交量，未设置时为 -1。
     */
    int volume() const noexcept;

    /**
     * @brief 读取累计成交金额，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double turnover() const noexcept;

    /**
     * @brief 读取当前持仓量，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double openInterest() const noexcept;

    /**
     * @brief 读取收盘价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double closePrice() const noexcept;

    /**
     * @brief 读取结算价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double settlementPrice() const noexcept;

    /**
     * @brief 读取涨停价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double upperLimitPrice() const noexcept;

    /**
     * @brief 读取跌停价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double lowerLimitPrice() const noexcept;

    /**
     * @brief 读取昨虚实度，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double preDelta() const noexcept;

    /**
     * @brief 读取今虚实度，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double delta() const noexcept;

    /**
     * @brief 读取CTP 当日均价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double averagePrice() const noexcept;

    /**
     * @brief 读取上带价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double bandingUpperPrice() const noexcept;

    /**
     * @brief 读取下带价，不替换未设置值。
     *
     * @return 保存的数值，未设置时为 NaN。
     */
    double bandingLowerPrice() const noexcept;

    /**
     * @brief 读取五档盘口快照，不替换未设置值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会更新内容。
     */
    const AsterOrderBook& orderBook() const noexcept;

    /**
     * @brief 复制行情所属交易日，不校正输入；边界校验由调用入口负责。
     *
     * @param tradingDay 行情所属交易日。
     */
    void setTradingDay(const AsterDate& tradingDay);

    /**
     * @brief 复制CTP 原始业务日期，不校正输入；边界校验由调用入口负责。
     *
     * @param actionDay CTP 原始业务日期。
     */
    void setActionDay(const AsterDate& actionDay);

    /**
     * @brief 复制经日历核验的实际行情时间，不校正输入；边界校验由调用入口负责。
     *
     * @param time 经日历核验的实际行情时间。
     */
    void setTime(const AsterDateTime& time);

    /**
     * @brief 复制本地进入行情回调时的接收时间，不校正输入；边界校验由调用入口负责。
     *
     * @param receivedAt 本地进入行情回调时的接收时间。
     */
    void setReceivedAt(const AsterDateTime& receivedAt);

    /**
     * @brief 保存最新价，不校正输入；边界校验由调用入口负责。
     *
     * @param lastPrice 最新价，NaN 表示缺失。
     */
    void setLastPrice(double lastPrice) noexcept;

    /**
     * @brief 保存昨结算价，不校正输入；边界校验由调用入口负责。
     *
     * @param preSettlementPrice 昨结算价，NaN 表示缺失。
     */
    void setPreSettlementPrice(double preSettlementPrice) noexcept;

    /**
     * @brief 保存昨收盘价，不校正输入；边界校验由调用入口负责。
     *
     * @param preClosePrice 昨收盘价，NaN 表示缺失。
     */
    void setPreClosePrice(double preClosePrice) noexcept;

    /**
     * @brief 保存昨持仓量，不校正输入；边界校验由调用入口负责。
     *
     * @param preOpenInterest 昨持仓量，NaN 表示缺失。
     */
    void setPreOpenInterest(double preOpenInterest) noexcept;

    /**
     * @brief 保存开盘价，不校正输入；边界校验由调用入口负责。
     *
     * @param openPrice 开盘价，NaN 表示缺失。
     */
    void setOpenPrice(double openPrice) noexcept;

    /**
     * @brief 保存当日最高价，不校正输入；边界校验由调用入口负责。
     *
     * @param highestPrice 当日最高价，NaN 表示缺失。
     */
    void setHighestPrice(double highestPrice) noexcept;

    /**
     * @brief 保存当日最低价，不校正输入；边界校验由调用入口负责。
     *
     * @param lowestPrice 当日最低价，NaN 表示缺失。
     */
    void setLowestPrice(double lowestPrice) noexcept;

    /**
     * @brief 保存累计成交量，不校正输入；边界校验由调用入口负责。
     *
     * @param volume 累计成交量，-1 表示缺失。
     */
    void setVolume(int volume) noexcept;

    /**
     * @brief 保存累计成交金额，不校正输入；边界校验由调用入口负责。
     *
     * @param turnover 累计成交金额，NaN 表示缺失。
     */
    void setTurnover(double turnover) noexcept;

    /**
     * @brief 保存当前持仓量，不校正输入；边界校验由调用入口负责。
     *
     * @param openInterest 当前持仓量，NaN 表示缺失。
     */
    void setOpenInterest(double openInterest) noexcept;

    /**
     * @brief 保存收盘价，不校正输入；边界校验由调用入口负责。
     *
     * @param closePrice 收盘价，NaN 表示缺失。
     */
    void setClosePrice(double closePrice) noexcept;

    /**
     * @brief 保存结算价，不校正输入；边界校验由调用入口负责。
     *
     * @param settlementPrice 结算价，NaN 表示缺失。
     */
    void setSettlementPrice(double settlementPrice) noexcept;

    /**
     * @brief 保存涨停价，不校正输入；边界校验由调用入口负责。
     *
     * @param upperLimitPrice 涨停价，NaN 表示缺失。
     */
    void setUpperLimitPrice(double upperLimitPrice) noexcept;

    /**
     * @brief 保存跌停价，不校正输入；边界校验由调用入口负责。
     *
     * @param lowerLimitPrice 跌停价，NaN 表示缺失。
     */
    void setLowerLimitPrice(double lowerLimitPrice) noexcept;

    /**
     * @brief 保存昨虚实度，不校正输入；边界校验由调用入口负责。
     *
     * @param preDelta 昨虚实度，NaN 表示缺失。
     */
    void setPreDelta(double preDelta) noexcept;

    /**
     * @brief 保存今虚实度，不校正输入；边界校验由调用入口负责。
     *
     * @param delta 今虚实度，NaN 表示缺失。
     */
    void setDelta(double delta) noexcept;

    /**
     * @brief 保存CTP 当日均价，不校正输入；边界校验由调用入口负责。
     *
     * @param averagePrice CTP 当日均价，NaN 表示缺失。
     */
    void setAveragePrice(double averagePrice) noexcept;

    /**
     * @brief 保存上带价，不校正输入；边界校验由调用入口负责。
     *
     * @param bandingUpperPrice 上带价，NaN 表示缺失。
     */
    void setBandingUpperPrice(double bandingUpperPrice) noexcept;

    /**
     * @brief 保存下带价，不校正输入；边界校验由调用入口负责。
     *
     * @param bandingLowerPrice 下带价，NaN 表示缺失。
     */
    void setBandingLowerPrice(double bandingLowerPrice) noexcept;

    /**
     * @brief 复制五档盘口快照，不校正输入；边界校验由调用入口负责。
     *
     * @param orderBook 五档盘口快照。
     */
    void setOrderBook(const AsterOrderBook& orderBook);

private:
    std::string m_exchangeCode; ///< 交易所编码
    std::string m_instrumentCode; ///< 自定义合约编码
    AsterDate m_tradingDay; ///< 行情所属交易日，默认未设置
    AsterDate m_actionDay; ///< CTP 原始业务日期，默认未设置
    AsterDateTime m_time; ///< 经日历核验的实际行情时间，默认未设置
    AsterDateTime m_receivedAt; ///< 本地进入行情回调时的接收时间，默认未设置
    double m_lastPrice; ///< 最新价，默认 NaN表示缺失
    double m_preSettlementPrice; ///< 昨结算价，默认 NaN表示缺失
    double m_preClosePrice; ///< 昨收盘价，默认 NaN表示缺失
    double m_preOpenInterest; ///< 昨持仓量，默认 NaN表示缺失
    double m_openPrice; ///< 开盘价，默认 NaN表示缺失
    double m_highestPrice; ///< 当日最高价，默认 NaN表示缺失
    double m_lowestPrice; ///< 当日最低价，默认 NaN表示缺失
    int m_volume; ///< 累计成交量，默认 -1表示缺失
    double m_turnover; ///< 累计成交金额，默认 NaN表示缺失
    double m_openInterest; ///< 当前持仓量，默认 NaN表示缺失
    double m_closePrice; ///< 收盘价，默认 NaN表示缺失
    double m_settlementPrice; ///< 结算价，默认 NaN表示缺失
    double m_upperLimitPrice; ///< 涨停价，默认 NaN表示缺失
    double m_lowerLimitPrice; ///< 跌停价，默认 NaN表示缺失
    double m_preDelta; ///< 昨虚实度，默认 NaN表示缺失
    double m_delta; ///< 今虚实度，默认 NaN表示缺失
    double m_averagePrice; ///< CTP 当日均价，默认 NaN表示缺失
    double m_bandingUpperPrice; ///< 上带价，默认 NaN表示缺失
    double m_bandingLowerPrice; ///< 下带价，默认 NaN表示缺失
    AsterOrderBook m_orderBook; ///< 五档盘口，默认各档无效
};
