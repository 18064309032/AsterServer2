#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "astercombinedpositiondetail.h"

AsterCombinedPositionDetail::AsterCombinedPositionDetail()
    : m_brokerId()
    , m_investorId()
    , m_investUnitId()
    , m_exchangeCode()
    , m_instrumentCode()
    , m_nativeInstrumentCode()
    , m_combinationInstrumentCode()
    , m_combinationTradeId()
    , m_tradeId()
    , m_tradeGroupId(0)
    , m_legId(0)
    , m_legMultiple(0)
    , m_volume(0)
    , m_direction(Aster::Direction::Unknown)
    , m_hedgeFlag(Aster::HedgeFlag::Unknown)
    , m_tradingDate()
    , m_settlementId(0)
    , m_openDate()
    , m_margin(std::numeric_limits<double>::quiet_NaN())
    , m_exchangeMargin(std::numeric_limits<double>::quiet_NaN())
    , m_marginRateByMoney(std::numeric_limits<double>::quiet_NaN())
    , m_marginRateByVolume(std::numeric_limits<double>::quiet_NaN())
{
}

const std::string& AsterCombinedPositionDetail::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterCombinedPositionDetail::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterCombinedPositionDetail::investorId() const noexcept
{
    return m_investorId;
}

void AsterCombinedPositionDetail::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterCombinedPositionDetail::investUnitId() const noexcept
{
    return m_investUnitId;
}

void AsterCombinedPositionDetail::setInvestUnitId(const std::string& investUnitId)
{
    m_investUnitId = investUnitId;
}

const std::string& AsterCombinedPositionDetail::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

void AsterCombinedPositionDetail::setExchangeCode(const std::string& exchangeCode)
{
    m_exchangeCode = exchangeCode;
}

const std::string& AsterCombinedPositionDetail::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterCombinedPositionDetail::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterCombinedPositionDetail::nativeInstrumentCode() const noexcept
{
    return m_nativeInstrumentCode;
}

void AsterCombinedPositionDetail::setNativeInstrumentCode(const std::string& nativeInstrumentCode)
{
    m_nativeInstrumentCode = nativeInstrumentCode;
}

const std::string& AsterCombinedPositionDetail::combinationInstrumentCode() const noexcept
{
    return m_combinationInstrumentCode;
}

void AsterCombinedPositionDetail::setCombinationInstrumentCode(const std::string& combinationInstrumentCode)
{
    m_combinationInstrumentCode = combinationInstrumentCode;
}

const std::string& AsterCombinedPositionDetail::combinationTradeId() const noexcept
{
    return m_combinationTradeId;
}

void AsterCombinedPositionDetail::setCombinationTradeId(const std::string& combinationTradeId)
{
    m_combinationTradeId = combinationTradeId;
}

const std::string& AsterCombinedPositionDetail::tradeId() const noexcept
{
    return m_tradeId;
}

void AsterCombinedPositionDetail::setTradeId(const std::string& tradeId)
{
    m_tradeId = tradeId;
}

int AsterCombinedPositionDetail::tradeGroupId() const noexcept
{
    return m_tradeGroupId;
}

void AsterCombinedPositionDetail::setTradeGroupId(int tradeGroupId) noexcept
{
    m_tradeGroupId = tradeGroupId;
}

int AsterCombinedPositionDetail::legId() const noexcept
{
    return m_legId;
}

void AsterCombinedPositionDetail::setLegId(int legId) noexcept
{
    m_legId = legId;
}

int AsterCombinedPositionDetail::legMultiple() const noexcept
{
    return m_legMultiple;
}

void AsterCombinedPositionDetail::setLegMultiple(int legMultiple) noexcept
{
    m_legMultiple = legMultiple;
}

int AsterCombinedPositionDetail::volume() const noexcept
{
    return m_volume;
}

void AsterCombinedPositionDetail::setVolume(int volume) noexcept
{
    m_volume = volume;
}

Aster::Direction AsterCombinedPositionDetail::direction() const noexcept
{
    return m_direction;
}

void AsterCombinedPositionDetail::setDirection(Aster::Direction direction) noexcept
{
    m_direction = direction;
}

Aster::HedgeFlag AsterCombinedPositionDetail::hedgeFlag() const noexcept
{
    return m_hedgeFlag;
}

