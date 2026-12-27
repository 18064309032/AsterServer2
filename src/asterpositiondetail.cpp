#include <cmath>
#include <limits>

#include "asterpositiondetail.h"

AsterPositionDetail::AsterPositionDetail()
    : m_brokerId()
    , m_investorId()
    , m_exchangeCode()
    , m_instrumentCode()
    , m_nativeInstrumentCode()
    , m_investUnitId()
    , m_combinationInstrumentCode()
    , m_tradeId()
    , m_direction(Aster::Direction::Unknown)
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_tradeType(Aster::TradeType::Unknown)
    , m_specialPositionType(AsterPositionDetail::SpecialType::Unknown)
    , m_openDate()
    , m_openPrice(std::numeric_limits<double>::quiet_NaN())
    , m_volume(0)
    , m_closeVolume(0)
    , m_closeAmount(std::numeric_limits<double>::quiet_NaN())
    , m_timeFirstVolume(0)
    , m_closeProfitByDate(std::numeric_limits<double>::quiet_NaN())
    , m_closeProfitByTrade(std::numeric_limits<double>::quiet_NaN())
    , m_positionProfitByDate(std::numeric_limits<double>::quiet_NaN())
    , m_positionProfitByTrade(std::numeric_limits<double>::quiet_NaN())
    , m_margin(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_marginRateByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_marginRateByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_previousSettlementPrice(std::numeric_limits<double>::quiet_NaN())
    , m_settlementPrice(std::numeric_limits<double>::quiet_NaN())
    , m_tradingDate()
    , m_settlementId(0)
{
}

const std::string& AsterPositionDetail::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterPositionDetail::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterPositionDetail::investorId() const noexcept
{
    return m_investorId;
}

void AsterPositionDetail::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterPositionDetail::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterPositionDetail::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterPositionDetail::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterPositionDetail::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterPositionDetail::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterPositionDetail::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterPositionDetail::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterPositionDetail::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterPositionDetail::combinationInstrumentCode() const noexcept
{
    return m_combinationInstrumentCode;
}

void AsterPositionDetail::setCombinationInstrumentCode(const std::string& combinationInstrumentCode)
{
    m_combinationInstrumentCode = combinationInstrumentCode;
}

const std::string& AsterPositionDetail::tradeId() const noexcept
{
    return m_tradeId;
}

void AsterPositionDetail::setTradeId(const std::string& tradeId)
{
    m_tradeId = tradeId;
}

Aster::Direction AsterPositionDetail::direction() const noexcept
{
    return m_direction;
}

void AsterPositionDetail::setDirection(Aster::Direction direction) noexcept
{
    m_direction = direction;
}

Aster::HedgeFlag AsterPositionDetail::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterPositionDetail::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

Aster::TradeType AsterPositionDetail::tradeType() const noexcept
{
    return m_tradeType;
}

void AsterPositionDetail::setTradeType(Aster::TradeType tradeType) noexcept
{
    m_tradeType = tradeType;
}

AsterPositionDetail::SpecialType AsterPositionDetail::specialPositionType() const noexcept
{
    return m_specialPositionType;
}

void AsterPositionDetail::setSpecialPositionType(AsterPositionDetail::SpecialType specialPositionType) noexcept
{
    m_specialPositionType = specialPositionType;
}

AsterDate AsterPositionDetail::openDate() const noexcept
{
    return m_openDate;
}

void AsterPositionDetail::setOpenDate(const AsterDate& openDate) noexcept
{
    m_openDate = openDate;
}

double AsterPositionDetail::openPrice() const noexcept
{
    return m_openPrice;
}

void AsterPositionDetail::setOpenPrice(double openPrice) noexcept
{
    m_openPrice = openPrice;
}

int AsterPositionDetail::volume() const noexcept
{
    return m_volume;
}

void AsterPositionDetail::setVolume(int volume) noexcept
{
    m_volume = volume;
}

int AsterPositionDetail::closeVolume() const noexcept
{
    return m_closeVolume;
}

void AsterPositionDetail::setCloseVolume(int closeVolume) noexcept
{
    m_closeVolume = closeVolume;
}

double AsterPositionDetail::closeAmount() const noexcept
{
    return m_closeAmount;
}

void AsterPositionDetail::setCloseAmount(double closeAmount) noexcept
{
    m_closeAmount = closeAmount;
}

int AsterPositionDetail::timeFirstVolume() const noexcept
{
    return m_timeFirstVolume;
}

void AsterPositionDetail::setTimeFirstVolume(int timeFirstVolume) noexcept
{
    m_timeFirstVolume = timeFirstVolume;
}

double AsterPositionDetail::closeProfitByDate() const noexcept
{
    return m_closeProfitByDate;
}

void AsterPositionDetail::setCloseProfitByDate(double closeProfitByDate) noexcept
{
    m_closeProfitByDate = closeProfitByDate;
}

double AsterPositionDetail::closeProfitByTrade() const noexcept
{
    return m_closeProfitByTrade;
}

void AsterPositionDetail::setCloseProfitByTrade(double closeProfitByTrade) noexcept
{
    m_closeProfitByTrade = closeProfitByTrade;
}

double AsterPositionDetail::positionProfitByDate() const noexcept
{
    return m_positionProfitByDate;
}

void AsterPositionDetail::setPositionProfitByDate(double positionProfitByDate) noexcept
{
    m_positionProfitByDate = positionProfitByDate;
}

double AsterPositionDetail::positionProfitByTrade() const noexcept
{
    return m_positionProfitByTrade;
}

void AsterPositionDetail::setPositionProfitByTrade(double positionProfitByTrade) noexcept
{
    m_positionProfitByTrade = positionProfitByTrade;
}

double AsterPositionDetail::margin() const noexcept
{
    return m_margin;
}

void AsterPositionDetail::setMargin(double margin) noexcept
{
    m_margin = margin;
}

double AsterPositionDetail::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterPositionDetail::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

double AsterPositionDetail::marginRateByMoney() const noexcept
{
    return m_marginRateByMoney;
}

void AsterPositionDetail::setMarginRateByMoney(double marginRateByMoney) noexcept
{
    m_marginRateByMoney = marginRateByMoney;
}

double AsterPositionDetail::marginRateByVolume() const noexcept
{
    return m_marginRateByVolume;
}

void AsterPositionDetail::setMarginRateByVolume(double marginRateByVolume) noexcept
{
    m_marginRateByVolume = marginRateByVolume;
}

double AsterPositionDetail::previousSettlementPrice() const noexcept
{
    return m_previousSettlementPrice;
}

void AsterPositionDetail::setPreviousSettlementPrice(double previousSettlementPrice) noexcept
{
    m_previousSettlementPrice = previousSettlementPrice;
}

double AsterPositionDetail::settlementPrice() const noexcept
{
    return m_settlementPrice;
}

void AsterPositionDetail::setSettlementPrice(double settlementPrice) noexcept
{
    m_settlementPrice = settlementPrice;
}

AsterDate AsterPositionDetail::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterPositionDetail::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

int AsterPositionDetail::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterPositionDetail::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

bool AsterPositionDetail::isValid() const noexcept
{
    if (!isValidCode(m_brokerId) || !isValidCode(m_investorId) || !isValidCode(m_exchangeCode) ||
        (!m_nativeInstrumentCode.empty() && !isValidCode(m_nativeInstrumentCode)) ||
        !isValidCode(m_instrumentCode) || (!m_investUnitId.empty() && !isValidCode(m_investUnitId)) ||
        !hasText(m_tradeId) || (!m_combinationInstrumentCode.empty() && !hasText(m_combinationInstrumentCode)))
    {
        return false;
    }
    if (m_direction <= Aster::Direction::Unknown || m_direction > Aster::Direction::Sell ||
        m_hedgeFlag <= Aster::HedgeFlag::Unknown || m_hedgeFlag > Aster::HedgeFlag::HedgeSpec ||
        m_tradeType <= Aster::TradeType::Unknown || m_tradeType > Aster::TradeType::SplitCombination ||
        m_specialPositionType < AsterPositionDetail::SpecialType::Unknown ||
        m_specialPositionType > AsterPositionDetail::SpecialType::TAS)
    {
        return false;
    }
    if (!m_openDate.isValid() || !m_tradingDate.isValid() || m_openDate > m_tradingDate ||
        !std::isfinite(m_openPrice) || m_openPrice <= 0.0 || m_volume < 0 || m_closeVolume < 0 ||
        m_timeFirstVolume < 0 || m_settlementId < 0)
    {
        return false;
    }
    return !std::isinf(m_closeProfitByDate) && !std::isinf(m_closeProfitByTrade) &&
           !std::isinf(m_positionProfitByDate) && !std::isinf(m_positionProfitByTrade) &&
           isNonNegativeOrMissing(m_closeAmount) && isNonNegativeOrMissing(m_margin) &&
           isNonNegativeOrMissing(m_exchangeMargin) && isNonNegativeOrMissing(m_marginRateByMoney) &&
           isNonNegativeOrMissing(m_marginRateByVolume) && isNonNegativeOrMissing(m_previousSettlementPrice) &&
           isNonNegativeOrMissing(m_settlementPrice);
}

bool AsterPositionDetail::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_investorId.empty() && m_exchangeCode.empty() &&
           m_instrumentCode.empty() && m_nativeInstrumentCode.empty() && m_investUnitId.empty() &&
           m_combinationInstrumentCode.empty() &&
           m_tradeId.empty() && m_direction == Aster::Direction::Unknown &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown && m_tradeType == Aster::TradeType::Unknown &&
           m_specialPositionType == AsterPositionDetail::SpecialType::Unknown && m_openDate.isNull() &&
           std::isnan(m_openPrice) && m_volume == 0 && m_closeVolume == 0 && std::isnan(m_closeAmount) &&
           m_timeFirstVolume == 0 && std::isnan(m_closeProfitByDate) && std::isnan(m_closeProfitByTrade) &&
           std::isnan(m_positionProfitByDate) && std::isnan(m_positionProfitByTrade) &&
           std::isnan(m_margin) && std::isnan(m_exchangeMargin) && std::isnan(m_marginRateByMoney) &&
           std::isnan(m_marginRateByVolume) && std::isnan(m_previousSettlementPrice) &&
           std::isnan(m_settlementPrice) && m_tradingDate.isNull() && m_settlementId == 0;
}

