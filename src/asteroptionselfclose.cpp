#include "asterctpfields.h"

#include "asteroptionselfclose.h"

AsterOptionSelfClose::AsterOptionSelfClose()
    : m_request()
    , m_brokerId()
    , m_investorId()
    , m_userId()
    , m_instrumentCode()
    , m_exchangeInstrumentCode()
    , m_optionSelfCloseLocalId()
    , m_optionSelfCloseSysId()
    , m_requestId(0)
    , m_frontId(0)
    , m_sessionId(0)
    , m_submitStatus(AsterOrder::SubmitStatus::Unknown)
    , m_result(AsterExecOrder::Result::Unknown)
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

const AsterOptionSelfCloseRequest& AsterOptionSelfClose::request() const noexcept
{
    return m_request;
}

void AsterOptionSelfClose::setRequest(const AsterOptionSelfCloseRequest& request)
{
    m_request = request;
}

const std::string& AsterOptionSelfClose::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterOptionSelfClose::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterOptionSelfClose::investorId() const noexcept
{
    return m_investorId;
}

void AsterOptionSelfClose::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterOptionSelfClose::userId() const noexcept
{
    return m_userId;
}

void AsterOptionSelfClose::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::string& AsterOptionSelfClose::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterOptionSelfClose::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterOptionSelfClose::exchangeInstrumentCode() const noexcept
{
    return m_exchangeInstrumentCode;
}

void AsterOptionSelfClose::setExchangeInstrumentCode(const std::string& exchangeInstrumentCode)
{
    m_exchangeInstrumentCode = exchangeInstrumentCode;
}

const std::string& AsterOptionSelfClose::optionSelfCloseLocalId() const noexcept
{
    return m_optionSelfCloseLocalId;
}

void AsterOptionSelfClose::setOptionSelfCloseLocalId(const std::string& optionSelfCloseLocalId)
{
    m_optionSelfCloseLocalId = optionSelfCloseLocalId;
}

const std::string& AsterOptionSelfClose::optionSelfCloseSysId() const noexcept
{
    return m_optionSelfCloseSysId;
}

void AsterOptionSelfClose::setOptionSelfCloseSysId(const std::string& optionSelfCloseSysId)
{
    m_optionSelfCloseSysId = optionSelfCloseSysId;
}

int AsterOptionSelfClose::requestId() const noexcept
{
    return m_requestId;
}

void AsterOptionSelfClose::setRequestId(int requestId) noexcept
{
    m_requestId = requestId;
}

int AsterOptionSelfClose::frontId() const noexcept
{
    return m_frontId;
}

void AsterOptionSelfClose::setFrontId(int frontId) noexcept
{
    m_frontId = frontId;
}

int AsterOptionSelfClose::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterOptionSelfClose::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

AsterOrder::SubmitStatus AsterOptionSelfClose::submitStatus() const noexcept
{
    return m_submitStatus;
}

void AsterOptionSelfClose::setSubmitStatus(AsterOrder::SubmitStatus submitStatus) noexcept
{
    m_submitStatus = submitStatus;
}

AsterExecOrder::Result AsterOptionSelfClose::result() const noexcept
{
    return m_result;
}

void AsterOptionSelfClose::setResult(AsterExecOrder::Result result) noexcept
{
    m_result = result;
}

int AsterOptionSelfClose::brokerSequence() const noexcept
{
    return m_brokerSequence;
}

void AsterOptionSelfClose::setBrokerSequence(int brokerSequence) noexcept
{
    m_brokerSequence = brokerSequence;
}

const std::string& AsterOptionSelfClose::activeUserId() const noexcept
{
    return m_activeUserId;
}

void AsterOptionSelfClose::setActiveUserId(const std::string& activeUserId)
{
    m_activeUserId = activeUserId;
}

const std::string& AsterOptionSelfClose::clearingParticipantId() const noexcept
{
    return m_clearingParticipantId;
}

void AsterOptionSelfClose::setClearingParticipantId(const std::string& clearingParticipantId)
{
    m_clearingParticipantId = clearingParticipantId;
}

const AsterDate& AsterOptionSelfClose::insertDate() const noexcept
{
    return m_insertDate;
}

