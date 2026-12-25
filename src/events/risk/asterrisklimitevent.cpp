#include "asterrisklimitevent.h"

AsterRiskLimitEvent::AsterRiskLimitEvent(const std::string& ruleId,
                                         const std::string& accountId,
                                         const std::string& productCode,
                                         Action action,
                                         bool active,
                                         const std::string& reason)
    : m_ruleId(ruleId)
    , m_accountId(accountId)
    , m_productCode(productCode)
    , m_action(action)
    , m_active(active)
    , m_reason(reason)
{
}

const std::string& AsterRiskLimitEvent::ruleId() const noexcept
{
    return m_ruleId;
}

const std::string& AsterRiskLimitEvent::accountId() const noexcept
{
    return m_accountId;
}

const std::string& AsterRiskLimitEvent::productCode() const noexcept
{
    return m_productCode;
}

AsterRiskLimitEvent::Action AsterRiskLimitEvent::action() const noexcept
{
    return m_action;
}

bool AsterRiskLimitEvent::active() const noexcept
{
    return m_active;
}

const std::string& AsterRiskLimitEvent::reason() const noexcept
{
    return m_reason;
}

std::string_view AsterRiskLimitEvent::name() const noexcept
{
    return "AsterRiskLimitEvent";
}

std::string_view AsterRiskLimitEvent::source() const noexcept
{
    return "AsterRiskEngine";
}

std::string_view AsterRiskLimitEvent::description() const noexcept
{
    return "风控限制已改变";
}

AsterEvent::Category AsterRiskLimitEvent::category() const noexcept
{
    return AsterEvent::Category::Risk;
}
