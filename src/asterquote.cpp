#include <cmath>

#include "asterctpfields.h"

#include "asterquote.h"

AsterQuote::AsterQuote()
    : m_request()
    , m_brokerId()
    , m_investorId()
    , m_userId()
    , m_instrumentCode()
    , m_exchangeInstrumentCode()
    , m_quoteLocalId()
    , m_quoteSysId()
    , m_requestId(0)
    , m_frontId(0)
    , m_sessionId(0)
    , m_submitStatus(AsterOrder::SubmitStatus::Unknown)
    , m_status(AsterOrder::Status::Unknown)
    , m_askOrderSysId()
    , m_bidOrderSysId()
    , m_accountId()
    , m_currency()
    , m_brokerSequence(0)
    , m_activeUserId()
    , m_clearingParticipantId()
    , m_insertDate()
    , m_insertTime()
    , m_cancelTime()
    , m_tradingDate()
    , m_settlementId(0)
    , m_sequence(0)
    , m_notifySequence(0)
    , m_statusMessage()
    , m_participantId()
    , m_traderId()
    , m_installId(0)
    , m_branchId()
    , m_userProductInfo()
{
}

const AsterQuoteRequest& AsterQuote::request() const noexcept
{
    return m_request;
}

void AsterQuote::setRequest(const AsterQuoteRequest& request)
{
    m_request = request;
}

const std::string& AsterQuote::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterQuote::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterQuote::investorId() const noexcept
{
    return m_investorId;
}

void AsterQuote::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterQuote::userId() const noexcept
{
    return m_userId;
}

void AsterQuote::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::string& AsterQuote::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterQuote::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterQuote::exchangeInstrumentCode() const noexcept
{
    return m_exchangeInstrumentCode;
}

void AsterQuote::setExchangeInstrumentCode(const std::string& exchangeInstrumentCode)
{
    m_exchangeInstrumentCode = exchangeInstrumentCode;
}

const std::string& AsterQuote::quoteLocalId() const noexcept
{
    return m_quoteLocalId;
}

void AsterQuote::setQuoteLocalId(const std::string& quoteLocalId)
{
    m_quoteLocalId = quoteLocalId;
}

const std::string& AsterQuote::quoteSysId() const noexcept
{
    return m_quoteSysId;
}

void AsterQuote::setQuoteSysId(const std::string& quoteSysId)
{
    m_quoteSysId = quoteSysId;
}

int AsterQuote::requestId() const noexcept
{
    return m_requestId;
}

void AsterQuote::setRequestId(int requestId) noexcept
{
    m_requestId = requestId;
}

int AsterQuote::frontId() const noexcept
{
    return m_frontId;
}

void AsterQuote::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterQuote::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterQuote::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

AsterOrder::SubmitStatus AsterQuote::submitStatus() const noexcept
{
    return m_submitStatus;
}

void AsterQuote::setSubmitStatus(AsterOrder::SubmitStatus submitStatus) noexcept
{
    m_submitStatus = submitStatus;
}

AsterOrder::Status AsterQuote::status() const noexcept
{
    return m_status;
}

void AsterQuote::setStatus(AsterOrder::Status status) noexcept
{
    m_status = status;
}

const std::string& AsterQuote::askOrderSysId() const noexcept
{
    return m_askOrderSysId;
}

void AsterQuote::setAskOrderSysId(const std::string& askOrderSysId)
{
    m_askOrderSysId = askOrderSysId;
}

const std::string& AsterQuote::bidOrderSysId() const noexcept
{
    return m_bidOrderSysId;
}

void AsterQuote::setBidOrderSysId(const std::string& bidOrderSysId)
{
    m_bidOrderSysId = bidOrderSysId;
}

const std::string& AsterQuote::accountId() const noexcept
{
    return m_accountId;
}

void AsterQuote::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterQuote::currency() const noexcept
{
    return m_currency;
}

void AsterQuote::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

int AsterQuote::brokerSequence() const noexcept
{
    return m_brokerSequence;
}

void AsterQuote::setBrokerSequence(int brokerSequence) noexcept
{
    m_brokerSequence = brokerSequence;
}

const std::string& AsterQuote::activeUserId() const noexcept
{
    return m_activeUserId;
}

void AsterQuote::setActiveUserId(const std::string& activeUserId)
{
    m_activeUserId = activeUserId;
}

const std::string& AsterQuote::clearingParticipantId() const noexcept
{
    return m_clearingParticipantId;
}

void AsterQuote::setClearingParticipantId(const std::string& clearingParticipantId)
{
    m_clearingParticipantId = clearingParticipantId;
}

const AsterDate& AsterQuote::insertDate() const noexcept
{
    return m_insertDate;
}

void AsterQuote::setInsertDate(const AsterDate& insertDate) noexcept
{
    m_insertDate = insertDate;
}

const AsterTime& AsterQuote::insertTime() const noexcept
{
    return m_insertTime;
}

void AsterQuote::setInsertTime(const AsterTime& insertTime) noexcept
{
    m_insertTime = insertTime;
}

