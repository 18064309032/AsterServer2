#pragma once

#include <string_view>

#include "asterbar.h"
#include "asterevent.h"

/**
 * @brief K线已改变。通过 bar().isCompleted() 判断是否已完成。
 */
class AsterBarEvent : public AsterEvent
{
public:
    /**
     * @brief 保存K线已改变时的数据快照。
     *
     * @param bar 开始、更新或完成时的 K 线快照。
     */
    explicit AsterBarEvent(const AsterBar& bar);
    ~AsterBarEvent() override = default;

public:
    /**
     * @brief 获取开始、更新或完成时的 K 线快照。
     *
     * @return 事件持有的开始、更新或完成时的 K 线快照的常量引用。
     */
    const AsterBar& bar() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterBarEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterMarketEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "K线已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Market。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterBar m_bar; ///< 开始、更新或完成时的 K 线快照。
};
