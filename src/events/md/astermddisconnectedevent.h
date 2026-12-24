#pragma once

#include "asterevent.h"

/**
 * @brief 行情前置连接断开。
 */
class AsterMdDisconnectedEvent : public AsterEvent
{
public:
    /**
     * @brief 创建行情前置连接断开事件。
     *
     * @param reason 前置断开原因码。
     */
    explicit AsterMdDisconnectedEvent(int reason) noexcept;

public:
    /**
     * @brief 读取前置断开原因码。
     *
     * @return 前置断开原因码。
     */
    int reason() const noexcept;

private:
    int m_reason; ///< 前置断开原因码。
};
