#include <limits>
#include <stdexcept>
#include <unordered_map>

#include "astertradingbook.h"

AsterTradingBook::AsterTradingBook()
    : m_investor()
    , m_tradingDate()
    , m_accounts()
    , m_orders()
    , m_trades()
    , m_positions()
    , m_positionDetails()
    , m_marginRates()
    , m_commissionRates()
{
}

AsterTradingBook::AsterTradingBook(const AsterInvestor& investor)
    : AsterTradingBook()
{
    setInvestor(investor);
}

AsterTradingBook::AsterTradingBook(const AsterInvestor& investor, const AsterDate& tradingDate)
    : AsterTradingBook()
{
    setInvestor(investor);
    setTradingDate(tradingDate);
}

AsterInvestor AsterTradingBook::investor() const
{
    return m_investor;
}

bool AsterTradingBook::setInvestor(const AsterInvestor& investor)
{
    if (!investor.isValid())
    {
        return false;
    }
    if (!isEmpty() && (investor.brokerId() != m_investor.brokerId() ||
                       investor.investorId() != m_investor.investorId()))
    {
        return false;
    }
    if (!isEmpty() && investor.investorGroupId() != m_investor.investorGroupId() &&
        (!m_marginRates.empty() || !m_commissionRates.empty()))
    {
        return false;
    }
    m_investor = investor;
    return true;
}

AsterDate AsterTradingBook::tradingDate() const
{
    return m_tradingDate;
}

bool AsterTradingBook::setTradingDate(const AsterDate& date)
{
    if (!date.isValid() || (!isEmpty() && date != m_tradingDate))
    {
        return false;
    }
    m_tradingDate = date;
    return true;
}

bool AsterTradingBook::updateAccount(const AsterAccount& account)
{
    if (!isValid() || !account.isValid() || account.brokerId() != m_investor.brokerId() ||
        account.tradingDate() != m_tradingDate)
    {
        return false;
    }
    for (AsterAccount& item : m_accounts)
    {
        if (sameAccount(item, account))
        {
            item = account;
            return true;
        }
    }
    m_accounts.push_back(account);
    return true;
}

bool AsterTradingBook::removeAccount(const AsterAccount& account)
{
    for (std::vector<AsterAccount>::iterator it = m_accounts.begin(); it != m_accounts.end(); ++it)
    {
        if (sameAccount(*it, account))
        {
            m_accounts.erase(it);
            return true;
        }
    }
    return false;
}

AsterAccount AsterTradingBook::account(const std::string& accountId) const
{
    const AsterAccount* match = nullptr;
    for (const AsterAccount& item : m_accounts)
    {
        if (item.accountId() == accountId)
        {
            if (match)
            {
                return AsterAccount();
            }
            match = &item;
        }
    }
    return match ? *match : AsterAccount();
}

AsterAccount AsterTradingBook::account(const std::string& accountId, const std::string& currency, Aster::BusinessType businessType) const
{
    const AsterAccount* match = nullptr;
    for (const AsterAccount& item : m_accounts)
    {
        if (item.accountId() == accountId && item.currency() == currency && item.businessType() == businessType)
        {
            if (match)
            {
                return AsterAccount();
            }
            match = &item;
        }
    }
    return match ? *match : AsterAccount();
}

std::vector<AsterAccount> AsterTradingBook::accounts() const
{
    return m_accounts;
}

