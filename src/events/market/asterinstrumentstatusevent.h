#pragma once

#include <string>
#include <string_view>

#include "asterdatetime.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 合约状态变更或柜台原始状态通知。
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
        Closed, ///< 收盘。
        TransactionProcessing ///< 交易处理。
    };

public:
    /**
     * @brief 保存已映射的状态变化。
     *
     * @param instrumentCode 标准合约编码。
     * @param previousStatus 变化前状态。
     * @param currentStatus 当前状态。
     * @param effectiveTime 完整生效时间。
     */
    AsterInstrumentStatusEvent(
        const std::string& instrumentCode,
        Status previousStatus,
        Status currentStatus,
        const AsterDateTime& effectiveTime);

    /**
     * @brief 保存交易柜台原始通知，不推算前值、标准编码或日期。
     *
     * @param report 含交易所、原生合约、结算组、阶段编号、进入时刻及原因的记录。
     */
    explicit AsterInstrumentStatusEvent(const AsterTd::InstrumentStatus& report);
    ~AsterInstrumentStatusEvent() override = default;

public:
    /**
     * @brief 获取标准合约编码。
     *
     * @return 映射前为空，原生编码读取 report().instrumentId。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 获取前一状态。
     *
     * @return 柜台未给出前值时为 Unknown。
     */
    Status previousStatus() const noexcept;

    /**
     * @brief 获取当前状态。
     *
     * @return 当前状态。
     */
    Status currentStatus() const noexcept;

    /**
     * @brief 获取完整生效时间。
     *
     * @return 柜台未提供日期时为空，时分秒保存在 report().enterTime。
     */
    const AsterDateTime& effectiveTime() const noexcept;

    /**
     * @brief 获取柜台原始通知标志。
     *
     * @return 柜台原始通知标志。
     */
    bool hasReport() const noexcept;

    /**
     * @brief 获取柜台状态通知。
     *
     * @return 由事件持有，hasReport() 为真时有效。
     */
    const AsterTd::InstrumentStatus& report() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterInstrumentStatusEvent。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取事件来源。
     *
     * @return 实际发布接口或引擎的名称。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return 当前事件的业务含义。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return 所属业务类别。
     */
    Category category() const noexcept override;

private:
    std::string m_instrumentCode; ///< 标准合约编码。
    Status m_previousStatus; ///< 前一状态。
    Status m_currentStatus; ///< 当前状态。
    AsterDateTime m_effectiveTime; ///< 完整生效时间。
    bool m_hasReport; ///< 柜台原始通知标志。
    AsterTd::InstrumentStatus m_report; ///< 柜台状态通知。
};
