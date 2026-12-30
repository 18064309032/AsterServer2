#pragma once

#include <string>

#include "asterdate.h"
#include "astertime.h"

/**
 * @brief 行情和交易通道共用的市场询价通知，独立保存交易日、业务日期及询价时刻。
 */
class AsterForQuote
{
public:
    /**
     * @brief 复制合约身份，询价系统编号初始为空，日期和时间初始未设置。
     *
     * @param exchangeCode 交易所编码。
     * @param instrumentCode 合约编码，柜台回调传入原生编码。
     */
    AsterForQuote(const std::string& exchangeCode, const std::string& instrumentCode);

public:
    /**
     * @brief 用匹配到的交易所及内部合约编码更新合约身份。
     *
     * @param exchangeCode 交易所编码。
     * @param instrumentCode 内部合约编码。
     */
    void setInstrument(const std::string& exchangeCode, const std::string& instrumentCode);

    /**
     * @brief 读取交易所编码。
     *
     * @return 对象持有的只读引用，内容随对象更新，销毁后失效。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义合约编码。
     *
     * @return 对象持有的只读引用，内容随对象更新，销毁后失效。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 读取询价系统编号。
     *
     * @return 对象持有的只读引用，内容随对象更新，销毁后失效，缺失时为空字符串。
     */
    const std::string& forQuoteSysId() const noexcept;

    /**
     * @brief 保存询价系统编号。
     *
     * @param forQuoteSysId 询价系统编号，保留前导零，缺失时传入空字符串。
     */
    void setForQuoteSysId(const std::string& forQuoteSysId);

    /**
     * @brief 读取询价所属交易日。
     *
     * @return 对象持有的只读引用，内容随对象更新，销毁后失效，缺失时为空日期。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 保存询价所属交易日。
     *
     * @param tradingDay 询价所属交易日，缺失时传入空日期。
     */
    void setTradingDay(const AsterDate& tradingDay) noexcept;

    /**
     * @brief 读取柜台返回的业务日期。
     *
     * @return 对象持有的只读引用，内容随对象更新，销毁后失效，缺失时为空日期。
     */
    const AsterDate& actionDay() const noexcept;

    /**
     * @brief 保存柜台返回的业务日期。
     *
     * @param actionDay 柜台返回的业务日期，缺失时传入空日期。
     */
    void setActionDay(const AsterDate& actionDay) noexcept;

    /**
     * @brief 读取询价日内时刻。
     *
     * @return 对象持有的只读引用，内容随对象更新，销毁后失效，缺失时为未设置的时刻。
     */
    const AsterTime& forQuoteTime() const noexcept;

    /**
     * @brief 保存询价日内时刻。
     *
     * @param forQuoteTime 询价日内时刻，缺失时传入未设置的时刻。
     */
    void setForQuoteTime(const AsterTime& forQuoteTime) noexcept;

    /**
     * @brief 检查合约身份和询价系统编号是否齐全，不据此推断时间有效性。
     *
     * @return 交易所编码、合约编码和询价系统编号均非空时返回真。
     */
    bool hasIdentity() const noexcept;

private:
    std::string m_exchangeCode; ///< 交易所编码
    std::string m_instrumentCode; ///< 自定义合约编码
    std::string m_forQuoteSysId; ///< 询价系统编号
    AsterDate m_tradingDay; ///< 询价所属交易日
    AsterDate m_actionDay; ///< 柜台返回的业务日期
    AsterTime m_forQuoteTime; ///< 询价日内时刻
};
