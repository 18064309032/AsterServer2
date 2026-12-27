#include "astertradingcodeevent.h"

AsterTradingCodeEvent::AsterTradingCodeEvent(
        const AsterTd::TradingCode* record,
        const AsterError& error,
        int requestId,
        bool isLast)
    : m_tradingCode(record ? *record : AsterTd::TradingCode())
    , m_hasRecord(record != nullptr)
    , m_error(error)
    , m_requestId(requestId)
    , m_isLast(isLast)
{
}

const AsterTd::TradingCode& AsterTradingCodeEvent::tradingCode() const noexcept
{
    return m_tradingCode;
}

bool AsterTradingCodeEvent::hasRecord() const noexcept
{
    return m_hasRecord;
}

const AsterError& AsterTradingCodeEvent::error() const noexcept
{
    return m_error;
}

int AsterTradingCodeEvent::requestId() const noexcept
{
    return m_requestId;
}

bool AsterTradingCodeEvent::isLast() const noexcept
{
    return m_isLast;
}

std::string_view AsterTradingCodeEvent::name() const noexcept
{
    return "AsterTradingCodeEvent";
}

std::string_view AsterTradingCodeEvent::source() const noexcept
{
    return "AsterTdApi";
}

std::string_view AsterTradingCodeEvent::description() const noexcept
{
    return "交易编码";
}

AsterEvent::Category AsterTradingCodeEvent::category() const noexcept
{
    return Category::Account;
}
