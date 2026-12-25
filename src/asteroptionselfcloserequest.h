#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 期权自对冲申请。
 */
class AsterOptionSelfCloseRequest
{
public:
    enum class CloseFlag
    {
        Unknown, ///< 未指定。
        CloseSelfOptionPosition, ///< 期权自对冲。
        ReserveOptionPosition, ///< 保留期权头寸。
        SellCloseSelfFuturePosition, ///< 履约后期货自对冲。
        ReserveFuturePosition ///< 保留期货头寸。
    };

public:
    /**
     * @brief 创建默认对象。
     */
    AsterOptionSelfCloseRequest();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param nativeInstrumentCode CTP 原生合约代码。
     * @param volume 数量。
     * @param selfCloseFlag 期权行权的头寸是否自对冲。
     */
    AsterOptionSelfCloseRequest(
        const std::string& nativeInstrumentCode,
        int volume,
        CloseFlag selfCloseFlag);

public:
    /**
     * @brief 读取期权自对冲引用。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& optionSelfCloseRef() const noexcept;

    /**
     * @brief 设置期权自对冲引用。
     *
     * @param optionSelfCloseRef 期权自对冲引用，最多 12 字节。
     */
    void setOptionSelfCloseRef(const std::string& optionSelfCloseRef);

    /**
     * @brief 读取数量。
     *
     * @return 当前字段值。
     */
    int volume() const noexcept;

    /**
     * @brief 设置数量。
     *
     * @param volume 数量。
     */
    void setVolume(int volume) noexcept;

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
     * @brief 读取投机套保标志。
     *
     * @return 当前字段值。
     */
    Aster::HedgeFlag hedgeFlag() const noexcept;

    /**
     * @brief 设置投机套保标志。
     *
     * @param hedgeFlag 投机套保标志。
     */
    void setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept;

    /**
     * @brief 读取期权行权的头寸是否自对冲。
     *
     * @return 当前字段值。
     */
    CloseFlag selfCloseFlag() const noexcept;

    /**
     * @brief 设置期权行权的头寸是否自对冲。
     *
     * @param selfCloseFlag 期权行权的头寸是否自对冲。
     */
    void setSelfCloseFlag(CloseFlag selfCloseFlag) noexcept;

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
     * @brief 读取资金账号。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& accountId() const noexcept;

    /**
     * @brief 设置资金账号。
     *
     * @param accountId 资金账号，最多 12 字节。
     */
    void setAccountId(const std::string& accountId);

    /**
     * @brief 读取币种代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 设置币种代码。
     *
     * @param currency 币种代码，最多 3 字节。
     */
    void setCurrency(const std::string& currency);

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
    std::string m_optionSelfCloseRef; ///< 期权自对冲引用。
    int m_volume; ///< 数量。
    std::string m_businessUnit; ///< 业务单元。
    Aster::HedgeFlag m_hedgeFlag; ///< 投机套保标志。
    CloseFlag m_selfCloseFlag; ///< 期权行权的头寸是否自对冲。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_accountId; ///< 资金账号。
    std::string m_currency; ///< 币种代码。
    std::string m_clientId; ///< 交易编码。
    std::string m_macAddress; ///< Mac地址。
    std::string m_nativeInstrumentCode; ///< CTP 原生合约代码。
    std::string m_ipAddress; ///< IP地址。
};
