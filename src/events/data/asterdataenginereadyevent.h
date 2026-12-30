#pragma once

#include "asterevent.h"

class AsterDataEngine;

/**
 * @brief 数据服务可用，接收方可以保存数据引擎指针。
 */
class AsterDataEngineReadyEvent final : public AsterEvent
{
public:
    /**
     * @brief 保存非拥有的数据引擎指针。
     *
     * @param dataEngine 已提供数据库客户端的数据引擎，外部负责其生命周期。
     */
    explicit AsterDataEngineReadyEvent(AsterDataEngine* dataEngine);

public:
    /**
     * @brief 获取可以调用的数据引擎。
     *
     * @return 非拥有指针，不延长对象生命周期。
     */
    AsterDataEngine* dataEngine() const noexcept;

private:
    AsterDataEngine* m_dataEngine; ///< 非拥有，由 main 管理生命周期
};