std::vector<AsterAccount> AsterTradingBook::accounts(const std::string& accountId) const
{
    std::vector<AsterAccount> records;
    for (const AsterAccount& item : m_accounts)
    {
        if (item.accountId() == accountId)
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterAccount> AsterTradingBook::accounts(const std::vector<std::string>& accountIds) const
{
    return selectRecords(m_accounts, accountIds, &AsterAccount::accountId);
}

std::vector<AsterAccount> AsterTradingBook::accounts(std::initializer_list<std::string> accountIds) const
{
    return accounts(std::vector<std::string>(accountIds));
}

bool AsterTradingBook::containsAccount(const AsterAccount& account) const
{
    for (const AsterAccount& item : m_accounts)
    {
        if (sameAccount(item, account))
        {
            return true;
        }
    }
    return false;
}

std::size_t AsterTradingBook::accountCount() const noexcept
{
    return m_accounts.size();
}

void AsterTradingBook::clearAccounts()
{
    m_accounts.clear();
}

bool AsterTradingBook::updateOrder(const AsterOrder& order)
{
    if (!isValid() || !order.isValid() || order.brokerId() != m_investor.brokerId() ||
        order.tradingDate() != m_tradingDate || order.investorId() != m_investor.investorId())
    {
        return false;
    }
    AsterOrder* match = nullptr;
    for (AsterOrder& item : m_orders)
    {
        if (!sharesOrderIdentifier(item, order))
        {
            continue;
        }
        if (match || !sameOrder(item, order) || (item.isCompleted() && order.isActive()))
        {
            return false;
        }
        match = &item;
    }
    if (!match)
    {
        m_orders.push_back(order);
        return true;
    }
    AsterOrder updated = order;
    if (updated.orderSysId().empty())
    {
        updated.setOrderSysId(match->orderSysId());
    }
    if (updated.exchangeCode().empty())
    {
        updated.setExchangeCode(match->exchangeCode());
    }
    if (updated.orderRef().empty())
    {
        updated.setOrderRef(match->orderRef());
    }
    if (updated.frontId() == 0 && updated.sessionId() == 0)
    {
        updated.setFrontId(match->frontId());
        updated.setSessionId(match->sessionId());
    }
    if (updated.orderLocalId().empty())
    {
        updated.setOrderLocalId(match->orderLocalId());
    }
    *match = updated;
    return true;
}

AsterOrder AsterTradingBook::order(const std::string& orderRef) const
{
    const AsterOrder* match = nullptr;
    for (const AsterOrder& item : m_orders)
    {
        if (!orderRef.empty() && item.orderRef() == orderRef)
        {
            if (match)
            {
                return AsterOrder();
            }
            match = &item;
        }
    }
    return match ? *match : AsterOrder();
}

AsterOrder AsterTradingBook::order(int frontId, int sessionId, const std::string& orderRef) const
{
    const AsterOrder* match = nullptr;
    for (const AsterOrder& item : m_orders)
    {
        if (!orderRef.empty() && item.frontId() == frontId && item.sessionId() == sessionId &&
                    item.orderRef() == orderRef)
        {
            if (match)
            {
                return AsterOrder();
            }
            match = &item;
        }
    }
    return match ? *match : AsterOrder();
}

AsterOrder AsterTradingBook::orderBySysId(const std::string& exchangeCode, const std::string& orderSysId) const
{
    const AsterOrder* match = nullptr;
    for (const AsterOrder& item : m_orders)
    {
        if (!exchangeCode.empty() && !orderSysId.empty() && item.exchangeCode() == exchangeCode &&
                    item.orderSysId() == orderSysId)
        {
            if (match)
            {
                return AsterOrder();
            }
            match = &item;
        }
    }
    return match ? *match : AsterOrder();
}

AsterOrder AsterTradingBook::order(const AsterTrade& trade) const
{
    const AsterOrder* match = relatedOrder(trade);
    return match ? *match : AsterOrder();
}

std::vector<AsterOrder> AsterTradingBook::orders() const
{
    return m_orders;
}

std::vector<AsterOrder> AsterTradingBook::orders(const std::string& instrumentCode) const
{
    std::vector<AsterOrder> records;
    for (const AsterOrder& item : m_orders)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterOrder> AsterTradingBook::orders(const std::vector<std::string>& instrumentCodes) const
{
    return selectRecords(m_orders, instrumentCodes, &AsterOrder::instrumentCode);
}

std::vector<AsterOrder> AsterTradingBook::orders(std::initializer_list<std::string> instrumentCodes) const
{
    return orders(std::vector<std::string>(instrumentCodes));
}

std::vector<AsterOrder> AsterTradingBook::orders(const AsterInstrument& instrument) const
{
    return orders(instrument.code());
}

std::vector<AsterOrder> AsterTradingBook::activeOrders() const
{
    std::vector<AsterOrder> records;
    for (const AsterOrder& item : m_orders)
    {
        if (item.isActive())
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterOrder> AsterTradingBook::activeOrders(const std::string& instrumentCode) const
{
    std::vector<AsterOrder> records;
    for (const AsterOrder& item : m_orders)
    {
        if (item.instrumentCode() == instrumentCode && item.isActive())
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterOrder> AsterTradingBook::activeOrders(const std::vector<std::string>& instrumentCodes) const
{
    return selectRecords(m_orders, instrumentCodes, &AsterOrder::instrumentCode, &AsterOrder::isActive);
}

std::vector<AsterOrder> AsterTradingBook::activeOrders(std::initializer_list<std::string> instrumentCodes) const
{
    return activeOrders(std::vector<std::string>(instrumentCodes));
}

std::vector<AsterOrder> AsterTradingBook::activeOrders(const AsterInstrument& instrument) const
{
    return activeOrders(instrument.code());
}

bool AsterTradingBook::containsOrder(const AsterOrder& order) const
{
    for (const AsterOrder& item : m_orders)
    {
        if (sameOrder(item, order))
        {
            return true;
        }
    }
    return false;
}

bool AsterTradingBook::hasActiveOrders() const
{
    for (const AsterOrder& item : m_orders)
    {
        if (item.isActive())
        {
            return true;
        }
    }
    return false;
}

bool AsterTradingBook::hasActiveOrders(const std::string& instrumentCode) const
{
    for (const AsterOrder& item : m_orders)
    {
        if (item.instrumentCode() == instrumentCode && item.isActive())
        {
            return true;
        }
    }
    return false;
}

bool AsterTradingBook::hasActiveOrders(const AsterInstrument& instrument) const
{
    return hasActiveOrders(instrument.code());
}

std::size_t AsterTradingBook::orderCount() const noexcept
{
    return m_orders.size();
}

std::size_t AsterTradingBook::orderCount(const std::string& instrumentCode) const
{
    std::size_t count = 0;
    for (const AsterOrder& item : m_orders)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            ++count;
        }
    }
    return count;
}

std::size_t AsterTradingBook::activeOrderCount() const
{
    std::size_t count = 0;
    for (const AsterOrder& item : m_orders)
    {
        if (item.isActive())
        {
            ++count;
        }
    }
    return count;
}

std::size_t AsterTradingBook::activeOrderCount(const std::string& instrumentCode) const
{
    std::size_t count = 0;
    for (const AsterOrder& item : m_orders)
    {
        if (item.instrumentCode() == instrumentCode && item.isActive())
        {
            ++count;
        }
    }
    return count;
}

void AsterTradingBook::clearOrders()
{
    m_orders.clear();
}

bool AsterTradingBook::addTrade(const AsterTrade& trade)
{
    if (!isValid() || !trade.isValid() || trade.brokerId() != m_investor.brokerId() ||
        trade.tradingDate() != m_tradingDate || trade.investorId() != m_investor.investorId())
    {
        return false;
    }
    if (containsTrade(trade))
    {
        return false;
    }
    m_trades.push_back(trade);
    return true;
}

AsterTrade AsterTradingBook::trade(const std::string& tradeId) const
{
    const AsterTrade* match = nullptr;
    for (const AsterTrade& item : m_trades)
    {
        if (item.tradeId() == tradeId)
        {
            if (match)
            {
                return AsterTrade();
            }
            match = &item;
        }
    }
    return match ? *match : AsterTrade();
}

AsterTrade AsterTradingBook::trade(const std::string& exchangeCode, const std::string& tradeId) const
{
    const AsterTrade* match = nullptr;
    for (const AsterTrade& item : m_trades)
    {
        if (item.exchangeCode() == exchangeCode && item.tradeId() == tradeId)
        {
            if (match)
            {
                return AsterTrade();
            }
            match = &item;
        }
    }
    return match ? *match : AsterTrade();
}

std::vector<AsterTrade> AsterTradingBook::trades() const
{
    return m_trades;
}

std::vector<AsterTrade> AsterTradingBook::trades(const std::string& instrumentCode) const
{
    std::vector<AsterTrade> records;
    for (const AsterTrade& item : m_trades)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterTrade> AsterTradingBook::trades(const std::vector<std::string>& instrumentCodes) const
{
    return selectRecords(m_trades, instrumentCodes, &AsterTrade::instrumentCode);
}

std::vector<AsterTrade> AsterTradingBook::trades(std::initializer_list<std::string> instrumentCodes) const
{
    return trades(std::vector<std::string>(instrumentCodes));
}

std::vector<AsterTrade> AsterTradingBook::trades(const AsterInstrument& instrument) const
{
    return trades(instrument.code());
}

std::vector<AsterTrade> AsterTradingBook::trades(const AsterOrder& order) const
{
    std::vector<AsterTrade> records;
    for (const AsterTrade& item : m_trades)
    {
        if (belongsToOrder(item, order))
        {
            records.push_back(item);
        }
    }
    return records;
}

bool AsterTradingBook::containsTrade(const AsterTrade& trade) const
{
    for (const AsterTrade& item : m_trades)
    {
        if (sameTrade(item, trade))
        {
            return true;
        }
    }
    return false;
}

std::size_t AsterTradingBook::tradeCount() const noexcept
{
    return m_trades.size();
}

std::size_t AsterTradingBook::tradeCount(const std::string& instrumentCode) const
{
    std::size_t count = 0;
    for (const AsterTrade& item : m_trades)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            ++count;
        }
    }
    return count;
}

std::size_t AsterTradingBook::tradeCount(const AsterOrder& order) const
{
    std::size_t count = 0;
    for (const AsterTrade& item : m_trades)
    {
        if (belongsToOrder(item, order))
        {
            ++count;
        }
    }
    return count;
}

void AsterTradingBook::clearTrades()
{
    m_trades.clear();
}

bool AsterTradingBook::updatePosition(const AsterPosition& position)
{
    if (!isValid() || !position.isValid() || position.brokerId() != m_investor.brokerId() ||
        position.tradingDate() != m_tradingDate || position.investorId() != m_investor.investorId())
    {
        return false;
    }
    for (AsterPosition& item : m_positions)
    {
        if (samePosition(item, position))
        {
            item = position;
            return true;
        }
    }
    m_positions.push_back(position);
    return true;
}

bool AsterTradingBook::removePosition(const AsterPosition& position)
{
    for (std::vector<AsterPosition>::iterator it = m_positions.begin(); it != m_positions.end(); ++it)
    {
        if (samePosition(*it, position))
        {
            m_positions.erase(it);
            return true;
        }
    }
    return false;
}

bool AsterTradingBook::setPositions(const std::vector<AsterPosition>& positions)
{
    if (!isValid())
    {
        return false;
    }
    AsterTradingBook snapshot(m_investor, m_tradingDate);
    for (const AsterPosition& position : positions)
    {
        if (!snapshot.updatePosition(position))
        {
            return false;
        }
    }
    if (snapshot.m_positions.size() != positions.size())
    {
        return false;
    }
    m_positions.swap(snapshot.m_positions);
    return true;
}

AsterPosition AsterTradingBook::position(const AsterPosition& position) const
{
    const AsterPosition* match = nullptr;
    for (const AsterPosition& item : m_positions)
    {
        if (samePosition(item, position))
        {
            if (match)
            {
                return AsterPosition();
            }
            match = &item;
        }
    }
    return match ? *match : AsterPosition();
}

std::vector<AsterPosition> AsterTradingBook::positions() const
{
    return m_positions;
}

std::vector<AsterPosition> AsterTradingBook::positions(const std::string& instrumentCode) const
{
    std::vector<AsterPosition> records;
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterPosition> AsterTradingBook::positions(const std::vector<std::string>& instrumentCodes) const
{
    return selectRecords(m_positions, instrumentCodes, &AsterPosition::instrumentCode);
}

std::vector<AsterPosition> AsterTradingBook::positions(std::initializer_list<std::string> instrumentCodes) const
{
    return positions(std::vector<std::string>(instrumentCodes));
}

std::vector<AsterPosition> AsterTradingBook::positions(const AsterInstrument& instrument) const
{
    return positions(instrument.code());
}

std::vector<AsterPosition> AsterTradingBook::positions(const std::string& instrumentCode, Aster::PositionDirection direction) const
{
    std::vector<AsterPosition> records;
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode && item.direction() == direction)
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterPosition> AsterTradingBook::longPositions() const
{
    std::vector<AsterPosition> records;
    for (const AsterPosition& item : m_positions)
    {
        if (item.isLong())
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterPosition> AsterTradingBook::longPositions(const std::string& instrumentCode) const
{
    return positions(instrumentCode, Aster::PositionDirection::Long);
}

std::vector<AsterPosition> AsterTradingBook::longPositions(const std::vector<std::string>& instrumentCodes) const
{
    return selectRecords(m_positions, instrumentCodes, &AsterPosition::instrumentCode, &AsterPosition::isLong);
}

std::vector<AsterPosition> AsterTradingBook::longPositions(std::initializer_list<std::string> instrumentCodes) const
{
    return longPositions(std::vector<std::string>(instrumentCodes));
}

std::vector<AsterPosition> AsterTradingBook::shortPositions() const
{
    std::vector<AsterPosition> records;
    for (const AsterPosition& item : m_positions)
    {
        if (item.isShort())
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterPosition> AsterTradingBook::shortPositions(const std::string& instrumentCode) const
{
    return positions(instrumentCode, Aster::PositionDirection::Short);
}

std::vector<AsterPosition> AsterTradingBook::shortPositions(const std::vector<std::string>& instrumentCodes) const
{
    return selectRecords(m_positions, instrumentCodes, &AsterPosition::instrumentCode, &AsterPosition::isShort);
}

std::vector<AsterPosition> AsterTradingBook::shortPositions(std::initializer_list<std::string> instrumentCodes) const
{
    return shortPositions(std::vector<std::string>(instrumentCodes));
}

bool AsterTradingBook::containsPosition(const AsterPosition& position) const
{
    for (const AsterPosition& item : m_positions)
    {
        if (samePosition(item, position))
        {
            return true;
        }
    }
    return false;
}

bool AsterTradingBook::hasPosition() const
{
    for (const AsterPosition& item : m_positions)
    {
        if (item.hasPosition())
        {
            return true;
        }
    }
    return false;
}

bool AsterTradingBook::hasPosition(const std::string& instrumentCode) const
{
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode && item.hasPosition())
        {
            return true;
        }
    }
    return false;
}

bool AsterTradingBook::hasPosition(const AsterInstrument& instrument) const
{
    return hasPosition(instrument.code());
}

bool AsterTradingBook::hasLongPosition(const std::string& instrumentCode) const
{
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode && item.isLong() && item.hasPosition())
        {
            return true;
        }
    }
    return false;
}

bool AsterTradingBook::hasShortPosition(const std::string& instrumentCode) const
{
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode && item.isShort() && item.hasPosition())
        {
            return true;
        }
    }
    return false;
}

std::size_t AsterTradingBook::positionCount() const noexcept
{
    return m_positions.size();
}

std::size_t AsterTradingBook::positionCount(const std::string& instrumentCode) const
{
    std::size_t count = 0;
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            ++count;
        }
    }
    return count;
}

void AsterTradingBook::clearPositions()
{
    m_positions.clear();
}

int AsterTradingBook::longVolume(const std::string& instrumentCode) const
{
    std::int64_t volume = 0;
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode && item.isLong())
        {
            volume += item.volume();
        }
    }
    return checkedVolume(volume);
}

