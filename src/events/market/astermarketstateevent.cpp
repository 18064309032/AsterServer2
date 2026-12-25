#include "astermarketstateevent.h"

AsterMarketStateEvent::AsterMarketStateEvent(const std::string& exchangeCode,
                                             const std::string& productCode,
                                             AsterMarket::State state,
                                             const AsterDateTime& effectiveTime)
    : m_exchangeCode(exchangeCode)
    , m_productCode(productCode)
    , m_state(state)
    , m_effectiveTime(effectiveTime)
{
}

const std::string& AsterMarketStateEvent::exchangeCode() const noexcept
{
    return m_exchangeCode;
}

const std::string& AsterMarketStateEvent::productCode() const noexcept
{
    return m_productCode;
}

AsterMarket::State AsterMarketStateEvent::state() const noexcept
{
    return m_state;
}

const AsterDateTime& AsterMarketStateEvent::effectiveTime() const noexcept
{
    return m_effectiveTime;
}

std::string_view AsterMarketStateEvent::name() const noexcept
{
    return "AsterMarketStateEvent";
}

std::string_view AsterMarketStateEvent::source() const noexcept
{
    return "AsterMarketEngine";
}

std::string_view AsterMarketStateEvent::description() const noexcept
{
    return "市场交易状态已改变";
}

AsterEvent::Category AsterMarketStateEvent::category() const noexcept
{
    return Category::Market;
}
