#include "asterctpfields.h"

#include "asterexecorder.h"

AsterExecOrder::AsterExecOrder()
    : m_request()
    , m_brokerId()
    , m_investorId()
    , m_userId()
    , m_instrumentCode()
    , m_exchangeInstrumentCode()
    , m_execOrderLocalId()
    , m_execOrderSysId()
    , m_requestId(0)
    , m_frontId(0)
    , m_sessionId(0)
    , m_submitStatus(AsterOrder::SubmitStatus::Unknown)
    , m_result(Result::Unknown)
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

const AsterExecOrderRequest& AsterExecOrder::request() const noexcept
{
    return m_request;
}

void AsterExecOrder::setRequest(const AsterExecOrderRequest& request)
{
    m_request = request;
}

const std::string& AsterExecOrder::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterExecOrder::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterExecOrder::investorId() const noexcept
{
    return m_investorId;
}

void AsterExecOrder::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterExecOrder::userId() const noexcept
{
    return m_userId;
}

void AsterExecOrder::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::string& AsterExecOrder::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterExecOrder::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterExecOrder::exchangeInstrumentCode() const noexcept
{
    return m_exchangeInstrumentCode;
}

void AsterExecOrder::setExchangeInstrumentCode(const std::string& exchangeInstrumentCode)
{
    m_exchangeInstrumentCode = exchangeInstrumentCode;
}

const std::string& AsterExecOrder::execOrderLocalId() const noexcept
{
    return m_execOrderLocalId;
}

void AsterExecOrder::setExecOrderLocalId(const std::string& execOrderLocalId)
{
    m_execOrderLocalId = execOrderLocalId;
}

const std::string& AsterExecOrder::execOrderSysId() const noexcept
{
    return m_execOrderSysId;
}

void AsterExecOrder::setExecOrderSysId(const std::string& execOrderSysId)
{
    m_execOrderSysId = execOrderSysId;
}

int AsterExecOrder::requestId() const noexcept
{
    return m_requestId;
}

void AsterExecOrder::setRequestId(int requestId) noexcept
{
    m_requestId = requestId;
}

int AsterExecOrder::frontId() const noexcept
{
    return m_frontId;
}

void AsterExecOrder::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterExecOrder::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterExecOrder::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

AsterOrder::SubmitStatus AsterExecOrder::submitStatus() const noexcept
{
    return m_submitStatus;
}

void AsterExecOrder::setSubmitStatus(AsterOrder::SubmitStatus submitStatus) noexcept
{
    m_submitStatus = submitStatus;
}

AsterExecOrder::Result AsterExecOrder::result() const noexcept
{
    return m_result;
}

void AsterExecOrder::setResult(Result result) noexcept
{
    m_result = result;
}

int AsterExecOrder::brokerSequence() const noexcept
{
    return m_brokerSequence;
}

void AsterExecOrder::setBrokerSequence(int brokerSequence) noexcept
{
    m_brokerSequence = brokerSequence;
}

const std::string& AsterExecOrder::activeUserId() const noexcept
{
    return m_activeUserId;
}

void AsterExecOrder::setActiveUserId(const std::string& activeUserId)
{
    m_activeUserId = activeUserId;
}

const std::string& AsterExecOrder::clearingParticipantId() const noexcept
{
    return m_clearingParticipantId;
}

void AsterExecOrder::setClearingParticipantId(const std::string& clearingParticipantId)
{
    m_clearingParticipantId = clearingParticipantId;
}

const AsterDate& AsterExecOrder::insertDate() const noexcept
{
    return m_insertDate;
}

void AsterExecOrder::setInsertDate(const AsterDate& insertDate) noexcept
{
    m_insertDate = insertDate;
}

const AsterTime& AsterExecOrder::insertTime() const noexcept
{
    return m_insertTime;
}

void AsterExecOrder::setInsertTime(const AsterTime& insertTime) noexcept
{
    m_insertTime = insertTime;
}

const AsterTime& AsterExecOrder::cancelTime() const noexcept
{
    return m_cancelTime;
}

void AsterExecOrder::setCancelTime(const AsterTime& cancelTime) noexcept
{
    m_cancelTime = cancelTime;
}

const AsterDate& AsterExecOrder::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterExecOrder::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

int AsterExecOrder::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterExecOrder::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

int AsterExecOrder::sequence() const noexcept
{
    return m_sequence;
}

void AsterExecOrder::setSequence(int sequence) noexcept
{
    m_sequence = sequence;
}

int AsterExecOrder::notifySequence() const noexcept
{
    return m_notifySequence;
}

void AsterExecOrder::setNotifySequence(int notifySequence) noexcept
{
    m_notifySequence = notifySequence;
}

const std::string& AsterExecOrder::statusMessage() const noexcept
{
    return m_statusMessage;
}

void AsterExecOrder::setStatusMessage(const std::string& statusMessage)
{
    m_statusMessage = statusMessage;
}

const std::string& AsterExecOrder::participantId() const noexcept
{
    return m_participantId;
}

void AsterExecOrder::setParticipantId(const std::string& participantId)
{
    m_participantId = participantId;
}

const std::string& AsterExecOrder::traderId() const noexcept
{
    return m_traderId;
}

void AsterExecOrder::setTraderId(const std::string& traderId)
{
    m_traderId = traderId;
}

int AsterExecOrder::installId() const noexcept
{
    return m_installId;
}

void AsterExecOrder::setInstallId(int installId) noexcept
{
    m_installId = installId;
}

const std::string& AsterExecOrder::branchId() const noexcept
{
    return m_branchId;
}

void AsterExecOrder::setBranchId(const std::string& branchId)
{
    m_branchId = branchId;
}

const std::string& AsterExecOrder::userProductInfo() const noexcept
{
    return m_userProductInfo;
}

void AsterExecOrder::setUserProductInfo(const std::string& userProductInfo)
{
    m_userProductInfo = userProductInfo;
}

bool AsterExecOrder::isValid() const noexcept
{
    return m_requestId >= 0 &&
           m_frontId >= 0 &&
           m_submitStatus >= AsterOrder::SubmitStatus::Unknown &&
           m_submitStatus <= AsterOrder::SubmitStatus::ModifyRejected &&
           m_result >= Result::Unknown &&
           m_result <= Result::InsufficientHistory &&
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
           (!m_request.execOrderRef().empty() || !m_execOrderLocalId.empty() || !m_execOrderSysId.empty()) &&
           (m_submitStatus != AsterOrder::SubmitStatus::Unknown || m_result != Result::Unknown) &&
           m_insertDate.isNull() == m_insertTime.isNull() &&
           m_request.volume() > 0;
}

bool AsterExecOrder::isEmpty() const noexcept
{
    return m_request.isEmpty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_userId.empty() &&
           m_instrumentCode.empty() &&
           m_exchangeInstrumentCode.empty() &&
           m_execOrderLocalId.empty() &&
           m_execOrderSysId.empty() &&
           m_requestId == 0 &&
           m_frontId == 0 &&
           m_sessionId == 0 &&
           m_submitStatus == AsterOrder::SubmitStatus::Unknown &&
           m_result == Result::Unknown &&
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

void AsterExecOrder::clear()
{
    *this = AsterExecOrder();
}
