#include <cmath>
#include <limits>

#include "asterposition.h"

AsterPosition::AsterPosition()
    : m_brokerId()
    , m_investorId()
    , m_exchangeCode()
    , m_instrumentCode()
    , m_nativeInstrumentCode()
    , m_investUnitId()
    , m_direction(Aster::PositionDirection::Unknown)
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_positionDate(AsterPosition::DateType::Unknown)
    , m_volume(0)
    , m_yesterdayVolume(0)
    , m_todayVolume(0)
    , m_openVolume(0)
    , m_closeVolume(0)
    , m_longFrozen(0)
    , m_shortFrozen(0)
    , m_longFrozenAmount(std::numeric_limits<double>::quiet_NaN())
    , m_shortFrozenAmount(std::numeric_limits<double>::quiet_NaN())
    , m_frozenMargin(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCash(std::numeric_limits<double>::quiet_NaN())
    , m_frozenCommission(std::numeric_limits<double>::quiet_NaN())
    , m_openAmount(std::numeric_limits<double>::quiet_NaN())
    , m_closeAmount(std::numeric_limits<double>::quiet_NaN())
    , m_openCost(std::numeric_limits<double>::quiet_NaN())
    , m_positionCost(std::numeric_limits<double>::quiet_NaN())
    , m_positionCostOffset(std::numeric_limits<double>::quiet_NaN())
    , m_previousMargin(std::numeric_limits<double>::quiet_NaN())
    , m_margin(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_marginRateByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_marginRateByVolume(std::numeric_limits<double>::quiet_NaN())
    , m_cashIn(std::numeric_limits<double>::quiet_NaN())
    , m_commission(std::numeric_limits<double>::quiet_NaN())
    , m_closeProfit(std::numeric_limits<double>::quiet_NaN())
    , m_positionProfit(std::numeric_limits<double>::quiet_NaN())
    , m_closeProfitByDate(std::numeric_limits<double>::quiet_NaN())
    , m_closeProfitByTrade(std::numeric_limits<double>::quiet_NaN())
    , m_previousSettlementPrice(std::numeric_limits<double>::quiet_NaN())
    , m_settlementPrice(std::numeric_limits<double>::quiet_NaN())
    , m_tradingDate()
    , m_settlementId(0)
    , m_combinationVolume(0)
    , m_combinationLongFrozen(0)
    , m_combinationShortFrozen(0)
    , m_strikeFrozen(0)
    , m_strikeFrozenAmount(std::numeric_limits<double>::quiet_NaN())
    , m_abandonFrozen(0)
    , m_yesterdayStrikeFrozen(0)
    , m_tasVolume(0)
    , m_tasPositionCost(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterPosition::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterPosition::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterPosition::investorId() const noexcept
{
    return m_investorId;
}

void AsterPosition::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterPosition::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterPosition::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterPosition::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterPosition::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterPosition::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterPosition::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterPosition::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterPosition::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

Aster::PositionDirection AsterPosition::direction() const noexcept
{
    return m_direction;
}

void AsterPosition::setDirection(Aster::PositionDirection direction) noexcept
{
    m_direction = direction;
}

Aster::HedgeFlag AsterPosition::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterPosition::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

AsterPosition::DateType AsterPosition::positionDate() const noexcept
{
    return m_positionDate;
}

void AsterPosition::setPositionDate(AsterPosition::DateType positionDate) noexcept
{
    m_positionDate = positionDate;
}

int AsterPosition::volume() const noexcept
{
    return m_volume;
}

void AsterPosition::setVolume(int volume) noexcept
{
    m_volume = volume;
}

int AsterPosition::yesterdayVolume() const noexcept
{
    return m_yesterdayVolume;
}

void AsterPosition::setYesterdayVolume(int yesterdayVolume) noexcept
{
    m_yesterdayVolume = yesterdayVolume;
}

int AsterPosition::todayVolume() const noexcept
{
    return m_todayVolume;
}

void AsterPosition::setTodayVolume(int todayVolume) noexcept
{
    m_todayVolume = todayVolume;
}

int AsterPosition::openVolume() const noexcept
{
    return m_openVolume;
}

void AsterPosition::setOpenVolume(int openVolume) noexcept
{
    m_openVolume = openVolume;
}

int AsterPosition::closeVolume() const noexcept
{
    return m_closeVolume;
}

void AsterPosition::setCloseVolume(int closeVolume) noexcept
{
    m_closeVolume = closeVolume;
}

int AsterPosition::longFrozen() const noexcept
{
    return m_longFrozen;
}

void AsterPosition::setLongFrozen(int longFrozen) noexcept
{
    m_longFrozen = longFrozen;
}

int AsterPosition::shortFrozen() const noexcept
{
    return m_shortFrozen;
}

void AsterPosition::setShortFrozen(int shortFrozen) noexcept
{
    m_shortFrozen = shortFrozen;
}

double AsterPosition::longFrozenAmount() const noexcept
{
    return m_longFrozenAmount;
}

void AsterPosition::setLongFrozenAmount(double longFrozenAmount) noexcept
{
    m_longFrozenAmount = longFrozenAmount;
}

double AsterPosition::shortFrozenAmount() const noexcept
{
    return m_shortFrozenAmount;
}

void AsterPosition::setShortFrozenAmount(double shortFrozenAmount) noexcept
{
    m_shortFrozenAmount = shortFrozenAmount;
}

double AsterPosition::frozenMargin() const noexcept
{
    return m_frozenMargin;
}

void AsterPosition::setFrozenMargin(double frozenMargin) noexcept
{
    m_frozenMargin = frozenMargin;
}

double AsterPosition::frozenCash() const noexcept
{
    return m_frozenCash;
}

void AsterPosition::setFrozenCash(double frozenCash) noexcept
{
    m_frozenCash = frozenCash;
}

double AsterPosition::frozenCommission() const noexcept
{
    return m_frozenCommission;
}

void AsterPosition::setFrozenCommission(double frozenCommission) noexcept
{
    m_frozenCommission = frozenCommission;
}

double AsterPosition::openAmount() const noexcept
{
    return m_openAmount;
}

void AsterPosition::setOpenAmount(double openAmount) noexcept
{
    m_openAmount = openAmount;
}

double AsterPosition::closeAmount() const noexcept
{
    return m_closeAmount;
}

void AsterPosition::setCloseAmount(double closeAmount) noexcept
{
    m_closeAmount = closeAmount;
}

double AsterPosition::openCost() const noexcept
{
    return m_openCost;
}

void AsterPosition::setOpenCost(double openCost) noexcept
{
    m_openCost = openCost;
}

double AsterPosition::positionCost() const noexcept
{
    return m_positionCost;
}

void AsterPosition::setPositionCost(double positionCost) noexcept
{
    m_positionCost = positionCost;
}

double AsterPosition::positionCostOffset() const noexcept
{
    return m_positionCostOffset;
}

void AsterPosition::setPositionCostOffset(double positionCostOffset) noexcept
{
    m_positionCostOffset = positionCostOffset;
}

double AsterPosition::previousMargin() const noexcept
{
    return m_previousMargin;
}

void AsterPosition::setPreviousMargin(double previousMargin) noexcept
{
    m_previousMargin = previousMargin;
}

double AsterPosition::margin() const noexcept
{
    return m_margin;
}

void AsterPosition::setMargin(double margin) noexcept
{
    m_margin = margin;
}

double AsterPosition::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterPosition::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

double AsterPosition::marginRateByMoney() const noexcept
{
    return m_marginRateByMoney;
}

void AsterPosition::setMarginRateByMoney(double marginRateByMoney) noexcept
{
    m_marginRateByMoney = marginRateByMoney;
}

double AsterPosition::marginRateByVolume() const noexcept
{
    return m_marginRateByVolume;
}

void AsterPosition::setMarginRateByVolume(double marginRateByVolume) noexcept
{
    m_marginRateByVolume = marginRateByVolume;
}

double AsterPosition::cashIn() const noexcept
{
    return m_cashIn;
}

void AsterPosition::setCashIn(double cashIn) noexcept
{
    m_cashIn = cashIn;
}

double AsterPosition::commission() const noexcept
{
    return m_commission;
}

void AsterPosition::setCommission(double commission) noexcept
{
    m_commission = commission;
}

double AsterPosition::closeProfit() const noexcept
{
    return m_closeProfit;
}

void AsterPosition::setCloseProfit(double closeProfit) noexcept
{
    m_closeProfit = closeProfit;
}

double AsterPosition::positionProfit() const noexcept
{
    return m_positionProfit;
}

void AsterPosition::setPositionProfit(double positionProfit) noexcept
{
    m_positionProfit = positionProfit;
}

double AsterPosition::closeProfitByDate() const noexcept
{
    return m_closeProfitByDate;
}

void AsterPosition::setCloseProfitByDate(double closeProfitByDate) noexcept
{
    m_closeProfitByDate = closeProfitByDate;
}

double AsterPosition::closeProfitByTrade() const noexcept
{
    return m_closeProfitByTrade;
}

void AsterPosition::setCloseProfitByTrade(double closeProfitByTrade) noexcept
{
    m_closeProfitByTrade = closeProfitByTrade;
}

double AsterPosition::previousSettlementPrice() const noexcept
{
    return m_previousSettlementPrice;
}

void AsterPosition::setPreviousSettlementPrice(double previousSettlementPrice) noexcept
{
    m_previousSettlementPrice = previousSettlementPrice;
}

double AsterPosition::settlementPrice() const noexcept
{
    return m_settlementPrice;
}

void AsterPosition::setSettlementPrice(double settlementPrice) noexcept
{
    m_settlementPrice = settlementPrice;
}

AsterDate AsterPosition::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterPosition::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

int AsterPosition::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterPosition::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

int AsterPosition::combinationVolume() const noexcept
{
    return m_combinationVolume;
}

void AsterPosition::setCombinationVolume(int combinationVolume) noexcept
{
    m_combinationVolume = combinationVolume;
}

int AsterPosition::combinationLongFrozen() const noexcept
{
    return m_combinationLongFrozen;
}

void AsterPosition::setCombinationLongFrozen(int combinationLongFrozen) noexcept
{
    m_combinationLongFrozen = combinationLongFrozen;
}

int AsterPosition::combinationShortFrozen() const noexcept
{
    return m_combinationShortFrozen;
}

void AsterPosition::setCombinationShortFrozen(int combinationShortFrozen) noexcept
{
    m_combinationShortFrozen = combinationShortFrozen;
}

int AsterPosition::strikeFrozen() const noexcept
{
    return m_strikeFrozen;
}

void AsterPosition::setStrikeFrozen(int strikeFrozen) noexcept
{
    m_strikeFrozen = strikeFrozen;
}

double AsterPosition::strikeFrozenAmount() const noexcept
{
    return m_strikeFrozenAmount;
}

void AsterPosition::setStrikeFrozenAmount(double strikeFrozenAmount) noexcept
{
    m_strikeFrozenAmount = strikeFrozenAmount;
}

int AsterPosition::abandonFrozen() const noexcept
{
    return m_abandonFrozen;
}

void AsterPosition::setAbandonFrozen(int abandonFrozen) noexcept
{
    m_abandonFrozen = abandonFrozen;
}

int AsterPosition::yesterdayStrikeFrozen() const noexcept
{
    return m_yesterdayStrikeFrozen;
}

void AsterPosition::setYesterdayStrikeFrozen(int yesterdayStrikeFrozen) noexcept
{
    m_yesterdayStrikeFrozen = yesterdayStrikeFrozen;
}

int AsterPosition::tasVolume() const noexcept
{
    return m_tasVolume;
}

void AsterPosition::setTasVolume(int tasVolume) noexcept
{
    m_tasVolume = tasVolume;
}

double AsterPosition::tasPositionCost() const noexcept
{
    return m_tasPositionCost;
}

void AsterPosition::setTasPositionCost(double tasPositionCost) noexcept
{
    m_tasPositionCost = tasPositionCost;
}

bool AsterPosition::isValid() const noexcept
{
    if (m_combinationVolume < 0 ||
        m_combinationLongFrozen < 0 ||
        m_combinationShortFrozen < 0 ||
        m_strikeFrozen < 0 ||
        !isNonNegativeOrMissing(m_strikeFrozenAmount) ||
        m_abandonFrozen < 0 ||
        m_yesterdayStrikeFrozen < 0 ||
        m_tasVolume < 0 ||
        !isNonNegativeOrMissing(m_tasPositionCost))
    {
        return false;
    }
    if (!isValidCode(m_brokerId) || !isValidCode(m_investorId) || !isValidCode(m_exchangeCode) ||
        (!m_nativeInstrumentCode.empty() && !isValidCode(m_nativeInstrumentCode)) ||
        !isValidCode(m_instrumentCode) || (!m_investUnitId.empty() && !isValidCode(m_investUnitId)) ||
        !m_tradingDate.isValid() || m_settlementId < 0)
    {
        return false;
    }
    if (m_direction <= Aster::PositionDirection::Unknown || m_direction > Aster::PositionDirection::Short ||
        m_positionDate <= AsterPosition::DateType::Unknown || m_positionDate > AsterPosition::DateType::History ||
        m_hedgeFlag <= Aster::HedgeFlag::Unknown || m_hedgeFlag > Aster::HedgeFlag::MarketMaker)
    {
        return false;
    }
    if (m_volume < 0 || m_yesterdayVolume < 0 || m_todayVolume < 0 || m_todayVolume > m_volume ||
        m_openVolume < 0 || m_closeVolume < 0 || m_longFrozen < 0 || m_shortFrozen < 0 ||
        frozenVolume() > m_volume)
    {
        return false;
    }
    return isNonNegativeOrMissing(m_longFrozenAmount) &&
           isNonNegativeOrMissing(m_shortFrozenAmount) &&
           isNonNegativeOrMissing(m_frozenMargin) &&
           isNonNegativeOrMissing(m_frozenCash) &&
           isNonNegativeOrMissing(m_frozenCommission) &&
           isNonNegativeOrMissing(m_openAmount) &&
           isNonNegativeOrMissing(m_closeAmount) &&
           isNonNegativeOrMissing(m_openCost) &&
           isNonNegativeOrMissing(m_positionCost) &&
           !std::isinf(m_positionCostOffset) &&
           isNonNegativeOrMissing(m_previousMargin) &&
           isNonNegativeOrMissing(m_margin) &&
           isNonNegativeOrMissing(m_exchangeMargin) &&
           isNonNegativeOrMissing(m_marginRateByMoney) &&
           isNonNegativeOrMissing(m_marginRateByVolume) &&
           !std::isinf(m_cashIn) &&
           isNonNegativeOrMissing(m_commission) &&
           !std::isinf(m_closeProfit) &&
           !std::isinf(m_positionProfit) &&
           !std::isinf(m_closeProfitByDate) &&
           !std::isinf(m_closeProfitByTrade) &&
           isNonNegativeOrMissing(m_previousSettlementPrice) &&
           isNonNegativeOrMissing(m_settlementPrice);
}

bool AsterPosition::isEmpty() const noexcept
{
    return m_brokerId.empty() && m_investorId.empty() && m_exchangeCode.empty() &&
           m_instrumentCode.empty() && m_nativeInstrumentCode.empty() && m_investUnitId.empty() &&
           m_direction == Aster::PositionDirection::Unknown && m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           m_positionDate == AsterPosition::DateType::Unknown && m_volume == 0 && m_yesterdayVolume == 0 &&
           m_todayVolume == 0 && m_openVolume == 0 && m_closeVolume == 0 && m_longFrozen == 0 &&
           m_shortFrozen == 0 && std::isnan(m_longFrozenAmount) && std::isnan(m_shortFrozenAmount) &&
           std::isnan(m_frozenMargin) && std::isnan(m_frozenCash) && std::isnan(m_frozenCommission) &&
           std::isnan(m_openAmount) && std::isnan(m_closeAmount) && std::isnan(m_openCost) &&
           std::isnan(m_positionCost) && std::isnan(m_positionCostOffset) && std::isnan(m_previousMargin) &&
           std::isnan(m_margin) && std::isnan(m_exchangeMargin) && std::isnan(m_marginRateByMoney) &&
           std::isnan(m_marginRateByVolume) && std::isnan(m_cashIn) && std::isnan(m_commission) &&
           std::isnan(m_closeProfit) && std::isnan(m_positionProfit) && std::isnan(m_closeProfitByDate) &&
           std::isnan(m_closeProfitByTrade) && std::isnan(m_previousSettlementPrice) &&
           std::isnan(m_settlementPrice) && m_tradingDate.isNull() && m_settlementId == 0 &&
           m_combinationVolume == 0 &&
           m_combinationLongFrozen == 0 &&
           m_combinationShortFrozen == 0 &&
           m_strikeFrozen == 0 &&
           std::isnan(m_strikeFrozenAmount) &&
           m_abandonFrozen == 0 &&
           m_yesterdayStrikeFrozen == 0 &&
           m_tasVolume == 0 &&
           std::isnan(m_tasPositionCost);
}

bool AsterPosition::isLong() const noexcept
{
    return m_direction == Aster::PositionDirection::Long;
}

bool AsterPosition::isShort() const noexcept
{
    return m_direction == Aster::PositionDirection::Short;
}

bool AsterPosition::isNet() const noexcept
{
    return m_direction == Aster::PositionDirection::Net;
}

bool AsterPosition::isToday() const noexcept
{
    return m_positionDate == AsterPosition::DateType::Today;
}

bool AsterPosition::isHistory() const noexcept
{
    return m_positionDate == AsterPosition::DateType::History;
}

bool AsterPosition::isSpeculation() const noexcept
{
    return m_hedgeFlag == Aster::HedgeFlag::Speculation;
}

bool AsterPosition::isArbitrage() const noexcept
{
    return m_hedgeFlag == Aster::HedgeFlag::Arbitrage;
}

bool AsterPosition::isHedge() const noexcept
{
    return m_hedgeFlag == Aster::HedgeFlag::Hedge;
}

bool AsterPosition::hasPosition() const noexcept
{
    return m_volume > 0;
}

bool AsterPosition::hasFrozen() const noexcept
{
    return frozenVolume() > 0;
}

int AsterPosition::frozenVolume() const noexcept
{
    if (isLong() && m_shortFrozen >= 0)
    {
        return m_shortFrozen;
    }
    if (isShort() && m_longFrozen >= 0)
    {
        return m_longFrozen;
    }
    return -1;
}

int AsterPosition::availableVolume() const noexcept
{
    const int frozen = frozenVolume();
    return frozen >= 0 && frozen <= m_volume ? m_volume - frozen : -1;
}

double AsterPosition::openPrice(int multiplier) const noexcept
{
    if (m_volume <= 0 || multiplier <= 0 || !std::isfinite(m_openCost) || m_openCost < 0.0)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return m_openCost / (static_cast<double>(m_volume) * multiplier);
}

double AsterPosition::positionPrice(int multiplier) const noexcept
{
    if (m_volume <= 0 || multiplier <= 0 || !std::isfinite(m_positionCost) || m_positionCost < 0.0)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return m_positionCost / (static_cast<double>(m_volume) * multiplier);
}

double AsterPosition::totalProfit() const noexcept
{
    const double profit = m_closeProfit + m_positionProfit;
    return std::isfinite(profit) ? profit : std::numeric_limits<double>::quiet_NaN();
}

void AsterPosition::clear()
{
    *this = AsterPosition();
}

bool AsterPosition::isValidCode(const std::string& code) noexcept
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

bool AsterPosition::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
