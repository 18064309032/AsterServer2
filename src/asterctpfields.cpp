#include <Windows.h>

#include "asterctpfields.h"

bool Aster::isValidCtpCode(std::string_view code, std::size_t maxLength) noexcept
{
    if (code.empty() || code.size() > maxLength)
    {
        return false;
    }
    for (const unsigned char ch : code)
    {
        if (ch <= 0x20 || ch == 0x7f)
        {
            return false;
        }
    }
    return true;
}

void Aster::eraseCtpPassword(std::string& password) noexcept
{
    if (!password.empty())
    {
        SecureZeroMemory(password.data(), password.size());
        password.clear();
    }
}
