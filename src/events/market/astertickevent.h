#pragma once

#include "asterevent.h"
#include "astertick.h"

/**
 * @brief 行情快照通知。
 */
class AsterTickEvent : public AsterEvent
{
public:
    /**
     * @brief 创建行情快照通知事件。
     *
     * @param tick 行情快照。
     */
    explicit AsterTickEvent(AsterTick tick);

public:
    /**
     * @brief 读取行情快照。
     *
     * @return 行情快照的只读引用，随事件对象失效。
     */
    const AsterTick& tick() const noexcept;

private:
    AsterTick m_tick; ///< 行情快照。
};
