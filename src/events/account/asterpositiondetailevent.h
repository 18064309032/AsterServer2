#pragma once

#include <string_view>

#include "asterevent.h"
#include "asterpositiondetail.h"

/**
 * @brief 持仓明细已更新。
 */
class AsterPositionDetailEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param positionDetail 持仓明细快照。
     */
    explicit AsterPositionDetailEvent(const AsterPositionDetail& positionDetail);
    ~AsterPositionDetailEvent() override = default;

public:
    /**
     * @brief 获取持仓明细快照。
     *
     * @return 持仓明细快照。
     */
    const AsterPositionDetail& positionDetail() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterPositionDetailEvent"。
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
     * @return "持仓明细已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Account。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterPositionDetail m_positionDetail; ///< 持仓明细快照。
};
