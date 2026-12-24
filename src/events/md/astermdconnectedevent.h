#pragma once

#include "asterevent.h"

/**
 * @brief 行情前置连接成功。
 */
class AsterMdConnectedEvent : public AsterEvent
{
public:
    /**
     * @brief 记录行情前置连接成功的时间。
     */
    AsterMdConnectedEvent() noexcept;
};