const AsterTime& AsterQuote::cancelTime() const noexcept
{
    return m_cancelTime;
}

void AsterQuote::setCancelTime(const AsterTime& cancelTime) noexcept
{
    m_cancelTime = cancelTime;
}

const AsterDate& AsterQuote::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterQuote::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

int AsterQuote::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterQuote::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

int AsterQuote::sequence() const noexcept
{
    return m_sequence;
}

void AsterQuote::setSequence(int sequence) noexcept
{
    m_sequence = sequence;
}

int AsterQuote::notifySequence() const noexcept
{
    return m_notifySequence;
}

void AsterQuote::setNotifySequence(int notifySequence) noexcept
{
    m_notifySequence = notifySequence;
}

const std::string& AsterQuote::statusMessage() const noexcept
{
    return m_statusMessage;
}

void AsterQuote::setStatusMessage(const std::string& statusMessage)
{
    m_statusMessage = statusMessage;
}

const std::string& AsterQuote::participantId() const noexcept
{
    return m_participantId;
}

void AsterQuote::setParticipantId(const std::string& participantId)
{
    m_participantId = participantId;
}

const std::string& AsterQuote::traderId() const noexcept
{
    return m_traderId;
}

void AsterQuote::setTraderId(const std::string& traderId)
{
    m_traderId = traderId;
}

int AsterQuote::installId() const noexcept
{
    return m_installId;
}

void AsterQuote::setInstallId(int installId) noexcept
{
    m_installId = installId;
}

const std::string& AsterQuote::branchId() const noexcept
{
    return m_branchId;
}

void AsterQuote::setBranchId(const std::string& branchId)
{
    m_branchId = branchId;
}

const std::string& AsterQuote::userProductInfo() const noexcept
{
    return m_userProductInfo;
}

void AsterQuote::setUserProductInfo(const std::string& userProductInfo)
{
    m_userProductInfo = userProductInfo;
}

bool AsterQuote::isValid() const noexcept
{
    return m_requestId >= 0 &&
           m_frontId >= 0 &&
           m_submitStatus >= AsterOrder::SubmitStatus::Unknown &&
           m_submitStatus <= AsterOrder::SubmitStatus::ModifyRejected &&
           m_status >= AsterOrder::Status::Unknown &&
           m_status <= AsterOrder::Status::Touched &&
           m_brokerSequence >= 0 &&
           (m_insertDate.isNull() || m_insertDate.isValid()) &&
           (m_insertTime.isNull() || m_insertTime.isValid()) &&
           (m_cancelTime.isNull() || m_cancelTime.isValid()) &&
           m_settlementId >= 0 &&
           m_sequence >= 0 &&
           m_notifySequence >= 0 &&
           m_installId >= 0 &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           m_tradingDate.isValid() &&
           (!m_request.nativeInstrumentCode().empty() || !m_instrumentCode.empty()) &&
           (!m_request.quoteRef().empty() || !m_quoteLocalId.empty() || !m_quoteSysId.empty()) &&
           (m_submitStatus != AsterOrder::SubmitStatus::Unknown || m_status != AsterOrder::Status::Unknown) &&
           m_insertDate.isNull() == m_insertTime.isNull() &&
           m_request.askVolume() >= 0 &&
           m_request.bidVolume() >= 0 &&
           (m_request.askVolume() > 0 || m_request.bidVolume() > 0) &&
           m_request.sessionRequestSequence() >= 0 &&
           (m_request.askVolume() == 0 || std::isfinite(m_request.askPrice())) &&
           (m_request.bidVolume() == 0 || std::isfinite(m_request.bidPrice()));
}

bool AsterQuote::isEmpty() const noexcept
{
    return m_request.isEmpty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_userId.empty() &&
           m_instrumentCode.empty() &&
           m_exchangeInstrumentCode.empty() &&
           m_quoteLocalId.empty() &&
           m_quoteSysId.empty() &&
           m_requestId == 0 &&
           m_frontId == 0 &&
           m_sessionId == 0 &&
           m_submitStatus == AsterOrder::SubmitStatus::Unknown &&
           m_status == AsterOrder::Status::Unknown &&
           m_askOrderSysId.empty() &&
           m_bidOrderSysId.empty() &&
           m_accountId.empty() &&
           m_currency.empty() &&
           m_brokerSequence == 0 &&
           m_activeUserId.empty() &&
           m_clearingParticipantId.empty() &&
           m_insertDate.isNull() &&
           m_insertTime.isNull() &&
           m_cancelTime.isNull() &&
           m_tradingDate.isNull() &&
           m_settlementId == 0 &&
           m_sequence == 0 &&
           m_notifySequence == 0 &&
           m_statusMessage.empty() &&
           m_participantId.empty() &&
           m_traderId.empty() &&
           m_installId == 0 &&
           m_branchId.empty() &&
           m_userProductInfo.empty();
}

void AsterQuote::clear()
{
    *this = AsterQuote();
}
