#include "asterstrategypositionevent.h"

AsterStrategyPositionEvent::AsterStrategyPositionEvent(const std::string& strategyId,
                                                       const std::string& productCode,
                                                       const AsterPosition& position,
                                                       bool managed)
    : m_strategyId(strategyId)
    , m_productCode(productCode)
    , m_position(position)
    , m_managed(managed)
{
}

const std::string& AsterStrategyPositionEvent::strategyId() const noexcept
{
    return m_strategyId;
}

const std::string& AsterStrategyPositionEvent::productCode() const noexcept
{
    return m_productCode;
}

const AsterPosition& AsterStrategyPositionEvent::position() const noexcept
{
    return m_position;
}

bool AsterStrategyPositionEvent::managed() const noexcept
{
    return m_managed;
}

std::string_view AsterStrategyPositionEvent::name() const noexcept
{
    return "AsterStrategyPositionEvent";
}

std::string_view AsterStrategyPositionEvent::source() const noexcept
{
    return "AsterStrategyEngine";
}

std::string_view AsterStrategyPositionEvent::description() const noexcept
{
    return "策略持仓已更新";
}

AsterEvent::Category AsterStrategyPositionEvent::category() const noexcept
{
    return AsterEvent::Category::Strategy;
}
