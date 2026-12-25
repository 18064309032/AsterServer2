#pragma once

#include <string>
#include <string_view>

#include "asterdatetime.h"
#include "asterevent.h"

/**
 * @brief 合约交易状态已改变。
 */
class AsterInstrumentStatusEvent : public AsterEvent
{
public:
    enum class Status
    {
        Unknown, ///< 未知。
        BeforeTrading, ///< 开盘前。
        NoTrading, ///< 非交易。
        Continuous, ///< 连续交易。
        AuctionOrdering, ///< 集合竞价报单。
        AuctionBalance, ///< 集合竞价平衡。
        AuctionMatch, ///< 集合竞价撮合。
        Closed ///< 收盘。
    };

public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param instrumentCode 标准合约编码。
     * @param previousStatus 变化前的交易状态。
     * @param currentStatus 变化后的交易状态。
     * @param effectiveTime 状态生效时间。
     */
    AsterInstrumentStatusEvent(const std::string& instrumentCode,
                               Status previousStatus,
                               Status currentStatus,
                               const AsterDateTime& effectiveTime);
    ~AsterInstrumentStatusEvent() override = default;

public:
    /**
     * @brief 获取标准合约编码。
     *
     * @return 标准合约编码。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 获取变化前的交易状态。
     *
     * @return 变化前的交易状态。
     */
    Status previousStatus() const noexcept;

    /**
     * @brief 获取变化后的交易状态。
     *
     * @return 变化后的交易状态。
     */
    Status currentStatus() const noexcept;

    /**
     * @brief 获取状态生效时间。
     *
     * @return 状态生效时间。
     */
    const AsterDateTime& effectiveTime() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterInstrumentStatusEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterTradeEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "合约交易状态已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Market。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_instrumentCode; ///< 标准合约编码。
    Status m_previousStatus; ///< 变化前的交易状态。
    Status m_currentStatus; ///< 变化后的交易状态。
    AsterDateTime m_effectiveTime; ///< 状态生效时间。
};
