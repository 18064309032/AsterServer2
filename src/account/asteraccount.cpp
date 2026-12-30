#include "asteraccount.h"

AsterAccount::AsterAccount(const std::string& environment, const std::string& brokerCode, const std::string& userId)
    : m_id(0),
      m_name(),
      m_brokerCode(brokerCode),
      m_brokerName(),
      m_userId(userId),
      m_investorId(),
      m_accountId(),
      m_environment(environment),
      m_mdFronts(),
      m_tdFronts(),
      m_appId(),
      m_productInfo(),
      m_enabled(false),
      m_description()
{
}

std::int64_t AsterAccount::id() const noexcept
{
    return m_id;
}

const std::string& AsterAccount::name() const noexcept
{
    return m_name;
}

const std::string& AsterAccount::brokerCode() const noexcept
{
    return m_brokerCode;
}

const std::string& AsterAccount::brokerName() const noexcept
{
    return m_brokerName;
}

const std::string& AsterAccount::userId() const noexcept
{
    return m_userId;
}

const std::string& AsterAccount::investorId() const noexcept
{
    return m_investorId;
}

const std::string& AsterAccount::accountId() const noexcept
{
    return m_accountId;
}

const std::string& AsterAccount::environment() const noexcept
{
    return m_environment;
}

const std::vector<std::string>& AsterAccount::mdFronts() const noexcept
{
    return m_mdFronts;
}

const std::vector<std::string>& AsterAccount::tdFronts() const noexcept
{
    return m_tdFronts;
}

const std::string& AsterAccount::appId() const noexcept
{
    return m_appId;
}

const std::string& AsterAccount::productInfo() const noexcept
{
    return m_productInfo;
}

bool AsterAccount::isEnabled() const noexcept
{
    return m_enabled;
}

const std::string& AsterAccount::description() const noexcept
{
    return m_description;
}

void AsterAccount::setId(std::int64_t id) noexcept
{
    m_id = id;
}

void AsterAccount::setName(const std::string& name)
{
    m_name = name;
}

void AsterAccount::setBrokerName(const std::string& brokerName)
{
    m_brokerName = brokerName;
}

void AsterAccount::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

void AsterAccount::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

void AsterAccount::setMdFronts(const std::vector<std::string>& fronts)
{
    m_mdFronts = fronts;
}

void AsterAccount::setTdFronts(const std::vector<std::string>& fronts)
{
    m_tdFronts = fronts;
}

void AsterAccount::setAppId(const std::string& appId)
{
    m_appId = appId;
}

void AsterAccount::setProductInfo(const std::string& productInfo)
{
    m_productInfo = productInfo;
}

void AsterAccount::setEnabled(bool enabled) noexcept
{
    m_enabled = enabled;
}

void AsterAccount::setDescription(const std::string& description)
{
    m_description = description;
}
