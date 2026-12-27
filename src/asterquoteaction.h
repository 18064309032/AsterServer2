#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 报价撤销。
 */
class AsterQuoteAction
{
public:
    /**
     * @brief 创建默认对象。
     */
    AsterQuoteAction();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param nativeInstrumentCode CTP 原生合约代码。
     * @param exchangeCode 交易所代码。
     * @param quoteSysId 报价操作编号。
     */
    AsterQuoteAction(
        const std::string& nativeInstrumentCode,
        const std::string& exchangeCode,
        const std::string& quoteSysId);

public:
    /**
     * @brief 读取报价操作引用。
     *
     * @return 当前字段值。
     */
    int quoteActionRef() const noexcept;

    /**
     * @brief 设置报价操作引用。
     *
     * @param quoteActionRef 报价操作引用。
     */
    void setQuoteActionRef(int quoteActionRef) noexcept;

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
     * @brief 读取前置编号。
     *
     * @return 当前字段值。
     */
    int frontId() const noexcept;

    /**
     * @brief 设置前置编号。
     *
     * @param frontId 前置编号。
     */
    void setFrontId(int frontId) noexcept;

    /**
     * @brief 读取会话编号。
     *
     * @return 当前字段值。
     */
    int sessionId() const noexcept;

    /**
     * @brief 设置会话编号。
     *
     * @param sessionId 会话编号。
     */
    void setSessionId(int sessionId) noexcept;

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
     * @brief 读取报价操作编号。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& quoteSysId() const noexcept;

    /**
     * @brief 设置报价操作编号。
     *
     * @param quoteSysId 报价操作编号，最多 20 字节。
     */
    void setQuoteSysId(const std::string& quoteSysId);

    /**
     * @brief 读取操作标志。
     *
     * @return 当前字段值。
     */
    Aster::ActionFlag actionFlag() const noexcept;

    /**
     * @brief 设置操作标志。
     *
     * @param actionFlag 操作标志。
     */
    void setActionFlag(Aster::ActionFlag actionFlag) noexcept;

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
     * @brief 检查是否具有完整的原会话定位字段。
     *
     * @return 前置号、会话号和业务引用齐全时返回 true。
     */
    bool hasSessionTarget() const noexcept;

    /**
     * @brief 检查是否具有完整的交易所定位字段。
     *
     * @return 交易所编码和对应业务系统号有效时返回 true。
     */
    bool hasExchangeTarget() const noexcept;

    /**
     * @brief 清除本次数据并恢复默认状态。
     */
    void clear();

private:
    int m_quoteActionRef; ///< 报价操作引用。
    std::string m_quoteRef; ///< 报价引用。
    int m_frontId; ///< 前置编号。
    int m_sessionId; ///< 会话编号。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_quoteSysId; ///< 报价操作编号。
    Aster::ActionFlag m_actionFlag; ///< 操作标志。
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_clientId; ///< 交易编码。
    std::string m_macAddress; ///< Mac地址。
    std::string m_nativeInstrumentCode; ///< CTP 原生合约代码。
    std::string m_ipAddress; ///< IP地址。
    std::string m_memo; ///< 报单回显字段。

    int m_sessionRequestSequence; ///< 会话请求序号。
};
