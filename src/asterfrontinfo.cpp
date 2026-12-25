#include "asterfrontinfo.h"

AsterFrontInfo::AsterFrontInfo()
    : m_address()
    , m_queryFrequency(0)
    , m_ftdPackageFrequency(0)
{
}

AsterFrontInfo::AsterFrontInfo(const AsterCtpAddress& address, int queryFrequency, int ftdPackageFrequency)
    : AsterFrontInfo()
{
    setAddress(address);
    setQueryFrequency(queryFrequency);
    setFtdPackageFrequency(ftdPackageFrequency);
}

const AsterCtpAddress& AsterFrontInfo::address() const noexcept
{
    return m_address;
}

void AsterFrontInfo::setAddress(const AsterCtpAddress& address)
{
    m_address = address;
}

int AsterFrontInfo::queryFrequency() const noexcept
{
    return m_queryFrequency;
}

void AsterFrontInfo::setQueryFrequency(int queryFrequency) noexcept
{
    m_queryFrequency = queryFrequency;
}

int AsterFrontInfo::ftdPackageFrequency() const noexcept
{
    return m_ftdPackageFrequency;
}

void AsterFrontInfo::setFtdPackageFrequency(int ftdPackageFrequency) noexcept
{
    m_ftdPackageFrequency = ftdPackageFrequency;
}

bool AsterFrontInfo::isValid() const noexcept
{
    if (!m_address.isValid())
    {
        return false;
    }
    if (m_queryFrequency < 0)
    {
        return false;
    }
    if (m_ftdPackageFrequency < 0)
    {
        return false;
    }
    return true;
}

bool AsterFrontInfo::isEmpty() const noexcept
{
    return m_address.isEmpty() && m_queryFrequency == 0 && m_ftdPackageFrequency == 0;
}

void AsterFrontInfo::clear()
{
    *this = AsterFrontInfo();
}
