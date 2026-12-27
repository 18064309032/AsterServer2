#include "asterinstrumentstatusevent.h"

AsterInstrumentStatusEvent::AsterInstrumentStatusEvent(
        const std::string& instrumentCode,
        Status previousStatus,
        Status currentStatus,
        const AsterDateTime& effectiveTime)
    : m_instrumentCode(instrumentCode)
    , m_previousStatus(previousStatus)
    , m_currentStatus(currentStatus)
    , m_effectiveTime(effectiveTime)
    , m_hasReport(false)
    , m_report()
{
}

AsterInstrumentStatusEvent::AsterInstrumentStatusEvent(const AsterTd::InstrumentStatus& report)
    : m_instrumentCode()
    , m_previousStatus(Status::Unknown)
    , m_currentStatus(Status::Unknown)
    , m_effectiveTime()
    , m_hasReport(true)
    , m_report(report)
{
    switch (report.instrumentStatus)
    {
    case AsterTd::Codes::InstrumentStatus::BeforeTrading: m_currentStatus = Status::BeforeTrading; break;
    case AsterTd::Codes::InstrumentStatus::NoTrading: m_currentStatus = Status::NoTrading; break;
    case AsterTd::Codes::InstrumentStatus::Continous: m_currentStatus = Status::Continuous; break;
    case AsterTd::Codes::InstrumentStatus::AuctionOrdering: m_currentStatus = Status::AuctionOrdering; break;
    case AsterTd::Codes::InstrumentStatus::AuctionBalance: m_currentStatus = Status::AuctionBalance; break;
    case AsterTd::Codes::InstrumentStatus::AuctionMatch: m_currentStatus = Status::AuctionMatch; break;
    case AsterTd::Codes::InstrumentStatus::Closed: m_currentStatus = Status::Closed; break;
    case AsterTd::Codes::InstrumentStatus::TransactionProcessing: m_currentStatus = Status::TransactionProcessing; break;
    }
}

const std::string& AsterInstrumentStatusEvent::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

AsterInstrumentStatusEvent::Status AsterInstrumentStatusEvent::previousStatus() const noexcept
{
    return m_previousStatus;
}

AsterInstrumentStatusEvent::Status AsterInstrumentStatusEvent::currentStatus() const noexcept
{
    return m_currentStatus;
}

const AsterDateTime& AsterInstrumentStatusEvent::effectiveTime() const noexcept
{
    return m_effectiveTime;
}

bool AsterInstrumentStatusEvent::hasReport() const noexcept
{
    return m_hasReport;
}

const AsterTd::InstrumentStatus& AsterInstrumentStatusEvent::report() const noexcept
{
    return m_report;
}

std::string_view AsterInstrumentStatusEvent::name() const noexcept
{
    return "AsterInstrumentStatusEvent";
}

std::string_view AsterInstrumentStatusEvent::source() const noexcept
{
    return m_hasReport ? "AsterTdApi" : "AsterTradeEngine";
}

std::string_view AsterInstrumentStatusEvent::description() const noexcept
{
    return m_hasReport ? "柜台合约状态通知" : "合约交易状态已改变";
}

AsterEvent::Category AsterInstrumentStatusEvent::category() const noexcept
{
    return Category::Market;
}
