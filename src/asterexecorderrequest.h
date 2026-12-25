#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 期权执行宣告。
 */
class AsterExecOrderRequest
{
public:
    enum class Type
    {
        Unknown, ///< 未指定。
        Exercise, ///< 行权。
        Abandon ///< 放弃。
    };

    enum class CloseFlag
    {
        Unknown, ///< 未指定。
        AutoClose, ///< 自动平仓。
        NotToClose ///< 不自动平仓。
    };

public:
    /**
     * @brief 创建默认对象。
     */
    AsterExecOrderRequest();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param nativeInstrumentCode CTP 原生合约代码。
     * @param volume 数量。
     * @param actionType 执行类型。
     */
    AsterExecOrderRequest(const std::string& nativeInstrumentCode, int volume, Type actionType);

public:
    /**
     * @brief 读取执行宣告引用。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& execOrderRef() const noexcept;

    /**
     * @brief 设置执行宣告引用。
     *
     * @param execOrderRef 执行宣告引用，最多 12 字节。
     */
    void setExecOrderRef(const std::string& execOrderRef);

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
     * @brief 读取开平标志。
     *
     * @return 当前字段值。
     */
    Aster::OffsetFlag offsetFlag() const noexcept;

    /**
     * @brief 设置开平标志。
     *
     * @param offsetFlag 开平标志。
     */
    void setOffsetFlag(Aster::OffsetFlag offsetFlag) noexcept;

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
     * @brief 读取执行类型。
     *
     * @return 当前字段值。
     */
    Type actionType() const noexcept;

    /**
     * @brief 设置执行类型。
     *
     * @param actionType 执行类型。
     */
    void setActionType(Type actionType) noexcept;

    /**
     * @brief 读取保留头寸申请的持仓方向。
     *
     * @return 当前字段值。
     */
    Aster::PositionDirection positionDirection() const noexcept;

    /**
     * @brief 设置保留头寸申请的持仓方向。
     *
     * @param positionDirection 保留头寸申请的持仓方向。
     */
    void setPositionDirection(Aster::PositionDirection positionDirection) noexcept;

    /**
     * @brief 读取期权行权后生成的头寸是否自动平仓。
     *
     * @return 当前字段值。
     */
    CloseFlag closeFlag() const noexcept;

    /**
     * @brief 设置期权行权后生成的头寸是否自动平仓。
     *
     * @param closeFlag 期权行权后生成的头寸是否自动平仓。
     */
    void setCloseFlag(CloseFlag closeFlag) noexcept;

    /**
     * @brief 读取执行宣告的持仓保留标志。
     * @return 是否保留持仓，默认不保留。
     */
    bool reservePosition() const noexcept;

    /**
     * @brief 设置执行宣告的持仓保留标志。
     * @param reserve 是否保留持仓。
     */
    void setReservePosition(bool reserve) noexcept;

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
    std::string m_execOrderRef; ///< 执行宣告引用。
    int m_volume; ///< 数量。
    std::string m_businessUnit; ///< 业务单元。
    Aster::OffsetFlag m_offsetFlag; ///< 开平标志。
    Aster::HedgeFlag m_hedgeFlag; ///< 投机套保标志。
    Type m_actionType; ///< 执行类型。
    Aster::PositionDirection m_positionDirection; ///< 保留头寸申请的持仓方向。
    CloseFlag m_closeFlag; ///< 期权行权后生成的头寸是否自动平仓。
    bool m_reservePosition; ///< 执行宣告是否保留持仓。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_investUnitId; ///< 投资单元代码。
    std::string m_accountId; ///< 资金账号。
    std::string m_currency; ///< 币种代码。
    std::string m_clientId; ///< 交易编码。
    std::string m_macAddress; ///< Mac地址。
    std::string m_nativeInstrumentCode; ///< CTP 原生合约代码。
    std::string m_ipAddress; ///< IP地址。
};
