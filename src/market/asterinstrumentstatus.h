#pragma once

#include <string>

#include "asterdatetime.h"

/**
 * @brief 合约盘中实际交易状态，由行情引擎维护，不代表最终报单许可。
 */
class AsterInstrumentStatus
{
public:
    enum class Status
    {
        Unknown,         ///< 尚未取得状态
        BeforeTrading,   ///< 开盘前
        NoTrading,       ///< 非交易
        Continuous,      ///< 连续交易
        AuctionOrdering, ///< 集合竞价报单
        AuctionBalance,  ///< 集合竞价价格平衡
        AuctionMatch,    ///< 集合竞价撮合
        Closed           ///< 收盘
    };

public:
    /**
     * @brief 复制合约身份，状态初始为 Unknown，两个时间初始未设置。
     *
     * @param exchangeCode 交易所编码，由入口校验。
     * @param instrumentCode 自定义合约编码，由入口完成原生标识映射和校验。
     */
    AsterInstrumentStatus(const std::string& exchangeCode, const std::string& instrumentCode);

public:
    /**
     * @brief 读取交易所编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义合约编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 读取实际交易状态，不根据计划时段推断。
     *
     * @return 保存的状态，未取得回报时为 Unknown。
     */
    AsterInstrumentStatus::Status status() const noexcept;

    /**
     * @brief 读取状态生效时间，不能由接收时间冒充。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；setter 会更新内容。未确定时为未设置状态。
     */
    const AsterDateTime& effectiveAt() const noexcept;

    /**
     * @brief 读取本地回报接收时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；setter 会更新内容。默认未设置。
     */
    const AsterDateTime& receivedAt() const noexcept;

    /**
     * @brief 保存实际交易状态，不执行交易准入判断。
     *
     * @param status 已由转换入口映射的状态。
     */
    void setStatus(AsterInstrumentStatus::Status status) noexcept;

    /**
     * @brief 复制生效时间，无法可靠确定实际日期时应保持未设置。
     *
     * @param effectiveAt 经入口核验的实际时间，允许未设置状态。
     */
    void setEffectiveAt(const AsterDateTime& effectiveAt);

    /**
     * @brief 复制本地回报接收时间。
     *
     * @param receivedAt 本地进入回调时记录的时间，默认未设置值也可原样保存。
     */
    void setReceivedAt(const AsterDateTime& receivedAt);

private:
    std::string m_exchangeCode;   ///< 交易所编码
    std::string m_instrumentCode; ///< 自定义合约编码

    AsterInstrumentStatus::Status m_status; ///< 实际交易状态，默认 Unknown
    AsterDateTime m_effectiveAt; ///< 状态生效时间，默认未设置
    AsterDateTime m_receivedAt;  ///< 本地回报接收时间，默认未设置
};
