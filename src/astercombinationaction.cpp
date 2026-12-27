#include "asterctpfields.h"

#include "astercombinationaction.h"

AsterCombinationAction::AsterCombinationAction()
    : m_request()
    , m_brokerId()
    , m_investorId()
    , m_userId()
    , m_instrumentCode()
    , m_exchangeInstrumentCode()
    , m_actionLocalId()
    , m_clientId()
    , m_combinationTradeId()
    , m_status(AsterOrderActionReport::Status::Unknown)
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

const AsterCombinationRequest& AsterCombinationAction::request() const noexcept
{
    return m_request;
}

void AsterCombinationAction::setRequest(const AsterCombinationRequest& request)
{
    m_request = request;
}

const std::string& AsterCombinationAction::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterCombinationAction::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterCombinationAction::investorId() const noexcept
{
    return m_investorId;
}

void AsterCombinationAction::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterCombinationAction::userId() const noexcept
{
    return m_userId;
}

void AsterCombinationAction::setUserId(const std::string& userId)
{
    m_userId = userId;
}

const std::string& AsterCombinationAction::instrumentCode() const noexcept
{
    return m_instrumentCode;
}

void AsterCombinationAction::setInstrumentCode(const std::string& instrumentCode)
{
    m_instrumentCode = instrumentCode;
}

const std::string& AsterCombinationAction::exchangeInstrumentCode() const noexcept
{
    return m_exchangeInstrumentCode;
}

void AsterCombinationAction::setExchangeInstrumentCode(const std::string& exchangeInstrumentCode)
{
    m_exchangeInstrumentCode = exchangeInstrumentCode;
}

const std::string& AsterCombinationAction::actionLocalId() const noexcept
{
    return m_actionLocalId;
}

void AsterCombinationAction::setActionLocalId(const std::string& actionLocalId)
{
    m_actionLocalId = actionLocalId;
}

const std::string& AsterCombinationAction::clientId() const noexcept
{
    return m_clientId;
}

void AsterCombinationAction::setClientId(const std::string& clientId)
{
    m_clientId = clientId;
}

const std::string& AsterCombinationAction::combinationTradeId() const noexcept
{
    return m_combinationTradeId;
}

void AsterCombinationAction::setCombinationTradeId(const std::string& combinationTradeId)
{
    m_combinationTradeId = combinationTradeId;
}

AsterOrderActionReport::Status AsterCombinationAction::status() const noexcept
{
    return m_status;
}

void AsterCombinationAction::setStatus(AsterOrderActionReport::Status status) noexcept
{
    m_status = status;
}

const AsterDate& AsterCombinationAction::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterCombinationAction::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

int AsterCombinationAction::settlementId() const noexcept
{
    return m_settlementId;
}

void AsterCombinationAction::setSettlementId(int settlementId) noexcept
{
    m_settlementId = settlementId;
}

int AsterCombinationAction::sequence() const noexcept
{
    return m_sequence;
}

void AsterCombinationAction::setSequence(int sequence) noexcept
{
    m_sequence = sequence;
}

int AsterCombinationAction::notifySequence() const noexcept
{
    return m_notifySequence;
}

void AsterCombinationAction::setNotifySequence(int notifySequence) noexcept
{
    m_notifySequence = notifySequence;
}

const std::string& AsterCombinationAction::statusMessage() const noexcept
{
    return m_statusMessage;
}

void AsterCombinationAction::setStatusMessage(const std::string& statusMessage)
{
    m_statusMessage = statusMessage;
}

const std::string& AsterCombinationAction::participantId() const noexcept
{
    return m_participantId;
}

void AsterCombinationAction::setParticipantId(const std::string& participantId)
{
    m_participantId = participantId;
}

const std::string& AsterCombinationAction::traderId() const noexcept
{
    return m_traderId;
}

void AsterCombinationAction::setTraderId(const std::string& traderId)
{
    m_traderId = traderId;
}

int AsterCombinationAction::installId() const noexcept
{
    return m_installId;
}

void AsterCombinationAction::setInstallId(int installId) noexcept
{
    m_installId = installId;
}

const std::string& AsterCombinationAction::branchId() const noexcept
{
    return m_branchId;
}

void AsterCombinationAction::setBranchId(const std::string& branchId)
{
    m_branchId = branchId;
}

const std::string& AsterCombinationAction::userProductInfo() const noexcept
{
    return m_userProductInfo;
}

void AsterCombinationAction::setUserProductInfo(const std::string& userProductInfo)
{
    m_userProductInfo = userProductInfo;
}

bool AsterCombinationAction::isValid() const noexcept
{
    return m_status > AsterOrderActionReport::Status::Unknown &&
           m_status <= AsterOrderActionReport::Status::Rejected &&
           m_settlementId >= 0 &&
           m_sequence >= 0 &&
           m_notifySequence >= 0 &&
           m_installId >= 0 &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_investorId, 12) &&
           m_tradingDate.isValid() &&
           (!m_request.nativeInstrumentCode().empty() || !m_instrumentCode.empty()) &&
           (!m_request.combActionRef().empty() || !m_actionLocalId.empty() || !m_combinationTradeId.empty()) &&
           m_request.volume() > 0;
}

bool AsterCombinationAction::isEmpty() const noexcept
{
    return m_request.isEmpty() &&
           m_brokerId.empty() &&
           m_investorId.empty() &&
           m_userId.empty() &&
           m_instrumentCode.empty() &&
           m_exchangeInstrumentCode.empty() &&
           m_actionLocalId.empty() &&
           m_clientId.empty() &&
           m_combinationTradeId.empty() &&
           m_status == AsterOrderActionReport::Status::Unknown &&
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

void AsterCombinationAction::clear()
{
    *this = AsterCombinationAction();
}
