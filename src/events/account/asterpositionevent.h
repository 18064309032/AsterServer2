#pragma once

#include <string_view>

#include "asterevent.h"
#include "asterposition.h"

/**
 * @brief 持仓已更新。
 */
class AsterPositionEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param position 持仓快照。
     */
    explicit AsterPositionEvent(const AsterPosition& position);
    ~AsterPositionEvent() override = default;

public:
    /**
     * @brief 获取持仓快照。
     *
     * @return 持仓快照。
     */
    const AsterPosition& position() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterPositionEvent"。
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
     * @return "持仓已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Account。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterPosition m_position; ///< 持仓快照。
};
