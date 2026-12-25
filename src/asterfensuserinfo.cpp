#include <stdexcept>

#include "asterfensuserinfo.h"

AsterFensUserInfo::AsterFensUserInfo() noexcept
    : m_brokerId()
    , m_userId()
    , m_loginMode(AsterFensUserInfo::LoginMode::Trade)
{
}

AsterFensUserInfo::AsterFensUserInfo(const std::string& brokerId, const std::string& userId, AsterFensUserInfo::LoginMode loginMode)
    : m_brokerId(brokerId)
    , m_userId(userId)
    , m_loginMode(loginMode)
{
}

AsterFensUserInfo::AsterFensUserInfo(const Json::Value& json)
    : AsterFensUserInfo()
{
    if (!json.isObject())
    {
        throw std::invalid_argument("fensUserInfo 必须是对象");
    }
    for (const char* field : {"brokerId", "userId", "loginMode"})
    {
        if (json.isMember(field) && !json[field].isString())
        {
            throw std::invalid_argument(std::string("fensUserInfo.") + field + " 必须是字符串");
        }
    }
    m_brokerId = json["brokerId"].asString();
    m_userId = json["userId"].asString();
    if (json.isMember("loginMode"))
    {
        const std::string mode = json["loginMode"].asString();
        if (mode == "Transfer")
        {
            m_loginMode = LoginMode::Transfer;
        }
        else if (mode != "Trade")
        {
            throw std::invalid_argument("fensUserInfo.loginMode 仅支持 Trade 或 Transfer");
        }
    }
}

const std::string& AsterFensUserInfo::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterFensUserInfo::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterFensUserInfo::userId() const noexcept
{
    return m_userId;
}

void AsterFensUserInfo::setUserId(const std::string& userId)
{
    m_userId = userId;
}

AsterFensUserInfo::LoginMode AsterFensUserInfo::loginMode() const noexcept
{
    return m_loginMode;
}

void AsterFensUserInfo::setLoginMode(AsterFensUserInfo::LoginMode loginMode) noexcept
{
    m_loginMode = loginMode;
}

bool AsterFensUserInfo::isValid() const noexcept
{
    return m_brokerId.size() <= MaxBrokerIdLength && m_brokerId.find('\0') == std::string::npos &&
           m_userId.size() <= MaxUserIdLength && m_userId.find('\0') == std::string::npos &&
           (m_loginMode == AsterFensUserInfo::LoginMode::Trade || m_loginMode == AsterFensUserInfo::LoginMode::Transfer);
}

bool AsterFensUserInfo::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_userId.empty() && m_loginMode == AsterFensUserInfo::LoginMode::Trade;
}

void AsterFensUserInfo::clear() noexcept
{
    *this = AsterFensUserInfo();
}