int AsterTradingBook::shortVolume(const std::string& instrumentCode) const
{
    std::int64_t volume = 0;
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode && item.isShort())
        {
            volume += item.volume();
        }
    }
    return checkedVolume(volume);
}

int AsterTradingBook::netVolume(const std::string& instrumentCode) const
{
    std::int64_t volume = 0;
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            volume += item.isLong() ? item.volume() : (item.isShort() ? -item.volume() : 0);
        }
    }
    return checkedVolume(volume);
}

int AsterTradingBook::availableLongVolume(const std::string& instrumentCode) const
{
    std::int64_t volume = 0;
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode && item.isLong())
        {
            volume += item.availableVolume();
        }
    }
    return checkedVolume(volume);
}

int AsterTradingBook::availableShortVolume(const std::string& instrumentCode) const
{
    std::int64_t volume = 0;
    for (const AsterPosition& item : m_positions)
    {
        if (item.instrumentCode() == instrumentCode && item.isShort())
        {
            volume += item.availableVolume();
        }
    }
    return checkedVolume(volume);
}

bool AsterTradingBook::updatePositionDetail(const AsterPositionDetail& positionDetail)
{
    if (!isValid() || !positionDetail.isValid() || positionDetail.brokerId() != m_investor.brokerId() ||
        positionDetail.tradingDate() != m_tradingDate || positionDetail.investorId() != m_investor.investorId())
    {
        return false;
    }
    for (AsterPositionDetail& item : m_positionDetails)
    {
        if (samePositionDetail(item, positionDetail))
        {
            item = positionDetail;
            return true;
        }
    }
    m_positionDetails.push_back(positionDetail);
    return true;
}