void AsterCombinedPositionDetail::setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept
{
    m_hedgeFlag = hedgeFlag;
}

const AsterDate& AsterCombinedPositionDetail::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterCombinedPositionDetail::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

int AsterCombinedPositionDetail::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterCombinedPositionDetail::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

const AsterDate& AsterCombinedPositionDetail::openDate() const noexcept
{
    return m_openDate;
}

void AsterCombinedPositionDetail::setOpenDate(const AsterDate& openDate) noexcept
{
    m_openDate = openDate;
}

double AsterCombinedPositionDetail::margin() const noexcept
{
    return m_margin;
}

void AsterCombinedPositionDetail::setMargin(double margin) noexcept
{
    m_margin = margin;
}

double AsterCombinedPositionDetail::exchangeMargin() const noexcept
{
    return m_exchangeMargin;
}

void AsterCombinedPositionDetail::setExchangeMargin(double exchangeMargin) noexcept
{
    m_exchangeMargin = exchangeMargin;
}

double AsterCombinedPositionDetail::marginRateByMoney() const noexcept
{
    return m_marginRateByMoney;
}

void AsterCombinedPositionDetail::setMarginRateByMoney(double marginRateByMoney) noexcept
{
    m_marginRateByMoney = marginRateByMoney;
}

double AsterCombinedPositionDetail::marginRateByVolume() const noexcept
{
    return m_marginRateByVolume;
}

void AsterCombinedPositionDetail::setMarginRateByVolume(double marginRateByVolume) noexcept
{
    m_marginRateByVolume = marginRateByVolume;
}

bool AsterCombinedPositionDetail::isValid() const noexcept
{
    return m_tradeGroupId >= 0 &&
           m_legId >= 0 &&
           m_volume >= 0 &&
           m_direction > Aster::Direction::Unknown &&
           m_direction <= Aster::Direction::Sell &&
           m_hedgeFlag > Aster::HedgeFlag::Unknown &&
           m_hedgeFlag <= Aster::HedgeFlag::HedgeSpec &&
           m_settlementId >= 0 &&
           isNonNegativeOrMissing(m_margin) &&
           isNonNegativeOrMissing(m_exchangeMargin) &&
           isNonNegativeOrMissing(m_marginRateByMoney) &&
           isNonNegativeOrMissing(m_marginRateByVolume) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           Aster::isValidCtpCode(m_exchangeCode, 8) &&
           (!m_nativeInstrumentCode.empty() || !m_instrumentCode.empty()) &&
           m_combinationInstrumentCode.find_first_not_of(" \t\r\n\f\v") != std::string::npos &&
           m_combinationTradeId.find_first_not_of(" \t\r\n\f\v") != std::string::npos &&
           m_tradeId.find_first_not_of(" \t\r\n\f\v") != std::string::npos &&
           m_legMultiple > 0 &&
           m_openDate.isValid() &&
           m_tradingDate.isValid() &&
           m_openDate <= m_tradingDate;
}

bool AsterCombinedPositionDetail::isEmpty() const noexcept
{
    return m_brokerId.empty() &&
           m_investorId.empty() &&
           m_investUnitId.empty() &&
           m_exchangeCode.empty() &&
           m_instrumentCode.empty() &&
           m_nativeInstrumentCode.empty() &&
           m_combinationInstrumentCode.empty() &&
           m_combinationTradeId.empty() &&
           m_tradeId.empty() &&
           m_tradeGroupId == 0 &&
           m_legId == 0 &&
           m_legMultiple == 0 &&
           m_volume == 0 &&
           m_direction == Aster::Direction::Unknown &&
           m_hedgeFlag == Aster::HedgeFlag::Unknown &&
           m_tradingDate.isNull() &&
           m_settlementId == 0 &&
           m_openDate.isNull() &&
           std::isnan(m_margin) &&
           std::isnan(m_exchangeMargin) &&
           std::isnan(m_marginRateByMoney) &&
           std::isnan(m_marginRateByVolume);
}

void AsterCombinedPositionDetail::clear()
{
    *this = AsterCombinedPositionDetail();
}

bool AsterCombinedPositionDetail::isNonNegativeOrMissing(double value) noexcept
{
    return std::isnan(value) || (std::isfinite(value) && value >= 0.0);
}
