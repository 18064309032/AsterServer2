#include <cmath>
#include <limits>

#include "asterpricelevel.h"

AsterPriceLevel::AsterPriceLevel()
    : m_price(std::numeric_limits<double>::quiet_NaN()),
      m_volume(-1)
{
}

AsterPriceLevel::AsterPriceLevel(double price, int volume)
    : m_price(price),
      m_volume(volume)
{
}

bool AsterPriceLevel::isValid() const noexcept
{
    return std::isfinite(m_price) && m_volume >= 0;
}

double AsterPriceLevel::price() const noexcept
{
    return m_price;
}

int AsterPriceLevel::volume() const noexcept
{
    return m_volume;
}

void AsterPriceLevel::setPrice(double price) noexcept
{
    m_price = price;
}

void AsterPriceLevel::setVolume(int volume) noexcept
{
    m_volume = volume;
}
