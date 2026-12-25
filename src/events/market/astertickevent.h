#pragma once

#include <string_view>

#include "asterevent.h"
#include "astertick.h"

/**
 * @brief Tick行情已改变。
 */
class AsterTickEvent : public AsterEvent
{
public:
    /**
     * @brief 保存Tick行情已改变时的数据快照。
     *
     * @param tick 标准行情快照。
     */
    explicit AsterTickEvent(const AsterTick& tick);
    ~AsterTickEvent() override = default;

public:
    /**
     * @brief 获取标准行情快照。
     *
     * @return 事件持有的标准行情快照的常量引用。
     */
    const AsterTick& tick() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterTickEvent"。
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
     * @return "Tick行情已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Market。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterTick m_tick; ///< 标准行情快照。
};
