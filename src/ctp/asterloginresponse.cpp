#include "asterloginresponse.h"

AsterLoginResponse::AsterLoginResponse(const std::string& brokerCode, const std::string& userId)
    : m_brokerCode(brokerCode),
      m_userId(userId),
      m_tradingDay(),
      m_loginTime(),
      m_systemName(),
      m_systemVersion(),
      m_maxOrderRef(),
      m_frontId(0),
      m_sessionId(0),
      m_hasSessionIdentity(false),
      m_shfeTime(),
      m_dceTime(),
      m_czceTime(),
      m_cffexTime(),
      m_ineTime(),
      m_gfexTime()
{
}

const std::string& AsterLoginResponse::brokerCode() const noexcept
{
    return m_brokerCode;
}

const std::string& AsterLoginResponse::userId() const noexcept
{
    return m_userId;
}

const AsterDate& AsterLoginResponse::tradingDay() const noexcept
{
    return m_tradingDay;
}

void AsterLoginResponse::setTradingDay(const AsterDate& tradingDay) noexcept
{
    m_tradingDay = tradingDay;
}

const AsterTime& AsterLoginResponse::loginTime() const noexcept
{
    return m_loginTime;
}

void AsterLoginResponse::setLoginTime(const AsterTime& loginTime) noexcept
{
    m_loginTime = loginTime;
}

const std::string& AsterLoginResponse::systemName() const noexcept
{
    return m_systemName;
}

void AsterLoginResponse::setSystemName(const std::string& systemName)
{
    m_systemName = systemName;
}

const std::string& AsterLoginResponse::systemVersion() const noexcept
{
    return m_systemVersion;
}

void AsterLoginResponse::setSystemVersion(const std::string& systemVersion)
{
    m_systemVersion = systemVersion;
}

const std::string& AsterLoginResponse::maxOrderRef() const noexcept
{
    return m_maxOrderRef;
}

void AsterLoginResponse::setMaxOrderRef(const std::string& maxOrderRef)
{
    m_maxOrderRef = maxOrderRef;
}

int AsterLoginResponse::frontId() const noexcept
{
    return m_frontId;
}

int AsterLoginResponse::sessionId() const noexcept
{
    return m_sessionId;
}

bool AsterLoginResponse::hasSessionIdentity() const noexcept
{
    return m_hasSessionIdentity;
}

void AsterLoginResponse::setSessionIdentity(int frontId, int sessionId) noexcept
{
    m_frontId = frontId;
    m_sessionId = sessionId;
    m_hasSessionIdentity = true;
}

const AsterTime& AsterLoginResponse::shfeTime() const noexcept
{
    return m_shfeTime;
}

void AsterLoginResponse::setShfeTime(const AsterTime& time) noexcept
{
    m_shfeTime = time;
}

const AsterTime& AsterLoginResponse::dceTime() const noexcept
{
    return m_dceTime;
}

void AsterLoginResponse::setDceTime(const AsterTime& time) noexcept
{
    m_dceTime = time;
}

const AsterTime& AsterLoginResponse::czceTime() const noexcept
{
    return m_czceTime;
}

void AsterLoginResponse::setCzceTime(const AsterTime& time) noexcept
{
    m_czceTime = time;
}

const AsterTime& AsterLoginResponse::cffexTime() const noexcept
{
    return m_cffexTime;
}

void AsterLoginResponse::setCffexTime(const AsterTime& time) noexcept
{
    m_cffexTime = time;
}

const AsterTime& AsterLoginResponse::ineTime() const noexcept
{
    return m_ineTime;
}

void AsterLoginResponse::setIneTime(const AsterTime& time) noexcept
{
    m_ineTime = time;
}

const AsterTime& AsterLoginResponse::gfexTime() const noexcept
{
    return m_gfexTime;
}

void AsterLoginResponse::setGfexTime(const AsterTime& time) noexcept
{
    m_gfexTime = time;
}
