#pragma once

#include <string_view>

#include "asterevent.h"
#include "asterorder.h"

/**
 * @brief 委托已更新。
 */
class AsterOrderEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param order 委托快照。
     */
    explicit AsterOrderEvent(const AsterOrder& order);
    ~AsterOrderEvent() override = default;

public:
    /**
     * @brief 获取委托快照。
     *
     * @return 委托快照。
     */
    const AsterOrder& order() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterOrderEvent"。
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
     * @return "委托已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Trade。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterOrder m_order; ///< 委托快照。
};