bool AsterTradingBook::removePositionDetail(const AsterPositionDetail& positionDetail)
{
    for (std::vector<AsterPositionDetail>::iterator it = m_positionDetails.begin(); it != m_positionDetails.end(); ++it)
    {
        if (samePositionDetail(*it, positionDetail))
        {
            m_positionDetails.erase(it);
            return true;
        }
    }
    return false;
}

bool AsterTradingBook::setPositionDetails(const std::vector<AsterPositionDetail>& positionDetails)
{
    if (!isValid())
    {
        return false;
    }
    AsterTradingBook snapshot(m_investor, m_tradingDate);
    for (const AsterPositionDetail& positionDetail : positionDetails)
    {
        if (!snapshot.updatePositionDetail(positionDetail))
        {
            return false;
        }
    }
    if (snapshot.m_positionDetails.size() != positionDetails.size())
    {
        return false;
    }
    m_positionDetails.swap(snapshot.m_positionDetails);
    return true;
}

std::vector<AsterPositionDetail> AsterTradingBook::positionDetails() const
{
    return m_positionDetails;
}

std::vector<AsterPositionDetail> AsterTradingBook::positionDetails(const std::string& instrumentCode) const
{
    std::vector<AsterPositionDetail> records;
    for (const AsterPositionDetail& item : m_positionDetails)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterPositionDetail> AsterTradingBook::positionDetails(const std::vector<std::string>& instrumentCodes) const
{
    return selectRecords(m_positionDetails, instrumentCodes, &AsterPositionDetail::instrumentCode);
}

std::vector<AsterPositionDetail> AsterTradingBook::positionDetails(std::initializer_list<std::string> instrumentCodes) const
{
    return positionDetails(std::vector<std::string>(instrumentCodes));
}

std::vector<AsterPositionDetail> AsterTradingBook::positionDetails(const AsterInstrument& instrument) const
{
    return positionDetails(instrument.code());
}

std::vector<AsterPositionDetail> AsterTradingBook::positionDetails(const AsterPosition& position) const
{
    std::vector<AsterPositionDetail> records;
    for (const AsterPositionDetail& item : m_positionDetails)
    {
        if (matchesPosition(item, position))
        {
            records.push_back(item);
        }
    }
    return records;
}

bool AsterTradingBook::containsPositionDetail(const AsterPositionDetail& positionDetail) const
{
    for (const AsterPositionDetail& item : m_positionDetails)
    {
        if (samePositionDetail(item, positionDetail))
        {
            return true;
        }
    }
    return false;
}

std::size_t AsterTradingBook::positionDetailCount() const noexcept
{
    return m_positionDetails.size();
}

std::size_t AsterTradingBook::positionDetailCount(const std::string& instrumentCode) const
{
    std::size_t count = 0;
    for (const AsterPositionDetail& item : m_positionDetails)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            ++count;
        }
    }
    return count;
}