Aster::PositionDirection AsterPositionDetail::positionDirection() const noexcept
{
    if (m_direction == Aster::Direction::Buy)
    {
        return Aster::PositionDirection::Long;
    }
    if (m_direction == Aster::Direction::Sell)
    {
        return Aster::PositionDirection::Short;
    }
    return Aster::PositionDirection::Unknown;
}

bool AsterPositionDetail::isLong() const noexcept
{
    return positionDirection() == Aster::PositionDirection::Long;
}

bool AsterPositionDetail::isShort() const noexcept
{
    return positionDirection() == Aster::PositionDirection::Short;
}

bool AsterPositionDetail::isSpeculation() const noexcept
{
    return m_hedgeFlag == Aster::HedgeFlag::Speculation;
}

bool AsterPositionDetail::isArbitrage() const noexcept
{
    return m_hedgeFlag == Aster::HedgeFlag::Arbitrage;
}

bool AsterPositionDetail::isHedge() const noexcept
{
    return m_hedgeFlag == Aster::HedgeFlag::Hedge;
}

bool AsterPositionDetail::hasPosition() const noexcept
{
    return m_volume > 0;
}

bool AsterPositionDetail::isCombination() const noexcept
{
    return hasText(m_combinationInstrumentCode);
}

bool AsterPositionDetail::isTas() const noexcept
{
    return m_specialPositionType == AsterPositionDetail::SpecialType::TAS;
}

double AsterPositionDetail::totalProfitByDate() const noexcept
{
    const double profit = m_closeProfitByDate + m_positionProfitByDate;
    return std::isfinite(profit) ? profit : std::numeric_limits<double>::quiet_NaN();
}

double AsterPositionDetail::totalProfitByTrade() const noexcept
{
    const double profit = m_closeProfitByTrade + m_positionProfitByTrade;
    return std::isfinite(profit) ? profit : std::numeric_limits<double>::quiet_NaN();
}

double AsterPositionDetail::openCost(int multiplier) const noexcept
{
    if (!std::isfinite(m_openPrice) || m_openPrice <= 0.0 || m_volume < 0 || multiplier <= 0)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const double cost = m_openPrice * m_volume * multiplier;
    return std::isfinite(cost) ? cost : std::numeric_limits<double>::quiet_NaN();
}

void AsterPositionDetail::clear()
{
    *this = AsterPositionDetail();
}

bool AsterPositionDetail::hasText(const std::string& text) noexcept
{
    return text.find_first_not_of(" \t\n\r\f\v") != std::string::npos && text.find('\0') == std::string::npos;
}

bool AsterPositionDetail::isValidCode(const std::string& code) noexcept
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

bool AsterPositionDetail::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
