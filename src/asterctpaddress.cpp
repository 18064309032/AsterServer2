#include <charconv>
#include <cstddef>
#include <system_error>

#include <winsock2.h>
#include <ws2tcpip.h>

#include "asterctpaddress.h"

AsterCtpAddress::AsterCtpAddress()
    : m_protocol()
    , m_host()
    , m_port(0)
{
}

AsterCtpAddress::AsterCtpAddress(const std::string& address)
    : AsterCtpAddress()
{
    const std::size_t scheme = address.find("://");
    if (scheme == std::string::npos || scheme == 0)
    {
        return;
    }
    const std::size_t begin = scheme + 3;
    const std::size_t separator = address.rfind(':');
    if (separator <= begin || separator + 1 == address.size())
    {
        return;
    }

    std::uint16_t port = 0;
    const char* end = address.data() + address.size();
    const std::from_chars_result parsed = std::from_chars(address.data() + separator + 1, end, port);
    if (parsed.ec != std::errc() || parsed.ptr != end || port == 0)
    {
        return;
    }

    const bool bracketed = address[begin] == '[';
    if (bracketed && (separator <= begin + 2 || address[separator - 1] != ']'))
    {
        return;
    }
    const std::size_t offset = bracketed ? 1 : 0;
    m_host = address.substr(begin + offset, separator - begin - 2 * offset);
    m_protocol = address.substr(0, scheme);
    m_port = port;
    if (bracketed != (m_host.find(':') != std::string::npos) || !isValid())
    {
        clear();
    }
}

AsterCtpAddress::AsterCtpAddress(const std::string& protocol, const std::string& host, std::uint16_t port)
    : m_protocol(protocol)
    , m_host(host)
    , m_port(port)
{
}

const std::string& AsterCtpAddress::protocol() const noexcept
{
    return m_protocol;
}

void AsterCtpAddress::setProtocol(const std::string& protocol)
{
    m_protocol = protocol;
}

const std::string& AsterCtpAddress::host() const noexcept
{
    return m_host;
}

void AsterCtpAddress::setHost(const std::string& host)
{
    m_host = host;
}

std::uint16_t AsterCtpAddress::port() const noexcept
{
    return m_port;
}

void AsterCtpAddress::setPort(std::uint16_t port) noexcept
{
    m_port = port;
}

bool AsterCtpAddress::isValid() const noexcept
{
    if (m_protocol != "tcp" && m_protocol != "udp")
    {
        return false;
    }
    if (m_port == 0 || m_host.empty() || m_host.size() > 253 || m_host.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_host.find(':') != std::string::npos)
    {
        IN6_ADDR address;
        return InetPtonA(AF_INET6, m_host.c_str(), &address) == 1;
    }
    if (m_host.find_first_not_of("0123456789.") == std::string::npos)
    {
        IN_ADDR address;
        return InetPtonA(AF_INET, m_host.c_str(), &address) == 1;
    }

    std::size_t length = 0;
    char previous = '\0';
    for (const char ch : m_host)
    {
        if (ch == '.')
        {
            if (length == 0 || previous == '-')
            {
                return false;
            }
            length = 0;
        }
        else
        {
            const bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
            const bool digit = ch >= '0' && ch <= '9';
            if (!letter && !digit && !(ch == '-' && length != 0))
            {
                return false;
            }
            if (++length > 63)
            {
                return false;
            }
        }
        previous = ch;
    }
    return length != 0 && previous != '-';
}

bool AsterCtpAddress::isEmpty() const noexcept
{
    return m_protocol.empty() && m_host.empty() && m_port == 0;
}

std::string AsterCtpAddress::toString() const
{
    if (!isValid())
    {
        return std::string();
    }
    std::string address = m_protocol + "://";
    if (m_host.find(':') != std::string::npos)
    {
        address += '[' + m_host + ']';
    }
    else
    {
        address += m_host;
    }
    return address + ':' + std::to_string(m_port);
}

void AsterCtpAddress::clear()
{
    m_protocol.clear();
    m_host.clear();
    m_port = 0;
}

bool AsterCtpAddress::operator==(const AsterCtpAddress& other) const noexcept
{
    return m_protocol == other.m_protocol && m_host == other.m_host && m_port == other.m_port;
}
