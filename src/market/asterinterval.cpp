#include "asterinterval.h"

AsterInterval::AsterInterval(const std::string& code, const std::string& name, AsterInterval::Unit unit, int multiplier)
    : m_code(code),
      m_name(name),
      m_unit(unit),
      m_multiplier(multiplier)
{
}

const std::string& AsterInterval::code() const noexcept
{
    return m_code;
}

const std::string& AsterInterval::name() const noexcept
{
    return m_name;
}

AsterInterval::Unit AsterInterval::unit() const noexcept
{
    return m_unit;
}

int AsterInterval::multiplier() const noexcept
{
    return m_multiplier;
}
