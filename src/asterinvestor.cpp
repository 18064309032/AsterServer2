#include "asterinvestor.h"

AsterInvestor::AsterInvestor()
    : m_brokerId()
    , m_investorId()
    , m_investorGroupId()
    , m_name()
    , m_idCardType(Aster::IdCardType::Unknown)
    , m_idCardNumber()
    , m_active(false)
    , m_telephone()
    , m_address()
    , m_openDate()
    , m_mobile()
    , m_commissionModelId()
    , m_marginModelId()
    , m_orderFrequencyControlled(false)
    , m_openVolumeLimited(false)
{
}

const std::string& AsterInvestor::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterInvestor::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterInvestor::investorId() const noexcept
{
    return m_investorId;
}

void AsterInvestor::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterInvestor::investorGroupId() const noexcept
{
    return m_investorGroupId;
}

void AsterInvestor::setInvestorGroupId(const std::string& investorGroupId)
{
    m_investorGroupId = investorGroupId;
}

const std::string& AsterInvestor::name() const noexcept
{
    return m_name;
}

void AsterInvestor::setName(const std::string& name)
{
    m_name = name;
}

Aster::IdCardType AsterInvestor::idCardType() const noexcept
{
    return m_idCardType;
}

void AsterInvestor::setIdCardType(Aster::IdCardType idCardType) noexcept
{
    m_idCardType = idCardType;
}

const std::string& AsterInvestor::idCardNumber() const noexcept
{
    return m_idCardNumber;
}

void AsterInvestor::setIdCardNumber(const std::string& idCardNumber)
{
    m_idCardNumber = idCardNumber;
}

bool AsterInvestor::isActive() const noexcept
{
    return m_active;
}

void AsterInvestor::setActive(bool active) noexcept
{
    m_active = active;
}

const std::string& AsterInvestor::telephone() const noexcept
{
    return m_telephone;
}

void AsterInvestor::setTelephone(const std::string& telephone)
{
    m_telephone = telephone;
}

const std::string& AsterInvestor::address() const noexcept
{
    return m_address;
}

void AsterInvestor::setAddress(const std::string& address)
{
    m_address = address;
}

AsterDate AsterInvestor::openDate() const noexcept
{
    return m_openDate;
}

void AsterInvestor::setOpenDate(const AsterDate& openDate) noexcept
{
    m_openDate = openDate;
}

const std::string& AsterInvestor::mobile() const noexcept
{
    return m_mobile;
}

void AsterInvestor::setMobile(const std::string& mobile)
{
    m_mobile = mobile;
}

const std::string& AsterInvestor::commissionModelId() const noexcept
{
    return m_commissionModelId;
}

void AsterInvestor::setCommissionModelId(const std::string& commissionModelId)
{
    m_commissionModelId = commissionModelId;
}

const std::string& AsterInvestor::marginModelId() const noexcept
{
    return m_marginModelId;
}

void AsterInvestor::setMarginModelId(const std::string& marginModelId)
{
    m_marginModelId = marginModelId;
}

bool AsterInvestor::isOrderFrequencyControlled() const noexcept
{
    return m_orderFrequencyControlled;
}

void AsterInvestor::setOrderFrequencyControlled(bool orderFrequencyControlled) noexcept
{
    m_orderFrequencyControlled = orderFrequencyControlled;
}

bool AsterInvestor::isOpenVolumeLimited() const noexcept
{
    return m_openVolumeLimited;
}

void AsterInvestor::setOpenVolumeLimited(bool openVolumeLimited) noexcept
{
    m_openVolumeLimited = openVolumeLimited;
}

bool AsterInvestor::isValid() const noexcept
{
    return isValidCode(m_brokerId) && isValidCode(m_investorId) &&
           m_idCardType >= Aster::IdCardType::Unknown && m_idCardType <= Aster::IdCardType::Other &&
           (m_investorGroupId.empty() || isValidCode(m_investorGroupId)) &&
           (m_commissionModelId.empty() || isValidCode(m_commissionModelId)) &&
           (m_marginModelId.empty() || isValidCode(m_marginModelId)) &&
           m_idCardNumber.find('\0') == std::string::npos;
}

bool AsterInvestor::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_investorId.empty() && m_investorGroupId.empty() && m_name.empty() &&
           m_idCardType == Aster::IdCardType::Unknown && m_idCardNumber.empty() && !m_active &&
           m_telephone.empty() && m_address.empty() && m_openDate.isNull() && m_mobile.empty() &&
           m_commissionModelId.empty() && m_marginModelId.empty() && !m_orderFrequencyControlled &&
           !m_openVolumeLimited;
}

void AsterInvestor::clear()
{
    *this = AsterInvestor();
}

bool AsterInvestor::isValidCode(const std::string& code) noexcept
{
    for (const unsigned char character : code)
    {
        if (character <= 0x20 || character == 0x7f)
        {
            return false;
        }
    }
    return !code.empty();
}
