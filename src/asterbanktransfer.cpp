#include <cmath>
#include <limits>

#include "asterctpfields.h"

#include "asterbanktransfer.h"

AsterBankTransfer::AsterBankTransfer()
    : m_kind(Kind::Unknown)
    , m_tradeCode()
    , m_tradeDate()
    , m_tradeTime()
    , m_tradingDate()
    , m_bankId()
    , m_bankBranchId()
    , m_brokerId()
    , m_brokerBranchId()
    , m_accountId()
    , m_currency()
    , m_investorId()
    , m_userId()
    , m_bankAccountType(Aster::BankAccountType::Unknown)
    , m_futureAccountType(Aster::BankAccountType::Unknown)
    , m_plateSerial(0)
    , m_bankSerial()
    , m_futureSerial(0)
    , m_transactionId(0)
    , m_sessionId(0)
    , m_requestId(0)
    , m_tradeAmount(std::numeric_limits<double>::quiet_NaN())
    , m_futureFetchAmount(std::numeric_limits<double>::quiet_NaN())
    , m_customerFee(std::numeric_limits<double>::quiet_NaN())
    , m_brokerFee(std::numeric_limits<double>::quiet_NaN())
    , m_feePayFlag(AsterBankTransferRequest::FeePayFlag::Unknown)
    , m_availability(Availability::Unknown)
    , m_status(Status::Unknown)
    , m_repealTimeInterval(0)
    , m_repealedTimes(0)
    , m_bankRepealStatus(RepealStatus::Unknown)
    , m_brokerRepealStatus(RepealStatus::Unknown)
    , m_plateRepealSerial(0)
    , m_bankRepealSerial()
    , m_futureRepealSerial(0)
    , m_error()
{
}

AsterBankTransfer::Kind AsterBankTransfer::kind() const noexcept
{
    return m_kind;
}

void AsterBankTransfer::setKind(Kind kind) noexcept
{
    m_kind = kind;
}

const std::string& AsterBankTransfer::tradeCode() const noexcept
{
    return m_tradeCode;
}

void AsterBankTransfer::setTradeCode(const std::string& tradeCode)
{
    m_tradeCode = tradeCode;
}

const AsterDate& AsterBankTransfer::tradeDate() const noexcept
{
    return m_tradeDate;
}

void AsterBankTransfer::setTradeDate(const AsterDate& tradeDate) noexcept
{
    m_tradeDate = tradeDate;
}

const AsterTime& AsterBankTransfer::tradeTime() const noexcept
{
    return m_tradeTime;
}

void AsterBankTransfer::setTradeTime(const AsterTime& tradeTime) noexcept
{
    m_tradeTime = tradeTime;
}

