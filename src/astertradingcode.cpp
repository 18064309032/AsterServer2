#include "asterctpfields.h"

#include "astertradingcode.h"

AsterTradingCode::AsterTradingCode()
    : m_brokerId()
    , m_investorId()
    , m_exchangeCode()
    , m_investUnitId()
    , m_clientId()
    , m_branchId()
    , m_active(false)
    , m_clientType(ClientType::Unknown)
    , m_businessType(Aster::BusinessType::Unknown)
{
}

const std::string& AsterTradingCode::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterTradingCode::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterTradingCode::investorId() const noexcept
{
    return m_investorId;
}

void AsterTradingCode::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterTradingCode::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterTradingCode::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterTradingCode::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterTradingCode::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterTradingCode::clientId() const noexcept
{
    return m_clientId;
}

void AsterTradingCode::setClientId(const std::string& clientId)
{
    m_clientId = clientId;
}

const std::string& AsterTradingCode::branchId() const noexcept
{
    return m_branchId;
}

void AsterTradingCode::setBranchId(const std::string& branchId)
{
    m_branchId = branchId;
}

bool AsterTradingCode::isActive() const noexcept
{
    return m_active;
}

void AsterTradingCode::setActive(bool active) noexcept
{
    m_active = active;
}

AsterTradingCode::ClientType AsterTradingCode::clientType() const noexcept
{
    return m_clientType;
}

void AsterTradingCode::setClientType(ClientType clientType) noexcept
{
    m_clientType = clientType;
}

Aster::BusinessType AsterTradingCode::businessType() const noexcept
{
    return m_businessType;
}

void AsterTradingCode::setBusinessType(Aster::BusinessType businessType) noexcept
{
    m_businessType = businessType;
}

bool AsterTradingCode::isValid() const noexcept
{
    return m_clientType >= ClientType::Unknown &&
           m_clientType <= ClientType::MarketMaker &&
           m_businessType >= Aster::BusinessType::Unknown &&
           m_businessType <= Aster::BusinessType::Stock &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_exchangeCode, 8) &&
           Aster::isValidCtpCode(m_clientId, 10) &&
           m_clientType != ClientType::Unknown;
}

bool AsterTradingCode::isEmpty() const noexcept
{
    return m_brokerId.empty() &&
           m_investorId.empty() &&
           m_exchangeCode.empty() &&
           m_investUnitId.empty() &&
           m_clientId.empty() &&
           m_branchId.empty() &&
           !m_active &&
           m_clientType == ClientType::Unknown &&
           m_businessType == Aster::BusinessType::Unknown;
}

void AsterTradingCode::clear()
{
    *this = AsterTradingCode();
}
