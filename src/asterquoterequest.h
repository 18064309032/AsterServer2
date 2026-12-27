#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 双边报价。
 */
class AsterQuoteRequest
{
public:
    /**
     * @brief 创建默认对象。
     */
    AsterQuoteRequest();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param nativeInstrumentCode CTP 原生合约代码。
     * @param askPrice 卖价格。
     * @param askVolume 卖数量。
     * @param bidPrice 买价格。
     * @param bidVolume 买数量。
     */
    AsterQuoteRequest(
        const std::string& nativeInstrumentCode,
        double askPrice,
        int askVolume,
        double bidPrice,
        int bidVolume);

public:
    /**
     * @brief 读取报价引用。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& quoteRef() const noexcept;

    /**
     * @brief 设置报价引用。
     *
     * @param quoteRef 报价引用，最多 12 字节。
     */
    void setQuoteRef(const std::string& quoteRef);

    /**
     * @brief 读取卖价格。
     *
     * @return 当前字段值。
     */
    double askPrice() const noexcept;

    /**
     * @brief 设置卖价格。
     *
     * @param askPrice 卖价格。
     */
    void setAskPrice(double askPrice) noexcept;

    /**
     * @brief 读取买价格。
     *
     * @return 当前字段值。
     */
    double bidPrice() const noexcept;

    /**
     * @brief 设置买价格。
     *
     * @param bidPrice 买价格。
     */
    void setBidPrice(double bidPrice) noexcept;

    /**
     * @brief 读取卖数量。
     *
     * @return 当前字段值。
     */
    int askVolume() const noexcept;

    /**
     * @brief 设置卖数量。
     *
     * @param askVolume 卖数量。
     */
    void setAskVolume(int askVolume) noexcept;

    /**
     * @brief 读取买数量。
     *
     * @return 当前字段值。
     */
    int bidVolume() const noexcept;

    /**
     * @brief 设置买数量。
     *
     * @param bidVolume 买数量。
     */
    void setBidVolume(int bidVolume) noexcept;

    /**
     * @brief 读取业务单元。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& businessUnit() const noexcept;

    /**
     * @brief 设置业务单元。
     *
     * @param businessUnit 业务单元，最多 20 字节。
     */
    void setBusinessUnit(const std::string& businessUnit);

    /**
     * @brief 读取卖开平标志。
     *
     * @return 当前字段值。
     */
    Aster::OffsetFlag askOffsetFlag() const noexcept;

    /**
     * @brief 设置卖开平标志。
     *
     * @param askOffsetFlag 卖开平标志。
     */
    void setAskOffsetFlag(Aster::OffsetFlag askOffsetFlag) noexcept;

    /**
     * @brief 读取买开平标志。
     *
     * @return 当前字段值。
     */
    Aster::OffsetFlag bidOffsetFlag() const noexcept;

    /**
     * @brief 设置买开平标志。
     *
     * @param bidOffsetFlag 买开平标志。
     */
    void setBidOffsetFlag(Aster::OffsetFlag bidOffsetFlag) noexcept;

    /**
     * @brief 读取卖投机套保标志。
     *
     * @return 当前字段值。
     */
    Aster::HedgeFlag askHedgeFlag() const noexcept;

    /**
     * @brief 设置卖投机套保标志。
     *
     * @param askHedgeFlag 卖投机套保标志。
     */
    void setAskHedgeFlag(Aster::HedgeFlag askHedgeFlag) noexcept;

    /**
     * @brief 读取买投机套保标志。
     *
     * @return 当前字段值。
     */
    Aster::HedgeFlag bidHedgeFlag() const noexcept;

    /**
     * @brief 设置买投机套保标志。
     *
     * @param bidHedgeFlag 买投机套保标志。
     */
    void setBidHedgeFlag(Aster::HedgeFlag bidHedgeFlag) noexcept;

    /**
     * @brief 读取衍生卖报单引用。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& askOrderRef() const noexcept;

    /**
     * @brief 设置衍生卖报单引用。
     *
     * @param askOrderRef 衍生卖报单引用，最多 12 字节。
     */
    void setAskOrderRef(const std::string& askOrderRef);

    /**
     * @brief 读取衍生买报单引用。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& bidOrderRef() const noexcept;

    /**
     * @brief 设置衍生买报单引用。
     *
     * @param bidOrderRef 衍生买报单引用，最多 12 字节。
     */
    void setBidOrderRef(const std::string& bidOrderRef);

