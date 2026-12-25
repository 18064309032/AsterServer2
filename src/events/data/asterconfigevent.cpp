#include "asterconfigevent.h"

AsterConfigEvent::AsterConfigEvent(const std::string& key, const std::string& value)
    : m_key(key)
    , m_value(value)
{
}

const std::string& AsterConfigEvent::key() const noexcept
{
    return m_key;
}

const std::string& AsterConfigEvent::value() const noexcept
{
    return m_value;
}

std::string_view AsterConfigEvent::name() const noexcept
{
    return "AsterConfigEvent";
}

std::string_view AsterConfigEvent::source() const noexcept
{
    return "AsterDataEngine";
}

std::string_view AsterConfigEvent::description() const noexcept
{
    return "配置已生效";
}

AsterEvent::Category AsterConfigEvent::category() const noexcept
{
    return AsterEvent::Category::Data;
}
