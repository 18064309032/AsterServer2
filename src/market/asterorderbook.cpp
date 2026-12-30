#include <stdexcept>

#include "asterorderbook.h"

AsterOrderBook::AsterOrderBook()
    : m_bids(),
      m_asks()
{
}

AsterOrderBook::AsterOrderBook(const std::array<AsterPriceLevel, 5>& bids, const std::array<AsterPriceLevel, 5>& asks)
    : m_bids(bids),
      m_asks(asks)
{
}

const std::array<AsterPriceLevel, 5>& AsterOrderBook::bids() const noexcept
{
    return m_bids;
}

const std::array<AsterPriceLevel, 5>& AsterOrderBook::asks() const noexcept
{
    return m_asks;
}

const AsterPriceLevel& AsterOrderBook::bid1() const noexcept
{
    return m_bids[0];
}

const AsterPriceLevel& AsterOrderBook::bid2() const noexcept
{
    return m_bids[1];
}

const AsterPriceLevel& AsterOrderBook::bid3() const noexcept
{
    return m_bids[2];
}

const AsterPriceLevel& AsterOrderBook::bid4() const noexcept
{
    return m_bids[3];
}

const AsterPriceLevel& AsterOrderBook::bid5() const noexcept
{
    return m_bids[4];
}

const AsterPriceLevel& AsterOrderBook::ask1() const noexcept
{
    return m_asks[0];
}

const AsterPriceLevel& AsterOrderBook::ask2() const noexcept
{
    return m_asks[1];
}

const AsterPriceLevel& AsterOrderBook::ask3() const noexcept
{
    return m_asks[2];
}

const AsterPriceLevel& AsterOrderBook::ask4() const noexcept
{
    return m_asks[3];
}

const AsterPriceLevel& AsterOrderBook::ask5() const noexcept
{
    return m_asks[4];
}

void AsterOrderBook::setBids(const std::array<AsterPriceLevel, 5>& bids) noexcept
{
    m_bids = bids;
}

void AsterOrderBook::setAsks(const std::array<AsterPriceLevel, 5>& asks) noexcept
{
    m_asks = asks;
}

void AsterOrderBook::setBid(int level, const AsterPriceLevel& priceLevel)
{
    if (level < 1 || level > 5)
    {
        throw std::out_of_range("买盘档位必须为 1～5");
    }
    m_bids[static_cast<std::size_t>(level - 1)] = priceLevel;
}

void AsterOrderBook::setAsk(int level, const AsterPriceLevel& priceLevel)
{
    if (level < 1 || level > 5)
    {
        throw std::out_of_range("卖盘档位必须为 1～5");
    }
    m_asks[static_cast<std::size_t>(level - 1)] = priceLevel;
}
