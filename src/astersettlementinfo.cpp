#include "asterctpfields.h"
#include "astersettlementinfo.h"

AsterSettlementInfo::AsterSettlementInfo()
    : m_tradingDate()
    , m_brokerId()
    , m_investorId()
    , m_accountId()
    , m_currency()
    , m_settlementId(0)
    , m_sequence(0)
    , m_content()
{
}

AsterDate AsterSettlementInfo::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterSettlementInfo::setTradingDate(AsterDate tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

const std::string& AsterSettlementInfo::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterSettlementInfo::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterSettlementInfo::investorId() const noexcept
{
    return m_investorId;
}

void AsterSettlementInfo::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterSettlementInfo::accountId() const noexcept
{
    return m_accountId;
}

void AsterSettlementInfo::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterSettlementInfo::currency() const noexcept
{
    return m_currency;
}

void AsterSettlementInfo::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

int AsterSettlementInfo::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterSettlementInfo::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

int AsterSettlementInfo::sequence() const noexcept
{
    return m_sequence;
}

void AsterSettlementInfo::setSequence(int sequence) noexcept
{
    m_sequence = sequence;
}

const std::string& AsterSettlementInfo::content() const noexcept
{
    return m_content;
}

void AsterSettlementInfo::setContent(const std::string& content)
{
    m_content = content;
}

bool AsterSettlementInfo::isValid() const noexcept
{
    return Aster::isValidCtpCode(m_brokerId, 10) && Aster::isValidCtpCode(m_investorId, 12) &&
           (m_accountId.empty() || Aster::isValidCtpCode(m_accountId, 12)) &&
           (m_currency.empty() || Aster::isValidCtpCode(m_currency, 3)) && m_settlementId >= 0 &&
           m_tradingDate.isValid() && m_sequence >= 0 && !m_content.empty();
}

bool AsterSettlementInfo::isEmpty() const noexcept
{
    return m_tradingDate.isNull() && m_brokerId.empty() && m_investorId.empty() && m_accountId.empty() &&
           m_currency.empty() && m_settlementId == 0 && m_sequence == 0 && m_content.empty();
}

void AsterSettlementInfo::clear()
{
    *this = AsterSettlementInfo();
}
