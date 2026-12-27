#pragma once

#include <cstdint>
#include <string>

#include "asterdate.h"
#include "asterdatetime.h"
#include "asterpricelevel.h"

/**
 * @brief 单个合约的行情快照，按值保存交易日、发生时间和独立买卖五档。
 * 浮点字段缺失时为 NaN，成交量默认为零。设置字段时不改写其他数据。
 */
class AsterTick
{
public:
    /**
     * @brief 创建空快照。
     */
    AsterTick();

public:
    /**
     * @brief 获取标准合约编码。
     *
     * @return 本快照持有的只读引用。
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
     * @return 本快照持有的只读引用，未设置时为空。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 设置原生合约编码，不改变标准合约编码。
     *
     * @param nativeInstrumentCode 行情源提供的合约编码。
     */
    void setNativeInstrumentCode(const std::string& nativeInstrumentCode);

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
     * @brief 获取行情发生时间。
     *
     * @return 行情发生时间。
     */
    AsterDateTime dateTime() const;

    /**
     * @brief 设置行情发生时间。
     *
     * @param dateTime 行情发生时间。
     */
    void setDateTime(const AsterDateTime& dateTime);

    /**
     * @brief 获取本地接收时间。
     *
     * @return 本地接收时间。
     */
    AsterDateTime receiveTime() const;

    /**
     * @brief 设置本地接收时间。
     *
     * @param receiveTime 本地接收时间。
     */
    void setReceiveTime(const AsterDateTime& receiveTime);

    /**
     * @brief 获取最新价。
     *
     * @return 最新价，缺失时为 NaN。
     */
    double lastPrice() const noexcept;

    /**
     * @brief 设置最新价。
     *
     * @param lastPrice 最新价。
     */
    void setLastPrice(double lastPrice) noexcept;

    /**
     * @brief 获取开盘价。
     *
     * @return 开盘价，缺失时为 NaN。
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
     * @return 最高价，缺失时为 NaN。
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
     * @return 最低价，缺失时为 NaN。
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
     * @return 收盘价，缺失时为 NaN。
     */
    double closePrice() const noexcept;

    /**
     * @brief 设置收盘价。
     *
     * @param closePrice 收盘价。
     */
    void setClosePrice(double closePrice) noexcept;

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
     * @brief 获取平均价。
     *
     * @return 平均价，缺失时为 NaN。
     */
    double averagePrice() const noexcept;

    /**
     * @brief 设置平均价。
     *
     * @param averagePrice 平均价。
     */
    void setAveragePrice(double averagePrice) noexcept;

    /**
     * @brief 获取涨停价。
     *
     * @return 涨停价，缺失时为 NaN。
     */
    double upperLimitPrice() const noexcept;

    /**
     * @brief 设置涨停价。
     *
     * @param upperLimitPrice 涨停价。
     */
    void setUpperLimitPrice(double upperLimitPrice) noexcept;

    /**
     * @brief 获取跌停价。
     *
     * @return 跌停价，缺失时为 NaN。
     */
    double lowerLimitPrice() const noexcept;

    /**
     * @brief 设置跌停价。
     *
     * @param lowerLimitPrice 跌停价。
     */
    void setLowerLimitPrice(double lowerLimitPrice) noexcept;

    /**
     * @brief 获取昨收盘价。
     *
     * @return 昨收盘价，缺失时为 NaN。
     */
    double previousClosePrice() const noexcept;

    /**
     * @brief 设置昨收盘价。
     *
     * @param previousClosePrice 昨收盘价。
     */
    void setPreviousClosePrice(double previousClosePrice) noexcept;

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
     * @brief 获取累计成交量。
     *
     * @return 累计成交量。
     */
    std::int64_t volume() const noexcept;

    /**
     * @brief 设置累计成交量。
     *
     * @param volume 累计成交量。
     */
    void setVolume(std::int64_t volume) noexcept;

    /**
     * @brief 获取累计成交额。
     *
     * @return 累计成交额，缺失时为 NaN。
     */
    double turnover() const noexcept;

    /**
     * @brief 设置累计成交额。
     *
     * @param turnover 累计成交额。
     */
    void setTurnover(double turnover) noexcept;

    /**
     * @brief 获取当前持仓量。
     *
     * @return 当前持仓量，缺失时为 NaN。
     */
    double openInterest() const noexcept;

