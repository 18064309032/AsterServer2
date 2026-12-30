#include "astermessageevent.h"

AsterMessageEvent::AsterMessageEvent(AsterMessageEvent::Level level, const std::string& message)
    : m_level(level),
      m_message(message)
{
}

AsterMessageEvent::Level AsterMessageEvent::level() const noexcept
{
    return m_level;
}

const std::string& AsterMessageEvent::message() const noexcept
{
    return m_message;
}
