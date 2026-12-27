#include "asterctpfields.h"

#include "asterinvestunit.h"

AsterInvestUnit::AsterInvestUnit()
    : m_brokerId()
    , m_investorId()
    , m_investUnitId()
    , m_name()
    , m_investorGroupId()
    , m_commissionModelId()
    , m_marginModelId()
    , m_accountId()
    , m_currency()
{
}

const std::string& AsterInvestUnit::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterInvestUnit::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterInvestUnit::investorId() const noexcept
{
    return m_investorId;
}

void AsterInvestUnit::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterInvestUnit::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterInvestUnit::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterInvestUnit::name() const noexcept
{
    return m_name;
}

void AsterInvestUnit::setName(const std::string& name)
{
    m_name = name;
}

const std::string& AsterInvestUnit::investorGroupId() const noexcept
{
    return m_investorGroupId;
}

void AsterInvestUnit::setInvestorGroupId(const std::string& investorGroupId)
{
    m_investorGroupId = investorGroupId;
}

const std::string& AsterInvestUnit::commissionModelId() const noexcept
{
    return m_commissionModelId;
}

void AsterInvestUnit::setCommissionModelId(const std::string& commissionModelId)
{
    m_commissionModelId = commissionModelId;
}

const std::string& AsterInvestUnit::marginModelId() const noexcept
{
    return m_marginModelId;
}

void AsterInvestUnit::setMarginModelId(const std::string& marginModelId)
{
    m_marginModelId = marginModelId;
}

const std::string& AsterInvestUnit::accountId() const noexcept
{
    return m_accountId;
}

void AsterInvestUnit::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterInvestUnit::currency() const noexcept
{
    return m_currency;
}

void AsterInvestUnit::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

bool AsterInvestUnit::isValid() const noexcept
{
    return Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_investUnitId, 16);
}

bool AsterInvestUnit::isEmpty() const noexcept
{
    return m_brokerId.empty() &&
           m_investorId.empty() &&
           m_investUnitId.empty() &&
           m_name.empty() &&
           m_investorGroupId.empty() &&
           m_commissionModelId.empty() &&
           m_marginModelId.empty() &&
           m_accountId.empty() &&
           m_currency.empty();
}

void AsterInvestUnit::clear()
{
    *this = AsterInvestUnit();
}
