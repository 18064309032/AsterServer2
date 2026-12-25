#include "asterstrategydecisionevent.h"

AsterStrategyDecisionEvent::AsterStrategyDecisionEvent(const std::string& strategyId,
                                                       const std::string& productCode,
                                                       const AsterDateTime& decisionTime,
                                                       std::uint64_t inputSequence,
                                                       const AsterTick& tick,
                                                       Aster::Direction direction,
                                                       Aster::OffsetFlag offsetFlag,
                                                       double price,
                                                       int volume,
                                                       const std::map<std::string, double>& indicators,
                                                       const std::string& reason)
    : m_strategyId(strategyId)
    , m_productCode(productCode)
    , m_decisionTime(decisionTime)
    , m_inputSequence(inputSequence)
    , m_tick(tick)
    , m_direction(direction)
    , m_offsetFlag(offsetFlag)
    , m_price(price)
    , m_volume(volume)
    , m_indicators(indicators)
    , m_reason(reason)
{
}

const std::string& AsterStrategyDecisionEvent::strategyId() const noexcept
{
    return m_strategyId;
}

const std::string& AsterStrategyDecisionEvent::productCode() const noexcept
{
    return m_productCode;
}

const AsterDateTime& AsterStrategyDecisionEvent::decisionTime() const noexcept
{
    return m_decisionTime;
}

std::uint64_t AsterStrategyDecisionEvent::inputSequence() const noexcept
{
    return m_inputSequence;
}

const AsterTick& AsterStrategyDecisionEvent::tick() const noexcept
{
    return m_tick;
}

Aster::Direction AsterStrategyDecisionEvent::direction() const noexcept
{
    return m_direction;
}

Aster::OffsetFlag AsterStrategyDecisionEvent::offsetFlag() const noexcept
{
    return m_offsetFlag;
}

double AsterStrategyDecisionEvent::price() const noexcept
{
    return m_price;
}

int AsterStrategyDecisionEvent::volume() const noexcept
{
    return m_volume;
}

const std::map<std::string, double>& AsterStrategyDecisionEvent::indicators() const noexcept
{
    return m_indicators;
}

const std::string& AsterStrategyDecisionEvent::reason() const noexcept
{
    return m_reason;
}

std::string_view AsterStrategyDecisionEvent::name() const noexcept
{
    return "AsterStrategyDecisionEvent";
}

std::string_view AsterStrategyDecisionEvent::source() const noexcept
{
    return "AsterStrategyEngine";
}

std::string_view AsterStrategyDecisionEvent::description() const noexcept
{
    return "策略已产生交易决策";
}

AsterEvent::Category AsterStrategyDecisionEvent::category() const noexcept
{
    return AsterEvent::Category::Strategy;
}
