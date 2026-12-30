#include "astersettlement.h"

AsterSettlement::AsterSettlement(std::int64_t accountId, const std::string& currency)
    : m_accountId(accountId),
      m_currency(currency),
      m_tradingDay(),
      m_settlementId(-1),
      m_content(),
      m_receivedAt(),
      m_confirmDate(),
      m_confirmTime()
{
}

std::int64_t AsterSettlement::accountId() const noexcept
{
    return m_accountId;
}

const std::string& AsterSettlement::currency() const noexcept
{
    return m_currency;
}

const AsterDate& AsterSettlement::tradingDay() const noexcept
{
    return m_tradingDay;
}

int AsterSettlement::settlementId() const noexcept
{
    return m_settlementId;
}

const std::string& AsterSettlement::content() const noexcept
{
    return m_content;
}

const AsterDateTime& AsterSettlement::receivedAt() const noexcept
{
    return m_receivedAt;
}

const AsterDate& AsterSettlement::confirmDate() const noexcept
{
    return m_confirmDate;
}

const AsterTime& AsterSettlement::confirmTime() const noexcept
{
    return m_confirmTime;
}

void AsterSettlement::setTradingDay(const AsterDate& tradingDay)
{
    m_tradingDay = tradingDay;
}

void AsterSettlement::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

void AsterSettlement::setContent(const std::string& content)
{
    m_content = content;
}

void AsterSettlement::setReceivedAt(const AsterDateTime& receivedAt)
{
    m_receivedAt = receivedAt;
}

void AsterSettlement::setConfirmDate(const AsterDate& date)
{
    m_confirmDate = date;
}

void AsterSettlement::setConfirmTime(const AsterTime& time)
{
    m_confirmTime = time;
}
