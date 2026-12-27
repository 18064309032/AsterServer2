#include <cmath>
#include <limits>

#include "astertrade.h"

AsterTrade::AsterTrade()
    : m_brokerId()
    , m_investorId()
    , m_userId()
    , m_investUnitId()
    , m_exchangeCode()
    , m_instrumentCode()
    , m_nativeInstrumentCode()
    , m_tradeId()
    , m_orderRef()
    , m_orderSysId()
    , m_orderLocalId()
    , m_brokerOrderSequence(0)
    , m_sequence(0)
    , m_settlementId(0)
    , m_direction(Aster::Direction::Unknown)
    , m_offsetFlag(Aster::OffsetFlag::Unknown)
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_price(std::numeric_limits<double>::quiet_NaN())
    , m_volume(0)
    , m_type(Aster::TradeType::Unknown)
    , m_priceSource(AsterTrade::PriceSource::Unknown)
    , m_source(AsterTrade::Source::Unknown)
    , m_tradingRole(AsterTrade::TradingRole::Unknown)
    , m_tradingDate()
    , m_tradeTime()
    , m_exchangeInstrumentCode()
    , m_clientId()
    , m_businessUnit()
    , m_participantId()
    , m_clearingParticipantId()
    , m_traderId()
{
}

const std::string& AsterTrade::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterTrade::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterTrade::investorId() const noexcept
{
    return m_investorId;
}

void AsterTrade::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterTrade::userId() const noexcept
{
    return m_userId;
}

void AsterTrade::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::string& AsterTrade::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterTrade::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterTrade::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterTrade::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterTrade::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterTrade::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterTrade::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterTrade::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterTrade::tradeId() const noexcept
{
    return m_tradeId;
}

void AsterTrade::setTradeId(const std::string& tradeId)
{
    m_tradeId = tradeId;
}

const std::string& AsterTrade::orderRef() const noexcept
{
    return m_orderRef;
}

void AsterTrade::setOrderRef(const std::string& orderRef)
{
    m_orderRef = orderRef;
}

const std::string& AsterTrade::orderSysId() const noexcept
{
    return m_orderSysId;
}

void AsterTrade::setOrderSysId(const std::string& orderSysId)
{
    m_orderSysId = orderSysId;
}

const std::string& AsterTrade::orderLocalId() const noexcept
{
    return m_orderLocalId;
}

void AsterTrade::setOrderLocalId(const std::string& orderLocalId)
{
    m_orderLocalId = orderLocalId;
}

int AsterTrade::brokerOrderSequence() const noexcept
{
    return m_brokerOrderSequence;
}

void AsterTrade::setBrokerOrderSequence(int brokerOrderSequence) noexcept
{
    m_brokerOrderSequence = brokerOrderSequence;
}

int AsterTrade::sequence() const noexcept
{
    return m_sequence;
}

void AsterTrade::setSequence(int sequence) noexcept
{
    m_sequence = sequence;
}

int AsterTrade::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterTrade::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

Aster::Direction AsterTrade::direction() const noexcept
{
    return m_direction;
}

void AsterTrade::setDirection(Aster::Direction direction) noexcept
{
    m_direction = direction;
}

Aster::OffsetFlag AsterTrade::offsetFlag() const noexcept
{
    return m_offsetFlag;
}

void AsterTrade::setOffsetFlag(Aster::OffsetFlag offsetFlag) noexcept
{
    m_offsetFlag = offsetFlag;
}

Aster::HedgeFlag AsterTrade::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterTrade::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

double AsterTrade::price() const noexcept
{
    return m_price;
}

void AsterTrade::setPrice(double price) noexcept
{
    m_price = price;
}

int AsterTrade::volume() const noexcept
{
    return m_volume;
}

void AsterTrade::setVolume(int volume) noexcept
{
    m_volume = volume;
}

Aster::TradeType AsterTrade::type() const noexcept
{
    return m_type;
}

void AsterTrade::setType(Aster::TradeType type) noexcept
{
    m_type = type;
}

AsterTrade::PriceSource AsterTrade::priceSource() const noexcept
{
    return m_priceSource;
}

void AsterTrade::setPriceSource(AsterTrade::PriceSource priceSource) noexcept
{
    m_priceSource = priceSource;
}

AsterTrade::Source AsterTrade::source() const noexcept
{
    return m_source;
}

void AsterTrade::setSource(AsterTrade::Source source) noexcept
{
    m_source = source;
}

AsterTrade::TradingRole AsterTrade::tradingRole() const noexcept
{
    return m_tradingRole;
}

void AsterTrade::setTradingRole(AsterTrade::TradingRole tradingRole) noexcept
{
    m_tradingRole = tradingRole;
}

AsterDate AsterTrade::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterTrade::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

AsterDateTime AsterTrade::tradeTime() const
{
    return m_tradeTime;
}

void AsterTrade::setTradeTime(const AsterDateTime& tradeTime)
{
    m_tradeTime = tradeTime;
}

const std::string& AsterTrade::exchangeInstrumentCode() const noexcept
{
    return m_exchangeInstrumentCode;
}