    /**
     * @brief 读取应价编号。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& forQuoteSysId() const noexcept;

    /**
     * @brief 设置应价编号。
     *
     * @param forQuoteSysId 应价编号，最多 20 字节。
     */
    void setForQuoteSysId(const std::string& forQuoteSysId);

    /**
     * @brief 读取交易所代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 设置交易所代码。
     *
     * @param exchangeCode 交易所代码，最多 8 字节。
     */
    void setExchangeCode(const std::string& exchangeCode);

    /**
     * @brief 读取投资单元代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& investUnitId() const noexcept;

    /**
     * @brief 设置投资单元代码。
     *
     * @param investUnitId 投资单元代码，最多 16 字节。
     */
    void setInvestUnitId(const std::string& investUnitId);

    /**
     * @brief 读取交易编码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& clientId() const noexcept;

    /**
     * @brief 设置交易编码。
     *
     * @param clientId 交易编码，最多 10 字节。
     */
    void setClientId(const std::string& clientId);

    /**
     * @brief 读取Mac地址。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& macAddress() const noexcept;

    /**
     * @brief 设置Mac地址。
     *
     * @param macAddress Mac地址，最多 20 字节。
     */
    void setMacAddress(const std::string& macAddress);

    /**
     * @brief 读取CTP 原生合约代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 设置CTP 原生合约代码。
     *
     * @param nativeInstrumentCode CTP 原生合约代码，最多 80 字节。
     */
    void setNativeInstrumentCode(const std::string& nativeInstrumentCode);

    /**
     * @brief 读取IP地址。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& ipAddress() const noexcept;

    /**
     * @brief 设置IP地址。
     *
     * @param ipAddress IP地址，最多 32 字节。
     */
    void setIpAddress(const std::string& ipAddress);

    /**
     * @brief 读取被顶单编号。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& replaceSysId() const noexcept;

    /**
     * @brief 设置被顶单编号。
     *
     * @param replaceSysId 被顶单编号，最多 20 字节。
     */
    void setReplaceSysId(const std::string& replaceSysId);

    /**
     * @brief 读取有效期类型。
     *
     * @return 当前字段值。
     */
    Aster::TimeCondition timeCondition() const noexcept;

    /**
     * @brief 设置有效期类型。
     *
     * @param timeCondition 有效期类型。
     */
    void setTimeCondition(Aster::TimeCondition timeCondition) noexcept;

    /**
     * @brief 读取报单回显字段。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& memo() const noexcept;

    /**
     * @brief 设置报单回显字段。
     *
     * @param memo 报单回显字段，最多 12 字节。
     */
    void setMemo(const std::string& memo);

    /**
     * @brief 获取会话请求序号。
     *
     * @return 会话请求序号。
     */
    int sessionRequestSequence() const noexcept;

    /**
     * @brief 设置会话请求序号。
     *
     * @param sessionRequestSequence 会话请求序号。
     */
    void setSessionRequestSequence(int sessionRequestSequence) noexcept;

    /**
     * @brief 检查字段、枚举及跨字段约束。不判断柜台权限或交易准入。
     *
     * @return 本地格式和业务约束均满足时返回 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断所有字段是否仍取默认值。
     *
     * @return 全部字段与默认构造一致时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除本次数据并恢复默认状态。
     */
    void clear();

private:
    std::string m_quoteRef; ///< 报价引用。
    double m_askPrice; ///< 卖价格。
    double m_bidPrice; ///< 买价格。
    int m_askVolume; ///< 卖数量。
    int m_bidVolume; ///< 买数量。
    std::string m_businessUnit; ///< 业务单元。
    Aster::OffsetFlag m_askOffsetFlag; ///< 卖开平标志。
    Aster::OffsetFlag m_bidOffsetFlag; ///< 买开平标志。
    Aster::HedgeFlag m_askHedgeFlag; ///< 卖投机套保标志。
    Aster::HedgeFlag m_bidHedgeFlag; ///< 买投机套保标志。
    std::string m_askOrderRef; ///< 衍生卖报单引用。
    std::string m_bidOrderRef; ///< 衍生买报单引用。
    std::string m_forQuoteSysId; ///< 应价编号。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_clientId; ///< 交易编码。
    std::string m_macAddress; ///< Mac地址。
    std::string m_nativeInstrumentCode; ///< CTP 原生合约代码。
    std::string m_ipAddress; ///< IP地址。
    std::string m_replaceSysId; ///< 被顶单编号。
    Aster::TimeCondition m_timeCondition; ///< 有效期类型。
    std::string m_memo; ///< 报单回显字段。

    int m_sessionRequestSequence; ///< 会话请求序号。
};