void AsterOptionSelfClose::setInsertDate(const AsterDate& insertDate) noexcept
{
    m_insertDate = insertDate;
}

const AsterTime& AsterOptionSelfClose::insertTime() const noexcept
{
    return m_insertTime;
}

void AsterOptionSelfClose::setInsertTime(const AsterTime& insertTime) noexcept
{
    m_insertTime = insertTime;
}

const AsterTime& AsterOptionSelfClose::cancelTime() const noexcept
{
    return m_cancelTime;
}

void AsterOptionSelfClose::setCancelTime(const AsterTime& cancelTime) noexcept
{
    m_cancelTime = cancelTime;
}

const AsterDate& AsterOptionSelfClose::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterOptionSelfClose::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

int AsterOptionSelfClose::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterOptionSelfClose::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

int AsterOptionSelfClose::sequence() const noexcept
{
    return m_sequence;
}

void AsterOptionSelfClose::setSequence(int sequence) noexcept
{
    m_sequence = sequence;
}

int AsterOptionSelfClose::notifySequence() const noexcept
{
    return m_notifySequence;
}

void AsterOptionSelfClose::setNotifySequence(int notifySequence) noexcept
{
    m_notifySequence = notifySequence;
}

const std::string& AsterOptionSelfClose::statusMessage() const noexcept
{
    return m_statusMessage;
}

void AsterOptionSelfClose::setStatusMessage(const std::string& statusMessage)
{
    m_statusMessage = statusMessage;
}

const std::string& AsterOptionSelfClose::participantId() const noexcept
{
    return m_participantId;
}

void AsterOptionSelfClose::setParticipantId(const std::string& participantId)
{
    m_participantId = participantId;
}

const std::string& AsterOptionSelfClose::traderId() const noexcept
{
    return m_traderId;
}

void AsterOptionSelfClose::setTraderId(const std::string& traderId)
{
    m_traderId = traderId;
}

int AsterOptionSelfClose::installId() const noexcept
{
    return m_installId;
}

void AsterOptionSelfClose::setInstallId(int installId) noexcept
{
    m_installId = installId;
}

const std::string& AsterOptionSelfClose::branchId() const noexcept
{
    return m_branchId;
}

void AsterOptionSelfClose::setBranchId(const std::string& branchId)
{
    m_branchId = branchId;
}

const std::string& AsterOptionSelfClose::userProductInfo() const noexcept
{
    return m_userProductInfo;
}

void AsterOptionSelfClose::setUserProductInfo(const std::string& userProductInfo)
{
    m_userProductInfo = userProductInfo;
}

bool AsterOptionSelfClose::isValid() const noexcept
{
    return m_requestId >= 0 &&
           m_frontId >= 0 &&
           m_submitStatus >= AsterOrder::SubmitStatus::Unknown &&
           m_submitStatus <= AsterOrder::SubmitStatus::ModifyRejected &&
           m_result >= AsterExecOrder::Result::Unknown &&
           m_result <= AsterExecOrder::Result::InsufficientHistory &&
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
           (!m_request.optionSelfCloseRef().empty() ||
            !m_optionSelfCloseLocalId.empty() ||
            !m_optionSelfCloseSysId.empty()) &&
           (m_submitStatus != AsterOrder::SubmitStatus::Unknown || m_result != AsterExecOrder::Result::Unknown) &&
           m_insertDate.isNull() == m_insertTime.isNull() &&
           m_request.volume() > 0;
}

bool AsterOptionSelfClose::isEmpty() const noexcept
{
    return m_request.isEmpty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_userId.empty() &&
           m_instrumentCode.empty() &&
           m_exchangeInstrumentCode.empty() &&
           m_optionSelfCloseLocalId.empty() &&
           m_optionSelfCloseSysId.empty() &&
           m_requestId == 0 &&
           m_frontId == 0 &&
           m_sessionId == 0 &&
           m_submitStatus == AsterOrder::SubmitStatus::Unknown &&
           m_result == AsterExecOrder::Result::Unknown &&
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

void AsterOptionSelfClose::clear()
{
    *this = AsterOptionSelfClose();
}
