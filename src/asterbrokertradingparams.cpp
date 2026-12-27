#include "asterctpfields.h"

#include "asterbrokertradingparams.h"

AsterBrokerTradingParams::AsterBrokerTradingParams()
    : m_brokerId()
    , m_investorId()
    , m_accountId()
    , m_currency()
    , m_marginPriceType(MarginPriceType::Unknown)
    , m_profitAlgorithm(ProfitAlgorithm::Unknown)
    , m_closeProfitPolicy(CloseProfitPolicy::Unknown)
    , m_royaltyPriceType(RoyaltyPriceType::Unknown)
{
}

const std::string& AsterBrokerTradingParams::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterBrokerTradingParams::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterBrokerTradingParams::investorId() const noexcept
{
    return m_investorId;
}

void AsterBrokerTradingParams::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterBrokerTradingParams::accountId() const noexcept
{
    return m_accountId;
}

void AsterBrokerTradingParams::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterBrokerTradingParams::currency() const noexcept
{
    return m_currency;
}

void AsterBrokerTradingParams::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

AsterBrokerTradingParams::MarginPriceType AsterBrokerTradingParams::marginPriceType() const noexcept
{
    return m_marginPriceType;
}

void AsterBrokerTradingParams::setMarginPriceType(MarginPriceType marginPriceType) noexcept
{
    m_marginPriceType = marginPriceType;
}

AsterBrokerTradingParams::ProfitAlgorithm AsterBrokerTradingParams::profitAlgorithm() const noexcept
{
    return m_profitAlgorithm;
}

void AsterBrokerTradingParams::setProfitAlgorithm(ProfitAlgorithm profitAlgorithm) noexcept
{
    m_profitAlgorithm = profitAlgorithm;
}

AsterBrokerTradingParams::CloseProfitPolicy AsterBrokerTradingParams::closeProfitPolicy() const noexcept
{
    return m_closeProfitPolicy;
}

void AsterBrokerTradingParams::setCloseProfitPolicy(CloseProfitPolicy closeProfitPolicy) noexcept
{
    m_closeProfitPolicy = closeProfitPolicy;
}

AsterBrokerTradingParams::RoyaltyPriceType AsterBrokerTradingParams::royaltyPriceType() const noexcept
{
    return m_royaltyPriceType;
}

void AsterBrokerTradingParams::setRoyaltyPriceType(RoyaltyPriceType royaltyPriceType) noexcept
{
    m_royaltyPriceType = royaltyPriceType;
}

bool AsterBrokerTradingParams::isValid() const noexcept
{
    return m_marginPriceType > MarginPriceType::Unknown &&
           m_marginPriceType <= MarginPriceType::Open &&
           m_profitAlgorithm > ProfitAlgorithm::Unknown &&
           m_profitAlgorithm <= ProfitAlgorithm::Neither &&
           m_closeProfitPolicy >= CloseProfitPolicy::Unknown &&
           m_closeProfitPolicy <= CloseProfitPolicy::Exclude &&
           m_royaltyPriceType >= RoyaltyPriceType::Unknown &&
           m_royaltyPriceType <= RoyaltyPriceType::MaxLastAndPreviousSettlement &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           m_closeProfitPolicy != CloseProfitPolicy::Unknown;
}

bool AsterBrokerTradingParams::isEmpty() const noexcept
{
    return m_brokerId.empty() &&
           m_investorId.empty() &&
           m_accountId.empty() &&
           m_currency.empty() &&
           m_marginPriceType == MarginPriceType::Unknown &&
           m_profitAlgorithm == ProfitAlgorithm::Unknown &&
           m_closeProfitPolicy == CloseProfitPolicy::Unknown &&
           m_royaltyPriceType == RoyaltyPriceType::Unknown;
}

void AsterBrokerTradingParams::clear()
{
    *this = AsterBrokerTradingParams();
}