void AsterTrade::setExchangeInstrumentCode(const std::string& exchangeInstrumentCode)
{
    m_exchangeInstrumentCode = exchangeInstrumentCode;
}

const std::string& AsterTrade::clientId() const noexcept
{
    return m_clientId;
}

void AsterTrade::setClientId(const std::string& clientId)
{
    m_clientId = clientId;
}

const std::string& AsterTrade::businessUnit() const noexcept
{
    return m_businessUnit;
}

void AsterTrade::setBusinessUnit(const std::string& businessUnit)
{
    m_businessUnit = businessUnit;
}

const std::string& AsterTrade::participantId() const noexcept
{
    return m_participantId;
}

void AsterTrade::setParticipantId(const std::string& participantId)
{
    m_participantId = participantId;
}

const std::string& AsterTrade::clearingParticipantId() const noexcept
{
    return m_clearingParticipantId;
}

void AsterTrade::setClearingParticipantId(const std::string& clearingParticipantId)
{
    m_clearingParticipantId = clearingParticipantId;
}

const std::string& AsterTrade::traderId() const noexcept
{
    return m_traderId;
}

void AsterTrade::setTraderId(const std::string& traderId)
{
    m_traderId = traderId;
}

bool AsterTrade::isValid() const noexcept
{
    if (!hasText(m_brokerId) || !hasText(m_investorId) || !hasText(m_tradeId) ||
        !isValidCode(m_exchangeCode) || (!m_nativeInstrumentCode.empty() && !isValidCode(m_nativeInstrumentCode)) ||
        !isValidCode(m_instrumentCode))
    {
        return false;
    }
    if (m_direction <= Aster::Direction::Unknown || m_direction > Aster::Direction::Sell ||
        m_offsetFlag <= Aster::OffsetFlag::Unknown || m_offsetFlag > Aster::OffsetFlag::LocalForceClose ||
        m_hedgeFlag <= Aster::HedgeFlag::Unknown || m_hedgeFlag > Aster::HedgeFlag::HedgeSpec ||
        m_type <= Aster::TradeType::Unknown || m_type > Aster::TradeType::SplitCombination ||
        m_priceSource < AsterTrade::PriceSource::Unknown || m_priceSource > AsterTrade::PriceSource::OTC ||
        m_source <= AsterTrade::Source::Unknown || m_source > AsterTrade::Source::Query ||
        m_tradingRole < AsterTrade::TradingRole::Unknown || m_tradingRole > AsterTrade::TradingRole::Maker)
    {
        return false;
    }
    return std::isfinite(m_price) && m_price > 0.0 && m_volume > 0 &&
           m_tradingDate.isValid() && m_tradeTime.isValid();
}

bool AsterTrade::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_investorId.empty() && m_userId.empty() && m_investUnitId.empty() &&
           m_exchangeCode.empty() && m_instrumentCode.empty() && m_nativeInstrumentCode.empty() &&
           m_tradeId.empty() && m_orderRef.empty() &&
           m_orderSysId.empty() && m_orderLocalId.empty() && m_brokerOrderSequence == 0 &&
           m_sequence == 0 && m_settlementId == 0 && m_direction == Aster::Direction::Unknown &&
           m_offsetFlag == Aster::OffsetFlag::Unknown && m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           std::isnan(m_price) && m_volume == 0 && m_type == Aster::TradeType::Unknown &&
           m_priceSource == AsterTrade::PriceSource::Unknown && m_source == AsterTrade::Source::Unknown &&
           m_tradingRole == AsterTrade::TradingRole::Unknown && m_tradingDate.isNull() &&
           m_tradeTime.isNull() &&
           m_exchangeInstrumentCode.empty() &&
           m_clientId.empty() &&
           m_businessUnit.empty() &&
           m_participantId.empty() &&
           m_clearingParticipantId.empty() &&
           m_traderId.empty();
}

bool AsterTrade::isBuy() const noexcept
{
    return m_direction == Aster::Direction::Buy;
}

bool AsterTrade::isSell() const noexcept
{
    return m_direction == Aster::Direction::Sell;
}

bool AsterTrade::isOpen() const noexcept
{
    return m_offsetFlag == Aster::OffsetFlag::Open;
}

bool AsterTrade::isClose() const noexcept
{
    return m_offsetFlag >= Aster::OffsetFlag::Close && m_offsetFlag <= Aster::OffsetFlag::LocalForceClose;
}

bool AsterTrade::isCloseToday() const noexcept
{
    return m_offsetFlag == Aster::OffsetFlag::CloseToday;
}

bool AsterTrade::isCloseYesterday() const noexcept
{
    return m_offsetFlag == Aster::OffsetFlag::CloseYesterday;
}

void AsterTrade::clear()
{
    *this = AsterTrade();
}

bool AsterTrade::hasText(const std::string& text) noexcept
{
    return text.find_first_not_of(" \t\n\r\f\v") != std::string::npos && text.find('\0') == std::string::npos;
}

bool AsterTrade::isValidCode(const std::string& code) noexcept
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
