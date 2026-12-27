#include "asterctpfields.h"
#include "astersettlementconfirm.h"

AsterSettlementConfirm::AsterSettlementConfirm()
    : m_brokerId()
    , m_investorId()
    , m_accountId()
    , m_currency()
    , m_settlementId(0)
    , m_confirmDate()
    , m_confirmTime()
{
}

const std::string& AsterSettlementConfirm::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterSettlementConfirm::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterSettlementConfirm::investorId() const noexcept
{
    return m_investorId;
}

void AsterSettlementConfirm::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterSettlementConfirm::accountId() const noexcept
{
    return m_accountId;
}

void AsterSettlementConfirm::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterSettlementConfirm::currency() const noexcept
{
    return m_currency;
}

void AsterSettlementConfirm::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

int AsterSettlementConfirm::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterSettlementConfirm::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

AsterDate AsterSettlementConfirm::confirmDate() const noexcept
{
    return m_confirmDate;
}

void AsterSettlementConfirm::setConfirmDate(AsterDate confirmDate) noexcept
{
    m_confirmDate = confirmDate;
}

AsterTime AsterSettlementConfirm::confirmTime() const noexcept
{
    return m_confirmTime;
}

void AsterSettlementConfirm::setConfirmTime(AsterTime confirmTime) noexcept
{
    m_confirmTime = confirmTime;
}

bool AsterSettlementConfirm::isValid() const noexcept
{
    return Aster::isValidCtpCode(m_brokerId, 10) && Aster::isValidCtpCode(m_investorId, 12) &&
           (m_accountId.empty() || Aster::isValidCtpCode(m_accountId, 12)) &&
           (m_currency.empty() || Aster::isValidCtpCode(m_currency, 3)) && m_settlementId >= 0 &&
           m_confirmDate.isValid() && m_confirmTime.isValid();
}

bool AsterSettlementConfirm::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_investorId.empty() && m_accountId.empty() && m_currency.empty() &&
           m_settlementId == 0 && m_confirmDate.isNull() && m_confirmTime.isNull();
}

void AsterSettlementConfirm::clear()
{
    *this = AsterSettlementConfirm();
}
