#include "astererror.h"

AsterError::AsterError() noexcept
    : m_code(0)
    , m_message()
{
}

AsterError::AsterError(int code, const std::string& message)
    : m_code(code)
    , m_message(code == 0 ? std::string() : message)
{
}

int AsterError::code() const noexcept
{
    return m_code;
}

const std::string& AsterError::message() const noexcept
{
    return m_message;
}

bool AsterError::hasError() const noexcept
{
    return m_code != 0;
}

void AsterError::clear() noexcept
{
    m_code = 0;
    m_message.clear();
}

std::string AsterError::toString() const
{
    if (!hasError())
    {
        return std::string();
    }

    std::string text = "[" + std::to_string(m_code) + "]";
    if (!m_message.empty())
    {
        text += ' ';
        text += m_message;
    }
    return text;
}

AsterError::operator bool() const noexcept
{
    return hasError();
}

bool AsterError::operator==(const AsterError& other) const noexcept
{
    return m_code == other.m_code;
}