void AsterTradingBook::clearPositionDetails()
{
    m_positionDetails.clear();
}

bool AsterTradingBook::updateMarginRate(const AsterMarginRate& marginRate)
{
    if (!isValid() || !marginRate.isValid() || marginRate.brokerId() != m_investor.brokerId() ||
        !acceptsRate(marginRate.investorRange(), marginRate.investorId()))
    {
        return false;
    }
    for (AsterMarginRate& item : m_marginRates)
    {
        if (sameMarginRate(item, marginRate))
        {
            item = marginRate;
            return true;
        }
    }
    m_marginRates.push_back(marginRate);
    return true;
}

bool AsterTradingBook::removeMarginRate(const AsterMarginRate& marginRate)
{
    for (std::vector<AsterMarginRate>::iterator it = m_marginRates.begin(); it != m_marginRates.end(); ++it)
    {
        if (sameMarginRate(*it, marginRate))
        {
            m_marginRates.erase(it);
            return true;
        }
    }
    return false;
}

AsterMarginRate AsterTradingBook::marginRate(const std::string& instrumentCode, Aster::HedgeFlag hedgeFlag) const
{
    const AsterMarginRate* match = nullptr;
    for (const AsterMarginRate& item : m_marginRates)
    {
        if (item.instrumentCode() == instrumentCode && item.hedgeFlag() == hedgeFlag)
        {
            if (match)
            {
                return AsterMarginRate();
            }
            match = &item;
        }
    }
    return match ? *match : AsterMarginRate();
}

