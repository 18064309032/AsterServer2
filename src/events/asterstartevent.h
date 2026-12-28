#pragma once

#include "asterevent.h"

class AsterStartEvent final : public AsterEvent
{
public:
    /**
     * @brief 主循环已经启动，各业务能力仍需分别确认。
     */
    AsterStartEvent() = default;

public:
    /**
     * @brief 获取本次运行代次。
     *
     * @return 本次唯一启动事件的编号。
     */
    std::uint64_t generation() const;
};
