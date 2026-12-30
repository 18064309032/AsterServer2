#include "asteruser.h"

AsterUser::AsterUser(const std::string& username)
    : m_id(0),
      m_username(username),
      m_displayName(),
      m_passwordHash(),
      m_admin(false),
      m_enabled(false),
      m_email(),
      m_phone(),
      m_createdAt(),
      m_updatedAt(),
      m_lastLoginAt(),
      m_lastLoginIp()
{
}

std::int64_t AsterUser::id() const noexcept
{
    return m_id;
}

const std::string& AsterUser::username() const noexcept
{
    return m_username;
}

const std::string& AsterUser::displayName() const noexcept
{
    return m_displayName;
}

const std::string& AsterUser::passwordHash() const noexcept
{
    return m_passwordHash;
}

bool AsterUser::isAdmin() const noexcept
{
    return m_admin;
}

bool AsterUser::isEnabled() const noexcept
{
    return m_enabled;
}

const std::string& AsterUser::email() const noexcept
{
    return m_email;
}

const std::string& AsterUser::phone() const noexcept
{
    return m_phone;
}

const AsterDateTime& AsterUser::createdAt() const noexcept
{
    return m_createdAt;
}

const AsterDateTime& AsterUser::updatedAt() const noexcept
{
    return m_updatedAt;
}

const AsterDateTime& AsterUser::lastLoginAt() const noexcept
{
    return m_lastLoginAt;
}

const std::string& AsterUser::lastLoginIp() const noexcept
{
    return m_lastLoginIp;
}

void AsterUser::setId(std::int64_t id) noexcept
{
    m_id = id;
}

void AsterUser::setDisplayName(const std::string& displayName)
{
    m_displayName = displayName;
}

void AsterUser::setPasswordHash(const std::string& passwordHash)
{
    m_passwordHash = passwordHash;
}

void AsterUser::setAdmin(bool admin) noexcept
{
    m_admin = admin;
}

void AsterUser::setEnabled(bool enabled) noexcept
{
    m_enabled = enabled;
}

void AsterUser::setEmail(const std::string& email)
{
    m_email = email;
}

void AsterUser::setPhone(const std::string& phone)
{
    m_phone = phone;
}

void AsterUser::setCreatedAt(const AsterDateTime& createdAt)
{
    m_createdAt = createdAt;
}

void AsterUser::setUpdatedAt(const AsterDateTime& updatedAt)
{
    m_updatedAt = updatedAt;
}

void AsterUser::setLastLoginAt(const AsterDateTime& lastLoginAt)
{
    m_lastLoginAt = lastLoginAt;
}

void AsterUser::setLastLoginIp(const std::string& lastLoginIp)
{
    m_lastLoginIp = lastLoginIp;
}
