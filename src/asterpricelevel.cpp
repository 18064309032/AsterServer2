#include <cmath>
#include <limits>

#include "asterpricelevel.h"

AsterPriceLevel::AsterPriceLevel() noexcept
    : AsterPriceLevel(std::numeric_limits<double>::quiet_NaN(), 0)
{
}

AsterPriceLevel::AsterPriceLevel(double price, int volume) noexcept
    : m_price(price)
    , m_volume(volume)
{
}

bool AsterPriceLevel::isValid() const noexcept
{
    return std::isfinite(m_price) && m_price > 0.0 && m_volume > 0;
}

bool AsterPriceLevel::isEmpty() const noexcept
{
    return std::isnan(m_price) && m_volume == 0;
}

double AsterPriceLevel::price() const noexcept
{
    return m_price;
}

int AsterPriceLevel::volume() const noexcept
{
    return m_volume;
}

void AsterPriceLevel::clear() noexcept
{
    *this = AsterPriceLevel();
}

bool AsterPriceLevel::operator==(const AsterPriceLevel& other) const noexcept
{
    return m_volume == other.m_volume &&
           (m_price == other.m_price || (std::isnan(m_price) && std::isnan(other.m_price)));
}
