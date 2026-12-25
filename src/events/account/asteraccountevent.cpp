#include "asteraccountevent.h"

AsterAccountEvent::AsterAccountEvent(const AsterAccount& account)
    : m_account(account)
{
}

const AsterAccount& AsterAccountEvent::account() const noexcept
{
    return m_account;
}

std::string_view AsterAccountEvent::name() const noexcept
{
    return "AsterAccountEvent";
}

std::string_view AsterAccountEvent::source() const noexcept
{
    return "AsterTradeEngine";
}

std::string_view AsterAccountEvent::description() const noexcept
{
    return "账户资金已更新";
}

AsterEvent::Category AsterAccountEvent::category() const noexcept
{
    return AsterEvent::Category::Account;
}
