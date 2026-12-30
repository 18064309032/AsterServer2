#include "astererror.h"

AsterError::AsterError() noexcept
    : m_code(0),
      m_message()
{
}

AsterError::AsterError(int code, const std::string& message)
    : m_code(code),
      m_message(message)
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

bool AsterError::isError() const noexcept
{
    return m_code != 0;
}

bool AsterError::isSuccess() const noexcept
{
    return m_code == 0;
}

void AsterError::clear() noexcept
{
    m_code = 0;
    m_message.clear();
}
