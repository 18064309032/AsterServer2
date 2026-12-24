#include <stdexcept>
#include <utility>

#include "asterbarevent.h"

AsterBarEvent::AsterBarEvent(Aster::EventType type, AsterBar bar)
    : AsterEvent(type)
    , m_bar(std::move(bar))
{
    if (type != Aster::EventType::BarStarted && type != Aster::EventType::BarUpdated &&
        type != Aster::EventType::BarCompleted)
    {
        throw std::invalid_argument("无效的 K 线事件类型");
    }
}

const AsterBar& AsterBarEvent::bar() const noexcept
{
    return m_bar;
}
