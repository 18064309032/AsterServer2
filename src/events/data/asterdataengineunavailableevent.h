#pragma once

#include "asterevent.h"

/**
 * @brief 数据服务不可用，接收方停止发起新的数据库操作。
 * 不表示对象已经销毁或在途操作已经结束。
 */
class AsterDataEngineUnavailableEvent final : public AsterEvent
{
public:
    /**
     * @brief 创建数据服务不可用通知。
     */
    AsterDataEngineUnavailableEvent();
};
