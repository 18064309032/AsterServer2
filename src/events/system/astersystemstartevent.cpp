#include "astersystemstartevent.h"

AsterSystemStartEvent::AsterSystemStartEvent(const std::shared_ptr<const AsterAccount>& account, const AsterServerConfig& config)
    : AsterEvent(Aster::EventType::SystemStart),
      m_account(account),
      m_config(config)
{
}

std::shared_ptr<const AsterAccount> AsterSystemStartEvent::account() const noexcept
{
    return m_account;
}

const AsterServerConfig& AsterSystemStartEvent::config() const noexcept
{
    return m_config;
}

AsterSystemStartEvent* AsterSystemStartEvent::clone() const
{
    return new AsterSystemStartEvent(*this);
}
