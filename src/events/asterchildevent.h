#pragma once

#include "asterevent.h"

class AsterObject;

/**
 * @brief 父对象收到的直接子对象添加或移除通知。
 */
class AsterChildEvent final : public AsterEvent
{
public:
    /**
     * @brief 记录父子关系的变化，不接管子对象的所有权。
     *
     * @param type 仅允许 ChildAdded 或 ChildRemoved。
     * @param child 发生关系变化的子对象。
     * @throws std::invalid_argument 事件类型不符或子对象为空。
     */
    AsterChildEvent(Aster::EventType type, AsterObject* child);

public:
    /**
     * @brief 获取本次添加或移除的子对象。
     *
     * @return 借用的子对象指针，仅在子对象存活期间有效。
     */
    AsterObject* child() const noexcept;

public:
    /**
     * @brief 复制事件，副本仍借用同一子对象，不延长其生命周期。
     *
     * @return 独立的事件副本，由调用方负责释放。
     */
    AsterChildEvent* clone() const override;

private:
    AsterObject* m_child; ///< 本次添加或移除的子对象，由调用方保证访问期间有效。
};