    /**
     * @brief 设置当前持仓量。
     *
     * @param openInterest 当前持仓量。
     */
    void setOpenInterest(double openInterest) noexcept;

    /**
     * @brief 获取昨持仓量。
     *
     * @return 昨持仓量，缺失时为 NaN。
     */
    double previousOpenInterest() const noexcept;

    /**
     * @brief 设置昨持仓量。
     *
     * @param previousOpenInterest 昨持仓量。
     */
    void setPreviousOpenInterest(double previousOpenInterest) noexcept;

    /**
     * @brief 获取买一档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& bid1() const noexcept;

    /**
     * @brief 设置买一档。
     *
     * @param level 买一档，空档位可清除该档。
     */
    void setBid1(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取买二档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& bid2() const noexcept;

    /**
     * @brief 设置买二档。
     *
     * @param level 买二档，空档位可清除该档。
     */
    void setBid2(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取买三档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& bid3() const noexcept;

    /**
     * @brief 设置买三档。
     *
     * @param level 买三档，空档位可清除该档。
     */
    void setBid3(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取买四档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& bid4() const noexcept;

    /**
     * @brief 设置买四档。
     *
     * @param level 买四档，空档位可清除该档。
     */
    void setBid4(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取买五档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& bid5() const noexcept;

    /**
     * @brief 设置买五档。
     *
     * @param level 买五档，空档位可清除该档。
     */
    void setBid5(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取卖一档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& ask1() const noexcept;

    /**
     * @brief 设置卖一档。
     *
     * @param level 卖一档，空档位可清除该档。
     */
    void setAsk1(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取卖二档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& ask2() const noexcept;

    /**
     * @brief 设置卖二档。
     *
     * @param level 卖二档，空档位可清除该档。
     */
    void setAsk2(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取卖三档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& ask3() const noexcept;

    /**
     * @brief 设置卖三档。
     *
     * @param level 卖三档，空档位可清除该档。
     */
    void setAsk3(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取卖四档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& ask4() const noexcept;

    /**
     * @brief 设置卖四档。
     *
     * @param level 卖四档，空档位可清除该档。
     */
    void setAsk4(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取卖五档。
     *
     * @return 本快照持有的只读引用。
     */
    const AsterPriceLevel& ask5() const noexcept;

    /**
     * @brief 设置卖五档。
     *
     * @param level 卖五档，空档位可清除该档。
     */
    void setAsk5(const AsterPriceLevel& level) noexcept;

    /**
     * @brief 获取交易所代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 设置交易所代码。
     *
     * @param exchangeCode 交易所代码，按值复制。
     */
    void setExchangeCode(const std::string& exchangeCode);

    /**
     * @brief 获取交易所合约代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& exchangeInstrumentCode() const noexcept;

    /**
     * @brief 设置交易所合约代码。
     *
     * @param exchangeInstrumentCode 交易所合约代码，按值复制。
     */
    void setExchangeInstrumentCode(const std::string& exchangeInstrumentCode);

    /**
     * @brief 获取昨日Delta。
     *
     * @return 昨日Delta，未提供时为 NaN。
     */
    double previousDelta() const noexcept;

    /**
     * @brief 设置昨日Delta。
     *
     * @param previousDelta 昨日Delta。
     */
    void setPreviousDelta(double previousDelta) noexcept;

    /**
     * @brief 获取当前Delta。
     *
     * @return 当前Delta，未提供时为 NaN。
     */
    double currentDelta() const noexcept;

    /**
     * @brief 设置当前Delta。
     *
     * @param currentDelta 当前Delta。
     */
    void setCurrentDelta(double currentDelta) noexcept;

    /**
     * @brief 获取上带价。
     *
     * @return 上带价，未提供时为 NaN。
     */
    double bandingUpperPrice() const noexcept;

    /**
     * @brief 设置上带价。
     *
     * @param bandingUpperPrice 上带价。
     */
    void setBandingUpperPrice(double bandingUpperPrice) noexcept;

    /**
     * @brief 获取下带价。
     *
     * @return 下带价，未提供时为 NaN。
     */
    double bandingLowerPrice() const noexcept;

    /**
     * @brief 设置下带价。
     *
     * @param bandingLowerPrice 下带价。
     */
    void setBandingLowerPrice(double bandingLowerPrice) noexcept;

    /**
     * @brief 检查编码、交易日、发生时间和各字段格式，接收时间可缺省。
     *
     * 标准编码与原生编码至少提供一个，所有非空编码均不得含空格或 ASCII 控制字符。
     * 写入市场或合成 K 线前须补齐标准编码。
     *
     * @return 基本资料有效且存在最新价、买一或卖一时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查是否处于默认状态。
     *
     * @return 所有字段均为空或默认值时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 检查买一档。
     *
     * @return 买一价和挂单量有效时为真。
     */
    bool hasBid() const noexcept;

    /**
     * @brief 检查卖一档。
     *
     * @return 卖一价和挂单量有效时为真。
     */
    bool hasAsk() const noexcept;

    /**
     * @brief 判断最新价是否达到涨停价。
     *
     * @return 两者有效且达到界限时为真。
     */
    bool isAtUpperLimit() const noexcept;

    /**
     * @brief 判断最新价是否达到跌停价。
     *
     * @return 两者有效且达到界限时为真。
     */
    bool isAtLowerLimit() const noexcept;

    /**
     * @brief 计算卖一价减买一价。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double spread() const noexcept;

    /**
     * @brief 计算买卖一档中间价。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double midPrice() const noexcept;

    /**
     * @brief 计算最新价相对上次结算价的涨跌额。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double priceChange() const noexcept;

    /**
     * @brief 计算以上次结算价为基准的涨跌幅，按小数表示。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double changeRate() const noexcept;

    /**
     * @brief 计算日内高低价差相对上次结算价的振幅，按小数表示。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double amplitude() const noexcept;

    /**
     * @brief 计算当前持仓量减昨持仓量。
     *
     * @return 计算结果，所需字段缺失或无效时返回 NaN。
     */
    double openInterestChange() const noexcept;

    /**
     * @brief 恢复全部字段至默认空快照状态。
     */
    void clear();

private:
    /**
     * @brief 检查合约编码的字符，不要求编码非空。
     *
     * @param code 标准编码或原生编码。
     *
     * @return 不含空格或 ASCII 控制字符时为真。
     */
    static bool hasValidCodeCharacters(const std::string& code) noexcept;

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
    std::string m_nativeInstrumentCode; ///< 原生合约编码

    AsterDate m_tradingDate;            ///< 交易日
    AsterDateTime m_dateTime;           ///< 行情发生时间
    AsterDateTime m_receiveTime;        ///< 本地接收时间

    double m_lastPrice;                 ///< 最新价
    double m_openPrice;                 ///< 开盘价
    double m_highPrice;                 ///< 最高价
    double m_lowPrice;                  ///< 最低价
    double m_closePrice;                ///< 收盘价
    double m_settlementPrice;           ///< 本次结算价
    double m_averagePrice;              ///< 平均价
    double m_upperLimitPrice;           ///< 涨停价
    double m_lowerLimitPrice;           ///< 跌停价
    double m_previousClosePrice;        ///< 昨收盘价
    double m_previousSettlementPrice;   ///< 上次结算价

    std::int64_t m_volume;              ///< 累计成交量
    double m_turnover;                  ///< 累计成交额
    double m_openInterest;              ///< 当前持仓量
    double m_previousOpenInterest;      ///< 昨持仓量

    AsterPriceLevel m_bid1;             ///< 买一档
    AsterPriceLevel m_bid2;             ///< 买二档
    AsterPriceLevel m_bid3;             ///< 买三档
    AsterPriceLevel m_bid4;             ///< 买四档
    AsterPriceLevel m_bid5;             ///< 买五档

    AsterPriceLevel m_ask1;             ///< 卖一档
    AsterPriceLevel m_ask2;             ///< 卖二档
    AsterPriceLevel m_ask3;             ///< 卖三档
    AsterPriceLevel m_ask4;             ///< 卖四档
    AsterPriceLevel m_ask5;             ///< 卖五档

    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_exchangeInstrumentCode; ///< 交易所合约代码。
    double m_previousDelta; ///< 昨日Delta。
    double m_currentDelta; ///< 当前Delta。
    double m_bandingUpperPrice; ///< 上带价。
    double m_bandingLowerPrice; ///< 下带价。
};
