#include <stdexcept>

#include "astermdconfig.h"

AsterMdConfig::AsterMdConfig() noexcept
    : AsterCtpConfig()
    , m_multicast(false)
{
}

AsterMdConfig::AsterMdConfig(const AsterCtpAddress& address)
    : AsterMdConfig()
{
    addAddress(address);
}

AsterMdConfig::AsterMdConfig(const Json::Value& json)
    : AsterCtpConfig(json)
    , m_multicast(false)
{
    if (json.isMember("multicast"))
    {
        if (!json["multicast"].isBool())
        {
            throw std::invalid_argument("multicast 必须是布尔值");
        }
        m_multicast = json["multicast"].asBool();
    }
}

bool AsterMdConfig::isMulticast() const noexcept
{
    return m_multicast;
}

void AsterMdConfig::setMulticast(bool multicast) noexcept
{
    m_multicast = multicast;
}

bool AsterMdConfig::isUdp() const noexcept
{
    return !addresses().empty() && addresses().front().protocol() == "udp";
}

AsterError AsterMdConfig::validate() const
{
    return validateConnection();
}

bool AsterMdConfig::isValid() const
{
    return !validate();
}

bool AsterMdConfig::isEmpty() const noexcept
{
    return isConnectionEmpty() && !m_multicast;
}

void AsterMdConfig::clear() noexcept
{
    *this = AsterMdConfig();
}