AsterMarginRate AsterTradingBook::marginRate(const AsterInstrument& instrument, Aster::HedgeFlag hedgeFlag) const
{
    return marginRate(instrument.code(), hedgeFlag);
}

std::vector<AsterMarginRate> AsterTradingBook::marginRates() const
{
    return m_marginRates;
}

std::vector<AsterMarginRate> AsterTradingBook::marginRates(const std::string& instrumentCode) const
{
    std::vector<AsterMarginRate> records;
    for (const AsterMarginRate& item : m_marginRates)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterMarginRate> AsterTradingBook::marginRates(const std::vector<std::string>& instrumentCodes) const
{
    return selectRecords(m_marginRates, instrumentCodes, &AsterMarginRate::instrumentCode);
}

std::vector<AsterMarginRate> AsterTradingBook::marginRates(std::initializer_list<std::string> instrumentCodes) const
{
    return marginRates(std::vector<std::string>(instrumentCodes));
}

std::vector<AsterMarginRate> AsterTradingBook::marginRates(const AsterInstrument& instrument) const
{
    return marginRates(instrument.code());
}

bool AsterTradingBook::containsMarginRate(const AsterMarginRate& marginRate) const
{
    for (const AsterMarginRate& item : m_marginRates)
    {
        if (sameMarginRate(item, marginRate))
        {
            return true;
        }
    }
    return false;
}

std::size_t AsterTradingBook::marginRateCount() const noexcept
{
    return m_marginRates.size();
}

void AsterTradingBook::clearMarginRates()
{
    m_marginRates.clear();
}

bool AsterTradingBook::updateCommissionRate(const AsterCommissionRate& commissionRate)
{
    if (!isValid() || !commissionRate.isValid() || commissionRate.brokerId() != m_investor.brokerId() ||
        !acceptsRate(commissionRate.investorRange(), commissionRate.investorId()))
    {
        return false;
    }
    for (AsterCommissionRate& item : m_commissionRates)
    {
        if (sameCommissionRate(item, commissionRate))
        {
            item = commissionRate;
            return true;
        }
    }
    m_commissionRates.push_back(commissionRate);
    return true;
}

bool AsterTradingBook::removeCommissionRate(const AsterCommissionRate& commissionRate)
{
    for (std::vector<AsterCommissionRate>::iterator it = m_commissionRates.begin(); it != m_commissionRates.end(); ++it)
    {
        if (sameCommissionRate(*it, commissionRate))
        {
            m_commissionRates.erase(it);
            return true;
        }
    }
    return false;
}

AsterCommissionRate AsterTradingBook::commissionRate(const std::string& instrumentCode, Aster::BusinessType businessType) const
{
    const AsterCommissionRate* match = nullptr;
    for (const AsterCommissionRate& item : m_commissionRates)
    {
        if (item.instrumentCode() == instrumentCode && item.businessType() == businessType)
        {
            if (match)
            {
                return AsterCommissionRate();
            }
            match = &item;
        }
    }
    return match ? *match : AsterCommissionRate();
}

AsterCommissionRate AsterTradingBook::commissionRate(const AsterInstrument& instrument, Aster::BusinessType businessType) const
{
    return commissionRate(instrument.code(), businessType);
}

std::vector<AsterCommissionRate> AsterTradingBook::commissionRates() const
{
    return m_commissionRates;
}

std::vector<AsterCommissionRate> AsterTradingBook::commissionRates(const std::string& instrumentCode) const
{
    std::vector<AsterCommissionRate> records;
    for (const AsterCommissionRate& item : m_commissionRates)
    {
        if (item.instrumentCode() == instrumentCode)
        {
            records.push_back(item);
        }
    }
    return records;
}

std::vector<AsterCommissionRate> AsterTradingBook::commissionRates(const std::vector<std::string>& instrumentCodes) const
{
    return selectRecords(m_commissionRates, instrumentCodes, &AsterCommissionRate::instrumentCode);
}

std::vector<AsterCommissionRate> AsterTradingBook::commissionRates(std::initializer_list<std::string> instrumentCodes) const
{
    return commissionRates(std::vector<std::string>(instrumentCodes));
}

std::vector<AsterCommissionRate> AsterTradingBook::commissionRates(const AsterInstrument& instrument) const
{
    return commissionRates(instrument.code());
}

bool AsterTradingBook::containsCommissionRate(const AsterCommissionRate& commissionRate) const
{
    for (const AsterCommissionRate& item : m_commissionRates)
    {
        if (sameCommissionRate(item, commissionRate))
        {
            return true;
        }
    }
    return false;
}

std::size_t AsterTradingBook::commissionRateCount() const noexcept
{
    return m_commissionRates.size();
}

void AsterTradingBook::clearCommissionRates()
{
    m_commissionRates.clear();
}

bool AsterTradingBook::isValid() const
{
    return m_investor.isValid() && m_tradingDate.isValid();
}

bool AsterTradingBook::isEmpty() const noexcept
{
    return m_accounts.empty() && m_orders.empty() && m_trades.empty() && m_positions.empty() &&
           m_positionDetails.empty() && m_marginRates.empty() && m_commissionRates.empty();
}

void AsterTradingBook::clear()
{
    *this = AsterTradingBook();
}

bool AsterTradingBook::acceptsRate(Aster::InvestorRange investorRange, const std::string& investorId) const
{
    if (investorRange == Aster::InvestorRange::Group)
    {
        return investorId == m_investor.investorGroupId();
    }
    return (investorRange == Aster::InvestorRange::All && investorId.empty()) ||
           investorId == m_investor.investorId();
}

const AsterOrder* AsterTradingBook::relatedOrder(const AsterTrade& trade) const
{
    if (trade.brokerId() != m_investor.brokerId() || trade.investorId() != m_investor.investorId() ||
        trade.tradingDate() != m_tradingDate)
    {
        return nullptr;
    }
    const AsterOrder* match = nullptr;
    bool ambiguous = false;
    for (const AsterOrder& item : m_orders)
    {
        if (item.instrumentCode() != trade.instrumentCode() ||
            (!item.exchangeCode().empty() && item.exchangeCode() != trade.exchangeCode()))
        {
            continue;
        }
        if (!trade.orderSysId().empty() && !item.orderSysId().empty())
        {
            if (item.orderSysId() == trade.orderSysId() && item.exchangeCode() == trade.exchangeCode())
            {
                return &item;
            }
            continue;
        }
        if (!trade.orderLocalId().empty() && !item.orderLocalId().empty())
        {
            if (item.orderLocalId() != trade.orderLocalId())
            {
                continue;
            }
        }
        else if (trade.orderRef().empty() || item.orderRef() != trade.orderRef())
        {
            continue;
        }
        if (match)
        {
            ambiguous = true;
        }
        match = &item;
    }
    return ambiguous ? nullptr : match;
}

bool AsterTradingBook::belongsToOrder(const AsterTrade& trade, const AsterOrder& order) const
{
    const AsterOrder* match = relatedOrder(trade);
    return match && sameOrder(*match, order);
}

template<typename T>
std::vector<T> AsterTradingBook::selectRecords(const std::vector<T>& records, const std::vector<std::string>& keys,
                                                const std::string& (T::*key)() const, bool (T::*matches)() const)
{
    if (keys.empty() || records.empty())
    {
        return std::vector<T>();
    }
    std::unordered_map<std::string, std::vector<const T*>> groups;
    for (const std::string& code : keys)
    {
        groups.try_emplace(code);
    }
    for (const T& item : records)
    {
        const typename decltype(groups)::iterator group = groups.find((item.*key)());
        if (group != groups.end() && (!matches || (item.*matches)()))
        {
            group->second.push_back(&item);
        }
    }
    std::vector<T> snapshots;
    for (const std::string& code : keys)
    {
        const typename decltype(groups)::iterator group = groups.find(code);
        if (group == groups.end())
        {
            continue;
        }
        for (const T* item : group->second)
        {
            snapshots.push_back(*item);
        }
        groups.erase(group);
    }
    return snapshots;
}

bool AsterTradingBook::sameAccount(const AsterAccount& left, const AsterAccount& right)
{
    return left.brokerId() == right.brokerId() &&
           left.tradingDate() == right.tradingDate() &&
           left.accountId() == right.accountId() &&
           left.currency() == right.currency() &&
           left.businessType() == right.businessType();
}

bool AsterTradingBook::sameOrder(const AsterOrder& left, const AsterOrder& right)
{
    if (!sharesOrderIdentifier(left, right) || left.instrumentCode() != right.instrumentCode())
    {
        return false;
    }
    if (!left.exchangeCode().empty() && !right.exchangeCode().empty() && left.exchangeCode() != right.exchangeCode())
    {
        return false;
    }
    if (!left.orderSysId().empty() && !right.orderSysId().empty() && left.orderSysId() != right.orderSysId())
    {
        return false;
    }
    if (!left.orderRef().empty() && !right.orderRef().empty() && left.orderRef() != right.orderRef())
    {
        return false;
    }
    return (left.frontId() == 0 && left.sessionId() == 0) ||
           (right.frontId() == 0 && right.sessionId() == 0) ||
           (left.frontId() == right.frontId() && left.sessionId() == right.sessionId());
}

bool AsterTradingBook::sharesOrderIdentifier(const AsterOrder& left, const AsterOrder& right)
{
    if (left.brokerId() != right.brokerId() || left.investorId() != right.investorId() ||
        left.tradingDate() != right.tradingDate())
    {
        return false;
    }
    if (!left.exchangeCode().empty() && left.exchangeCode() == right.exchangeCode() &&
        !left.orderSysId().empty() && left.orderSysId() == right.orderSysId())
    {
        return true;
    }
    if (!left.orderRef().empty() && !right.orderRef().empty())
    {
        return left.orderRef() == right.orderRef() && left.frontId() == right.frontId() &&
               left.sessionId() == right.sessionId();
    }
    return !left.orderLocalId().empty() && left.orderLocalId() == right.orderLocalId() &&
           left.exchangeCode() == right.exchangeCode();
}

bool AsterTradingBook::sameTrade(const AsterTrade& left, const AsterTrade& right)
{
    return left.brokerId() == right.brokerId() &&
           left.investorId() == right.investorId() &&
           left.tradingDate() == right.tradingDate() &&
           left.exchangeCode() == right.exchangeCode() &&
           left.tradeId() == right.tradeId() &&
           left.instrumentCode() == right.instrumentCode() &&
           left.direction() == right.direction() &&
           left.investUnitId() == right.investUnitId();
}

bool AsterTradingBook::samePosition(const AsterPosition& left, const AsterPosition& right)
{
    return left.brokerId() == right.brokerId() &&
           left.investorId() == right.investorId() &&
           left.tradingDate() == right.tradingDate() &&
           left.exchangeCode() == right.exchangeCode() &&
           left.instrumentCode() == right.instrumentCode() &&
           left.investUnitId() == right.investUnitId() &&
           left.direction() == right.direction() &&
           left.hedgeFlag() == right.hedgeFlag() &&
           left.positionDate() == right.positionDate();
}

bool AsterTradingBook::samePositionDetail(const AsterPositionDetail& left, const AsterPositionDetail& right)
{
    return left.brokerId() == right.brokerId() &&
           left.investorId() == right.investorId() &&
           left.tradingDate() == right.tradingDate() &&
           left.exchangeCode() == right.exchangeCode() &&
           left.instrumentCode() == right.instrumentCode() &&
           left.investUnitId() == right.investUnitId() &&
           left.direction() == right.direction() &&
           left.hedgeFlag() == right.hedgeFlag() &&
           left.openDate() == right.openDate() &&
           left.tradeId() == right.tradeId() &&
           left.combinationInstrumentCode() == right.combinationInstrumentCode() &&
           left.tradeType() == right.tradeType() &&
           left.specialPositionType() == right.specialPositionType();
}

bool AsterTradingBook::sameMarginRate(const AsterMarginRate& left, const AsterMarginRate& right)
{
    return left.brokerId() == right.brokerId() &&
           left.instrumentCode() == right.instrumentCode() &&
           left.exchangeCode() == right.exchangeCode() &&
           left.investUnitId() == right.investUnitId() &&
           left.investorRange() == right.investorRange() &&
           left.investorId() == right.investorId() &&
           left.hedgeFlag() == right.hedgeFlag();
}

bool AsterTradingBook::sameCommissionRate(const AsterCommissionRate& left, const AsterCommissionRate& right)
{
    return left.brokerId() == right.brokerId() &&
           left.instrumentCode() == right.instrumentCode() &&
           left.exchangeCode() == right.exchangeCode() &&
           left.investUnitId() == right.investUnitId() &&
           left.investorRange() == right.investorRange() &&
           left.investorId() == right.investorId() &&
           left.businessType() == right.businessType();
}

bool AsterTradingBook::matchesPosition(const AsterPositionDetail& positionDetail, const AsterPosition& position)
{
    return positionDetail.brokerId() == position.brokerId() &&
           positionDetail.investorId() == position.investorId() &&
           positionDetail.tradingDate() == position.tradingDate() &&
           positionDetail.exchangeCode() == position.exchangeCode() &&
           positionDetail.instrumentCode() == position.instrumentCode() &&
           positionDetail.investUnitId() == position.investUnitId() &&
           positionDetail.hedgeFlag() == position.hedgeFlag() &&
           (position.isNet() || positionDetail.positionDirection() == position.direction()) &&
           (position.isToday() ? positionDetail.openDate() == position.tradingDate()
                               : position.isHistory() && positionDetail.openDate() < position.tradingDate());
}

int AsterTradingBook::checkedVolume(std::int64_t volume)
{
    if (volume < std::numeric_limits<int>::min() || volume > std::numeric_limits<int>::max())
    {
        throw std::overflow_error("汇总持仓手数超出范围");
    }
    return static_cast<int>(volume);
}
