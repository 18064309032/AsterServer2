#pragma once

#include <cstdint>

#include "asterevent.h"

/**
 * @brief 定时器触发时发送给所属对象的通知。
 */
class AsterTimerEvent final : public AsterEvent
{
public:
    /**
     * @brief 记录本次触发的定时器编号。
     *
     * @param timerId 事件引擎分配的定时器编号。
     */
    explicit AsterTimerEvent(std::uint64_t timerId);

public:
    /**
     * @brief 识别触发本次通知的定时器。
     *
     * @return 定时器编号。
     */
    std::uint64_t timerId() const noexcept;

public:
    /**
     * @brief 复制事件及定时器编号，不创建新的定时器。
     *
     * @return 独立的事件副本，由调用方负责释放。
     */
    AsterTimerEvent* clone() const override;

private:
    std::uint64_t m_timerId; ///< 触发本次通知的定时器编号。
};
