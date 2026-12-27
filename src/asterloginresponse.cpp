#include "asterctpfields.h"
#include "asterloginresponse.h"

AsterLoginResponse::AsterLoginResponse()
    : m_tradingDate()
    , m_loginTime()
    , m_brokerId()
    , m_userId()
    , m_systemName()
    , m_systemVersion()
    , m_frontId(0)
    , m_sessionId(0)
    , m_maxOrderRef()
    , m_shfeTime()
    , m_dceTime()
    , m_czceTime()
    , m_ffexTime()
    , m_ineTime()
    , m_gfexTime()
{
}

AsterDate AsterLoginResponse::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterLoginResponse::setTradingDate(AsterDate tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

AsterTime AsterLoginResponse::loginTime() const noexcept
{
    return m_loginTime;
}

void AsterLoginResponse::setLoginTime(AsterTime loginTime) noexcept
{
    m_loginTime = loginTime;
}

const std::string& AsterLoginResponse::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterLoginResponse::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterLoginResponse::userId() const noexcept
{
    return m_userId;
}

void AsterLoginResponse::setUserId(const std::string& userId)
{
    m_userId = userId;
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

int AsterLoginResponse::frontId() const noexcept
{
    return m_frontId;
}

void AsterLoginResponse::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterLoginResponse::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterLoginResponse::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

const std::string& AsterLoginResponse::maxOrderRef() const noexcept
{
    return m_maxOrderRef;
}

void AsterLoginResponse::setMaxOrderRef(const std::string& maxOrderRef)
{
    m_maxOrderRef = maxOrderRef;
}

AsterTime AsterLoginResponse::shfeTime() const noexcept
{
    return m_shfeTime;
}

void AsterLoginResponse::setShfeTime(AsterTime shfeTime) noexcept
{
    m_shfeTime = shfeTime;
}

AsterTime AsterLoginResponse::dceTime() const noexcept
{
    return m_dceTime;
}

void AsterLoginResponse::setDceTime(AsterTime dceTime) noexcept
{
    m_dceTime = dceTime;
}

AsterTime AsterLoginResponse::czceTime() const noexcept
{
    return m_czceTime;
}

void AsterLoginResponse::setCzceTime(AsterTime czceTime) noexcept
{
    m_czceTime = czceTime;
}

AsterTime AsterLoginResponse::ffexTime() const noexcept
{
    return m_ffexTime;
}

void AsterLoginResponse::setFfexTime(AsterTime ffexTime) noexcept
{
    m_ffexTime = ffexTime;
}

AsterTime AsterLoginResponse::ineTime() const noexcept
{
    return m_ineTime;
}

void AsterLoginResponse::setIneTime(AsterTime ineTime) noexcept
{
    m_ineTime = ineTime;
}

AsterTime AsterLoginResponse::gfexTime() const noexcept
{
    return m_gfexTime;
}

void AsterLoginResponse::setGfexTime(AsterTime gfexTime) noexcept
{
    m_gfexTime = gfexTime;
}

bool AsterLoginResponse::isValid() const noexcept
{
    return m_tradingDate.isValid() && m_loginTime.isValid() && m_frontId != 0 && m_sessionId != 0 &&
           Aster::isValidCtpCode(m_brokerId, 10) && Aster::isValidCtpCode(m_userId, 15) &&
           (m_maxOrderRef.empty() || Aster::isValidCtpCode(m_maxOrderRef, 12));
}

bool AsterLoginResponse::isEmpty() const noexcept
{
    return m_tradingDate.isNull() && m_loginTime.isNull() && m_brokerId.empty() && m_userId.empty() &&
           m_systemName.empty() && m_systemVersion.empty() && m_frontId == 0 &&
           m_sessionId == 0 && m_maxOrderRef.empty() && m_shfeTime.isNull() &&
           m_dceTime.isNull() && m_czceTime.isNull() && m_ffexTime.isNull() &&
           m_ineTime.isNull() && m_gfexTime.isNull();
}

void AsterLoginResponse::clear()
{
    *this = AsterLoginResponse();
}