const AsterDate& AsterBankTransfer::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterBankTransfer::setTradingDate(const AsterDate& tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

const std::string& AsterBankTransfer::bankId() const noexcept
{
    return m_bankId;
}

void AsterBankTransfer::setBankId(const std::string& bankId)
{
    m_bankId = bankId;
}

const std::string& AsterBankTransfer::bankBranchId() const noexcept
{
    return m_bankBranchId;
}

void AsterBankTransfer::setBankBranchId(const std::string& bankBranchId)
{
    m_bankBranchId = bankBranchId;
}

const std::string& AsterBankTransfer::brokerId() const noexcept
{
    return m_brokerId;
}

void AsterBankTransfer::setBrokerId(const std::string& brokerId)
{
    m_brokerId = brokerId;
}

const std::string& AsterBankTransfer::brokerBranchId() const noexcept
{
    return m_brokerBranchId;
}

void AsterBankTransfer::setBrokerBranchId(const std::string& brokerBranchId)
{
    m_brokerBranchId = brokerBranchId;
}

const std::string& AsterBankTransfer::accountId() const noexcept
{
    return m_accountId;
}

void AsterBankTransfer::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterBankTransfer::currency() const noexcept
{
    return m_currency;
}

void AsterBankTransfer::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

const std::string& AsterBankTransfer::investorId() const noexcept
{
    return m_investorId;
}

void AsterBankTransfer::setInvestorId(const std::string& investorId)
{
    m_investorId = investorId;
}

const std::string& AsterBankTransfer::userId() const noexcept
{
    return m_userId;
}

void AsterBankTransfer::setUserId(const std::string& userId)
{
    m_userId = userId;
}

Aster::BankAccountType AsterBankTransfer::bankAccountType() const noexcept
{
    return m_bankAccountType;
}

void AsterBankTransfer::setBankAccountType(Aster::BankAccountType bankAccountType) noexcept
{
    m_bankAccountType = bankAccountType;
}

Aster::BankAccountType AsterBankTransfer::futureAccountType() const noexcept
{
    return m_futureAccountType;
}

void AsterBankTransfer::setFutureAccountType(Aster::BankAccountType futureAccountType) noexcept
{
    m_futureAccountType = futureAccountType;
}

int AsterBankTransfer::plateSerial() const noexcept
{
    return m_plateSerial;
}

void AsterBankTransfer::setPlateSerial(int plateSerial) noexcept
{
    m_plateSerial = plateSerial;
}

const std::string& AsterBankTransfer::bankSerial() const noexcept
{
    return m_bankSerial;
}

void AsterBankTransfer::setBankSerial(const std::string& bankSerial)
{
    m_bankSerial = bankSerial;
}

int AsterBankTransfer::futureSerial() const noexcept
{
    return m_futureSerial;
}

void AsterBankTransfer::setFutureSerial(int futureSerial) noexcept
{
    m_futureSerial = futureSerial;
}

int AsterBankTransfer::transactionId() const noexcept
{
    return m_transactionId;
}

void AsterBankTransfer::setTransactionId(int transactionId) noexcept
{
    m_transactionId = transactionId;
}

int AsterBankTransfer::sessionId() const noexcept
{
    return m_sessionId;
}

void AsterBankTransfer::setSessionId(int sessionId) noexcept
{
    m_sessionId = sessionId;
}

int AsterBankTransfer::requestId() const noexcept
{
    return m_requestId;
}

void AsterBankTransfer::setRequestId(int requestId) noexcept
{
    m_requestId = requestId;
}

double AsterBankTransfer::tradeAmount() const noexcept
{
    return m_tradeAmount;
}

void AsterBankTransfer::setTradeAmount(double tradeAmount) noexcept
{
    m_tradeAmount = tradeAmount;
}

double AsterBankTransfer::futureFetchAmount() const noexcept
{
    return m_futureFetchAmount;
}

void AsterBankTransfer::setFutureFetchAmount(double futureFetchAmount) noexcept
{
    m_futureFetchAmount = futureFetchAmount;
}

double AsterBankTransfer::customerFee() const noexcept
{
    return m_customerFee;
}

void AsterBankTransfer::setCustomerFee(double customerFee) noexcept
{
    m_customerFee = customerFee;
}

double AsterBankTransfer::brokerFee() const noexcept
{
    return m_brokerFee;
}

void AsterBankTransfer::setBrokerFee(double brokerFee) noexcept
{
    m_brokerFee = brokerFee;
}

AsterBankTransferRequest::FeePayFlag AsterBankTransfer::feePayFlag() const noexcept
{
    return m_feePayFlag;
}

void AsterBankTransfer::setFeePayFlag(AsterBankTransferRequest::FeePayFlag feePayFlag) noexcept
{
    m_feePayFlag = feePayFlag;
}

AsterBankTransfer::Availability AsterBankTransfer::availability() const noexcept
{
    return m_availability;
}

void AsterBankTransfer::setAvailability(Availability availability) noexcept
{
    m_availability = availability;
}

AsterBankTransfer::Status AsterBankTransfer::status() const noexcept
{
    return m_status;
}

void AsterBankTransfer::setStatus(Status status) noexcept
{
    m_status = status;
}

int AsterBankTransfer::repealTimeInterval() const noexcept
{
    return m_repealTimeInterval;
}

void AsterBankTransfer::setRepealTimeInterval(int repealTimeInterval) noexcept
{
    m_repealTimeInterval = repealTimeInterval;
}

int AsterBankTransfer::repealedTimes() const noexcept
{
    return m_repealedTimes;
}

void AsterBankTransfer::setRepealedTimes(int repealedTimes) noexcept
{
    m_repealedTimes = repealedTimes;
}

AsterBankTransfer::RepealStatus AsterBankTransfer::bankRepealStatus() const noexcept
{
    return m_bankRepealStatus;
}

void AsterBankTransfer::setBankRepealStatus(RepealStatus bankRepealStatus) noexcept
{
    m_bankRepealStatus = bankRepealStatus;
}

AsterBankTransfer::RepealStatus AsterBankTransfer::brokerRepealStatus() const noexcept
{
    return m_brokerRepealStatus;
}

void AsterBankTransfer::setBrokerRepealStatus(RepealStatus brokerRepealStatus) noexcept
{
    m_brokerRepealStatus = brokerRepealStatus;
}

int AsterBankTransfer::plateRepealSerial() const noexcept
{
    return m_plateRepealSerial;
}

void AsterBankTransfer::setPlateRepealSerial(int plateRepealSerial) noexcept
{
    m_plateRepealSerial = plateRepealSerial;
}

const std::string& AsterBankTransfer::bankRepealSerial() const noexcept
{
    return m_bankRepealSerial;
}

void AsterBankTransfer::setBankRepealSerial(const std::string& bankRepealSerial)
{
    m_bankRepealSerial = bankRepealSerial;
}

int AsterBankTransfer::futureRepealSerial() const noexcept
{
    return m_futureRepealSerial;
}

void AsterBankTransfer::setFutureRepealSerial(int futureRepealSerial) noexcept
{
    m_futureRepealSerial = futureRepealSerial;
}

const AsterError& AsterBankTransfer::error() const noexcept
{
    return m_error;
}

void AsterBankTransfer::setError(const AsterError& error)
{
    m_error = error;
}

bool AsterBankTransfer::isValid() const noexcept
{
    return m_kind > Kind::Unknown &&
           m_kind <= Kind::Repeal &&
           (m_tradeDate.isNull() || m_tradeDate.isValid()) &&
           (m_tradeTime.isNull() || m_tradeTime.isValid()) &&
           (m_tradingDate.isNull() || m_tradingDate.isValid()) &&
           m_bankAccountType >= Aster::BankAccountType::Unknown &&
           m_bankAccountType <= Aster::BankAccountType::CreditCard &&
           m_futureAccountType >= Aster::BankAccountType::Unknown &&
           m_futureAccountType <= Aster::BankAccountType::CreditCard &&
           m_plateSerial >= 0 &&
           m_futureSerial >= 0 &&
           m_transactionId >= 0 &&
           m_requestId >= 0 &&
           std::isfinite(m_tradeAmount) &&
           (std::isnan(m_futureFetchAmount) ||
            (std::isfinite(m_futureFetchAmount) &&
            m_futureFetchAmount >= 0.0)) &&
           (std::isnan(m_customerFee) || (std::isfinite(m_customerFee) && m_customerFee >= 0.0)) &&
           (std::isnan(m_brokerFee) || (std::isfinite(m_brokerFee) && m_brokerFee >= 0.0)) &&
           m_feePayFlag >= AsterBankTransferRequest::FeePayFlag::Unknown &&
           m_feePayFlag <= AsterBankTransferRequest::FeePayFlag::Shared &&
           m_availability >= Availability::Unknown &&
           m_availability <= Availability::Repealed &&
           m_status >= Status::Unknown &&
           m_status <= Status::Repealed &&
           m_repealTimeInterval >= 0 &&
           m_repealedTimes >= 0 &&
           m_bankRepealStatus >= RepealStatus::Unknown &&
           m_bankRepealStatus <= RepealStatus::Completed &&
           m_brokerRepealStatus >= RepealStatus::Unknown &&
           m_brokerRepealStatus <= RepealStatus::Completed &&
           m_plateRepealSerial >= 0 &&
           m_futureRepealSerial >= 0 &&
           Aster::isValidCtpCode(m_bankId, 3) &&
           Aster::isValidCtpCode(m_brokerId, 10) &&
           Aster::isValidCtpCode(m_accountId, 12) &&
           Aster::isValidCtpCode(m_currency, 3) &&
           m_tradeAmount >= 0.0 &&
           (m_plateSerial > 0 ||
            !m_bankSerial.empty() ||
            m_futureSerial > 0 ||
            m_requestId > 0 ||
            m_transactionId > 0 ||
            m_plateRepealSerial > 0 ||
            !m_bankRepealSerial.empty() ||
            m_futureRepealSerial > 0) &&
           (m_kind == Kind::Serial || m_availability == Availability::Unknown) &&
           (m_kind != Kind::Serial || m_status == Status::Unknown) &&
           (m_kind == Kind::Repeal ||
            (m_bankRepealStatus == RepealStatus::Unknown &&
            m_brokerRepealStatus == RepealStatus::Unknown &&
            m_plateRepealSerial == 0 &&
            m_bankRepealSerial.empty() &&
            m_futureRepealSerial == 0 &&
            m_repealedTimes == 0 &&
            m_repealTimeInterval == 0)) &&
           (m_kind != Kind::Repeal ||
            m_plateRepealSerial > 0 ||
            !m_bankRepealSerial.empty() ||
            m_futureRepealSerial > 0);
}

bool AsterBankTransfer::isEmpty() const noexcept
{
    return m_kind == Kind::Unknown &&
           m_tradeCode.empty() &&
           m_tradeDate.isNull() &&
           m_tradeTime.isNull() &&
           m_tradingDate.isNull() &&
           m_bankId.empty() &&
           m_bankBranchId.empty() &&
           m_brokerId.empty() &&
           m_brokerBranchId.empty() &&
           m_accountId.empty() &&
           m_currency.empty() &&
           m_investorId.empty() &&
           m_userId.empty() &&
           m_bankAccountType == Aster::BankAccountType::Unknown &&
           m_futureAccountType == Aster::BankAccountType::Unknown &&
           m_plateSerial == 0 &&
           m_bankSerial.empty() &&
           m_futureSerial == 0 &&
           m_transactionId == 0 &&
           m_sessionId == 0 &&
           m_requestId == 0 &&
           std::isnan(m_tradeAmount) &&
           std::isnan(m_futureFetchAmount) &&
           std::isnan(m_customerFee) &&
           std::isnan(m_brokerFee) &&
           m_feePayFlag == AsterBankTransferRequest::FeePayFlag::Unknown &&
           m_availability == Availability::Unknown &&
           m_status == Status::Unknown &&
           m_repealTimeInterval == 0 &&
           m_repealedTimes == 0 &&
           m_bankRepealStatus == RepealStatus::Unknown &&
           m_brokerRepealStatus == RepealStatus::Unknown &&
           m_plateRepealSerial == 0 &&
           m_bankRepealSerial.empty() &&
           m_futureRepealSerial == 0 &&
           !m_error.hasError() && m_error.message().empty();
}

void AsterBankTransfer::clear()
{
    *this = AsterBankTransfer();
}
