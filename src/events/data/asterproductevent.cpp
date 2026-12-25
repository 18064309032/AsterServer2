#include "asterproductevent.h"

AsterProductEvent::AsterProductEvent(const AsterProduct& product)
    : m_product(product)
{
}

const AsterProduct& AsterProductEvent::product() const noexcept
{
    return m_product;
}

std::string_view AsterProductEvent::name() const noexcept
{
    return "AsterProductEvent";
}

std::string_view AsterProductEvent::source() const noexcept
{
    return "AsterDataEngine";
}

std::string_view AsterProductEvent::description() const noexcept
{
    return "品种资料已更新";
}

AsterEvent::Category AsterProductEvent::category() const noexcept
{
    return AsterEvent::Category::Data;
}
