#pragma once

#include "asterbar.h"
#include "asterevent.h"

/**
 * @brief K 线开始、更新或完成通知。
 */
class AsterBarEvent : public AsterEvent
{
public:
    /**
     * @brief 创建 K 线开始、更新或完成通知。
     *
     * @param type K 线开始、更新或完成通知的事件类型。
     * @param bar K 线快照。
     *
     * @throws std::invalid_argument 事件类型与负载不匹配。
     */
    AsterBarEvent(Aster::EventType type, AsterBar bar);

public:
    /**
     * @brief 读取 K 线快照。
     *
     * @return K 线快照的只读引用，随事件对象失效。
     */
    const AsterBar& bar() const noexcept;

private:
    AsterBar m_bar; ///< K 线快照。
};
