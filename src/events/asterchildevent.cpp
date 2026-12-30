#include <stdexcept>

#include "asterchildevent.h"

AsterChildEvent::AsterChildEvent(Aster::EventType type, AsterObject* child)
    : AsterEvent(type),
      m_child(child)
{
    if (type != Aster::EventType::ChildAdded && type != Aster::EventType::ChildRemoved)
    {
        throw std::invalid_argument("子对象事件类型必须为 ChildAdded 或 ChildRemoved");
    }
    if (!child)
    {
        throw std::invalid_argument("子对象不能为空");
    }
}

AsterObject* AsterChildEvent::child() const noexcept
{
    return m_child;
}

AsterChildEvent* AsterChildEvent::clone() const
{
    return new AsterChildEvent(*this);
}
