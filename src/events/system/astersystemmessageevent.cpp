#include "astersystemmessageevent.h"

AsterSystemMessageEvent::AsterSystemMessageEvent(AsterSystemMessageEvent::Level level, const std::string& message)
    : AsterEvent(Aster::EventType::SystemMessage),
      m_level(level),
      m_message(message)
{
}

AsterSystemMessageEvent::Level AsterSystemMessageEvent::level() const noexcept
{
    return m_level;
}

const std::string& AsterSystemMessageEvent::message() const noexcept
{
    return m_message;
}

AsterSystemMessageEvent* AsterSystemMessageEvent::clone() const
{
    return new AsterSystemMessageEvent(*this);
}
