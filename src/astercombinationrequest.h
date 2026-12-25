#pragma once

#include <string>

#include "astertypedef.h"

/**
 * @brief 组合申请或拆分。
 */
class AsterCombinationRequest
{
public:
    enum class Direction
    {
        Unknown, ///< 未指定。
        Combine, ///< 申请组合。
        Uncombine, ///< 申请拆分。
        DeleteCombination ///< 操作员删除组合单。
    };

public:
    /**
     * @brief 创建默认对象。
     */
    AsterCombinationRequest();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param nativeInstrumentCode CTP 原生合约代码。
     * @param volume 数量。
     * @param combDirection 组合指令方向。
     */
    AsterCombinationRequest(
        const std::string& nativeInstrumentCode,
        int volume,
        Direction combDirection);

public:
    /**
     * @brief 读取组合引用。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& combActionRef() const noexcept;

    /**
     * @brief 设置组合引用。
     *
     * @param combActionRef 组合引用，最多 12 字节。
     */
    void setCombActionRef(const std::string& combActionRef);

    /**
     * @brief 读取买卖方向。
     *
     * @return 当前字段值。
     */
    Aster::Direction direction() const noexcept;

    /**
     * @brief 设置买卖方向。
     *
     * @param direction 买卖方向。
     */
    void setDirection(Aster::Direction direction) noexcept;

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
     * @brief 读取组合指令方向。
     *
     * @return 当前字段值。
     */
    Direction combDirection() const noexcept;

    /**
     * @brief 设置组合指令方向。
     *
     * @param combDirection 组合指令方向。
     */
    void setCombDirection(Direction combDirection) noexcept;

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
    std::string m_combActionRef; ///< 组合引用。
    Aster::Direction m_direction; ///< 买卖方向。
    int m_volume; ///< 数量。
    Direction m_combDirection; ///< 组合指令方向。
    Aster::HedgeFlag m_hedgeFlag; ///< 投机套保标志。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_macAddress; ///< Mac地址。
    std::string m_investUnitId; ///< 投资单元代码。
    int m_frontId; ///< 前置编号。
    int m_sessionId; ///< 会话编号。
    std::string m_nativeInstrumentCode; ///< CTP 原生合约代码。
    std::string m_ipAddress; ///< IP地址。
};
