#include <cmath>

#include "asterctpfields.h"

#include "asterbanktransferrequest.h"

AsterBankTransferRequest::AsterBankTransferRequest()
    : m_bankId()
    , m_bankBranchId()
    , m_brokerBranchId()
    , m_tradeDate()
    , m_tradeTime()
    , m_tradingDate()
    , m_customerName()
    , m_idCardType(Aster::IdCardType::Unknown)
    , m_idCardNumber()
    , m_customerType(Aster::CustomerType::Unknown)
    , m_bankAccount()
    , m_bankPassword()
    , m_accountId()
    , m_accountPassword()
    , m_verifyCertificate(false)
    , m_currency()
    , m_tradeAmount(0.0)
    , m_futureFetchAmount(0.0)
    , m_feePayFlag(AsterBankTransferRequest::FeePayFlag::Unknown)
    , m_customerFee(0.0)
    , m_brokerFee(0.0)
    , m_message()
    , m_bankAccountType(Aster::BankAccountType::Unknown)
    , m_deviceId()
    , m_bankSecuritiesAccountType(Aster::BankAccountType::Unknown)
    , m_brokerIdByBank()
    , m_bankSecuritiesAccount()
    , m_bankPasswordFlag(Aster::BankPasswordFlag::Unknown)
    , m_accountPasswordFlag(Aster::BankPasswordFlag::Unknown)
    , m_operatorCode()
{
}

AsterBankTransferRequest::AsterBankTransferRequest(
    const std::string& bankId,
    const std::string& accountId,
    const std::string& bankAccount,
    const std::string& currency,
    double tradeAmount)
    : AsterBankTransferRequest()
{
    setBankId(bankId);
    setAccountId(accountId);
    setBankAccount(bankAccount);
    setCurrency(currency);
    setTradeAmount(tradeAmount);
}

AsterBankTransferRequest::~AsterBankTransferRequest()
{
    Aster::eraseCtpPassword(m_bankPassword);
    Aster::eraseCtpPassword(m_accountPassword);
}

const std::string& AsterBankTransferRequest::bankId() const noexcept
{
    return m_bankId;
}

void AsterBankTransferRequest::setBankId(const std::string& bankId)
{
    m_bankId = bankId;
}

const std::string& AsterBankTransferRequest::bankBranchId() const noexcept
{
    return m_bankBranchId;
}

void AsterBankTransferRequest::setBankBranchId(const std::string& bankBranchId)
{
    m_bankBranchId = bankBranchId;
}

const std::string& AsterBankTransferRequest::brokerBranchId() const noexcept
{
    return m_brokerBranchId;
}

void AsterBankTransferRequest::setBrokerBranchId(const std::string& brokerBranchId)
{
    m_brokerBranchId = brokerBranchId;
}

AsterDate AsterBankTransferRequest::tradeDate() const noexcept
{
    return m_tradeDate;
}

void AsterBankTransferRequest::setTradeDate(AsterDate tradeDate) noexcept
{
    m_tradeDate = tradeDate;
}

AsterTime AsterBankTransferRequest::tradeTime() const noexcept
{
    return m_tradeTime;
}

void AsterBankTransferRequest::setTradeTime(AsterTime tradeTime) noexcept
{
    m_tradeTime = tradeTime;
}

AsterDate AsterBankTransferRequest::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterBankTransferRequest::setTradingDate(AsterDate tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

const std::string& AsterBankTransferRequest::customerName() const noexcept
{
    return m_customerName;
}

void AsterBankTransferRequest::setCustomerName(const std::string& customerName)
{
    m_customerName = customerName;
}

Aster::IdCardType AsterBankTransferRequest::idCardType() const noexcept
{
    return m_idCardType;
}

void AsterBankTransferRequest::setIdCardType(Aster::IdCardType idCardType) noexcept
{
    m_idCardType = idCardType;
}

const std::string& AsterBankTransferRequest::idCardNumber() const noexcept
{
    return m_idCardNumber;
}

void AsterBankTransferRequest::setIdCardNumber(const std::string& idCardNumber)
{
    m_idCardNumber = idCardNumber;
}

Aster::CustomerType AsterBankTransferRequest::customerType() const noexcept
{
    return m_customerType;
}

void AsterBankTransferRequest::setCustomerType(Aster::CustomerType customerType) noexcept
{
    m_customerType = customerType;
}

const std::string& AsterBankTransferRequest::bankAccount() const noexcept
{
    return m_bankAccount;
}

void AsterBankTransferRequest::setBankAccount(const std::string& bankAccount)
{
    m_bankAccount = bankAccount;
}

const std::string& AsterBankTransferRequest::bankPassword() const noexcept
{
    return m_bankPassword;
}

void AsterBankTransferRequest::setBankPassword(const std::string& bankPassword)
{
    if (&bankPassword == &m_bankPassword)
    {
        return;
    }
    Aster::eraseCtpPassword(m_bankPassword);
    m_bankPassword = bankPassword;
}

const std::string& AsterBankTransferRequest::accountId() const noexcept
{
    return m_accountId;
}

void AsterBankTransferRequest::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterBankTransferRequest::accountPassword() const noexcept
{
    return m_accountPassword;
}

void AsterBankTransferRequest::setAccountPassword(const std::string& accountPassword)
{
    if (&accountPassword == &m_accountPassword)
    {
        return;
    }
    Aster::eraseCtpPassword(m_accountPassword);
    m_accountPassword = accountPassword;
}

bool AsterBankTransferRequest::verifyCertificate() const noexcept
{
    return m_verifyCertificate;
}

void AsterBankTransferRequest::setVerifyCertificate(bool verifyCertificate) noexcept
{
    m_verifyCertificate = verifyCertificate;
}

const std::string& AsterBankTransferRequest::currency() const noexcept
{
    return m_currency;
}

void AsterBankTransferRequest::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

double AsterBankTransferRequest::tradeAmount() const noexcept
{
    return m_tradeAmount;
}

void AsterBankTransferRequest::setTradeAmount(double tradeAmount) noexcept
{
    m_tradeAmount = tradeAmount;
}

double AsterBankTransferRequest::futureFetchAmount() const noexcept
{
    return m_futureFetchAmount;
}

void AsterBankTransferRequest::setFutureFetchAmount(double futureFetchAmount) noexcept
{
    m_futureFetchAmount = futureFetchAmount;
}

AsterBankTransferRequest::FeePayFlag AsterBankTransferRequest::feePayFlag() const noexcept
{
    return m_feePayFlag;
}

void AsterBankTransferRequest::setFeePayFlag(AsterBankTransferRequest::FeePayFlag feePayFlag) noexcept
{
    m_feePayFlag = feePayFlag;
}

double AsterBankTransferRequest::customerFee() const noexcept
{
    return m_customerFee;
}

void AsterBankTransferRequest::setCustomerFee(double customerFee) noexcept
{
    m_customerFee = customerFee;
}

double AsterBankTransferRequest::brokerFee() const noexcept
{
    return m_brokerFee;
}

void AsterBankTransferRequest::setBrokerFee(double brokerFee) noexcept
{
    m_brokerFee = brokerFee;
}

const std::string& AsterBankTransferRequest::message() const noexcept
{
    return m_message;
}

void AsterBankTransferRequest::setMessage(const std::string& message)
{
    m_message = message;
}

Aster::BankAccountType AsterBankTransferRequest::bankAccountType() const noexcept
{
    return m_bankAccountType;
}

void AsterBankTransferRequest::setBankAccountType(Aster::BankAccountType bankAccountType) noexcept
{
    m_bankAccountType = bankAccountType;
}

const std::string& AsterBankTransferRequest::deviceId() const noexcept
{
    return m_deviceId;
}

void AsterBankTransferRequest::setDeviceId(const std::string& deviceId)
{
    m_deviceId = deviceId;
}

Aster::BankAccountType AsterBankTransferRequest::bankSecuritiesAccountType() const noexcept
{
    return m_bankSecuritiesAccountType;
}

void AsterBankTransferRequest::setBankSecuritiesAccountType(Aster::BankAccountType bankSecuritiesAccountType) noexcept
{
    m_bankSecuritiesAccountType = bankSecuritiesAccountType;
}

const std::string& AsterBankTransferRequest::brokerIdByBank() const noexcept
{
    return m_brokerIdByBank;
}

void AsterBankTransferRequest::setBrokerIdByBank(const std::string& brokerIdByBank)
{
    m_brokerIdByBank = brokerIdByBank;
}

const std::string& AsterBankTransferRequest::bankSecuritiesAccount() const noexcept
{
    return m_bankSecuritiesAccount;
}

void AsterBankTransferRequest::setBankSecuritiesAccount(const std::string& bankSecuritiesAccount)
{
    m_bankSecuritiesAccount = bankSecuritiesAccount;
}

Aster::BankPasswordFlag AsterBankTransferRequest::bankPasswordFlag() const noexcept
{
    return m_bankPasswordFlag;
}

void AsterBankTransferRequest::setBankPasswordFlag(Aster::BankPasswordFlag bankPasswordFlag) noexcept
{
    m_bankPasswordFlag = bankPasswordFlag;
}

Aster::BankPasswordFlag AsterBankTransferRequest::accountPasswordFlag() const noexcept
{
    return m_accountPasswordFlag;
}

void AsterBankTransferRequest::setAccountPasswordFlag(Aster::BankPasswordFlag accountPasswordFlag) noexcept
{
    m_accountPasswordFlag = accountPasswordFlag;
}

const std::string& AsterBankTransferRequest::operatorCode() const noexcept
{
    return m_operatorCode;
}

void AsterBankTransferRequest::setOperatorCode(const std::string& operatorCode)
{
    m_operatorCode = operatorCode;
}

bool AsterBankTransferRequest::isValid() const noexcept
{
    if (!Aster::isValidCtpCode(m_bankId, 3))
    {
        return false;
    }
    if (!m_bankBranchId.empty() && !Aster::isValidCtpCode(m_bankBranchId, 4))
    {
        return false;
    }
    if (!m_brokerBranchId.empty() && !Aster::isValidCtpCode(m_brokerBranchId, 30))
    {
        return false;
    }
    if (!m_tradeDate.isNull() && !m_tradeDate.isValid())
    {
        return false;
    }
    if (!m_tradeTime.isNull() && !m_tradeTime.isValid())
    {
        return false;
    }
    if (!m_tradingDate.isNull() && !m_tradingDate.isValid())
    {
        return false;
    }
    if (m_customerName.size() > 160 || m_customerName.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_idCardType < Aster::IdCardType::Unknown || m_idCardType > Aster::IdCardType::Other)
    {
        return false;
    }
    if (!m_idCardNumber.empty() && !Aster::isValidCtpCode(m_idCardNumber, 50))
    {
        return false;
    }
    if (m_customerType < Aster::CustomerType::Unknown || m_customerType > Aster::CustomerType::Institution)
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_bankAccount, 40))
    {
        return false;
    }
    if (m_bankPassword.size() > 40 || m_bankPassword.find('\0') != std::string::npos)
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_accountId, 12))
    {
        return false;
    }
    if (m_accountPassword.size() > 40 || m_accountPassword.find('\0') != std::string::npos)
    {
        return false;
    }
    if (!Aster::isValidCtpCode(m_currency, 3))
    {
        return false;
    }
    if (!std::isfinite(m_tradeAmount) || m_tradeAmount <= 0.0)
    {
        return false;
    }
    if (!std::isfinite(m_futureFetchAmount) || m_futureFetchAmount < 0.0)
    {
        return false;
    }
    if (m_feePayFlag < AsterBankTransferRequest::FeePayFlag::Unknown || m_feePayFlag > AsterBankTransferRequest::FeePayFlag::Shared)
    {
        return false;
    }
    if (!std::isfinite(m_customerFee) || m_customerFee < 0.0)
    {
        return false;
    }
    if (!std::isfinite(m_brokerFee) || m_brokerFee < 0.0)
    {
        return false;
    }
    if (m_message.size() > 128 || m_message.find('\0') != std::string::npos)
    {
        return false;
    }
    if (m_bankAccountType < Aster::BankAccountType::Unknown || m_bankAccountType > Aster::BankAccountType::CreditCard)
    {
        return false;
    }
    if (!m_deviceId.empty() && !Aster::isValidCtpCode(m_deviceId, 2))
    {
        return false;
    }
    if (m_bankSecuritiesAccountType < Aster::BankAccountType::Unknown || m_bankSecuritiesAccountType > Aster::BankAccountType::CreditCard)
    {
        return false;
    }
    if (!m_brokerIdByBank.empty() && !Aster::isValidCtpCode(m_brokerIdByBank, 32))
    {
        return false;
    }
    if (!m_bankSecuritiesAccount.empty() && !Aster::isValidCtpCode(m_bankSecuritiesAccount, 40))
    {
        return false;
    }
    if (m_bankPasswordFlag < Aster::BankPasswordFlag::Unknown || m_bankPasswordFlag > Aster::BankPasswordFlag::EncryptedCheck)
    {
        return false;
    }
    if (m_accountPasswordFlag < Aster::BankPasswordFlag::Unknown || m_accountPasswordFlag > Aster::BankPasswordFlag::EncryptedCheck)
    {
        return false;
    }
    if (!m_operatorCode.empty() && !Aster::isValidCtpCode(m_operatorCode, 16))
    {
        return false;
    }
    if (m_verifyCertificate && (m_idCardType == Aster::IdCardType::Unknown || m_idCardNumber.empty()))
    {
        return false;
    }
    if ((m_bankPasswordFlag == Aster::BankPasswordFlag::PlainCheck ||
         m_bankPasswordFlag == Aster::BankPasswordFlag::EncryptedCheck) && m_bankPassword.empty())
    {
        return false;
    }
    if ((m_accountPasswordFlag == Aster::BankPasswordFlag::PlainCheck ||
         m_accountPasswordFlag == Aster::BankPasswordFlag::EncryptedCheck) && m_accountPassword.empty())
    {
        return false;
    }
    return true;
}

bool AsterBankTransferRequest::isEmpty() const noexcept
{
    return m_bankId.empty() && m_bankBranchId.empty() && m_brokerBranchId.empty() &&
           m_tradeDate.isNull() && m_tradeTime.isNull() && m_tradingDate.isNull() && m_customerName.empty() &&
           m_idCardType == Aster::IdCardType::Unknown && m_idCardNumber.empty() &&
           m_customerType == Aster::CustomerType::Unknown && m_bankAccount.empty() && m_bankPassword.empty() &&
           m_accountId.empty() && m_accountPassword.empty() && !m_verifyCertificate &&
           m_currency.empty() && m_tradeAmount == 0.0 && m_futureFetchAmount == 0.0 &&
           m_feePayFlag == AsterBankTransferRequest::FeePayFlag::Unknown && m_customerFee == 0.0 && m_brokerFee == 0.0 &&
           m_message.empty() && m_bankAccountType == Aster::BankAccountType::Unknown && m_deviceId.empty() &&
           m_bankSecuritiesAccountType == Aster::BankAccountType::Unknown && m_brokerIdByBank.empty() &&
           m_bankSecuritiesAccount.empty() && m_bankPasswordFlag == Aster::BankPasswordFlag::Unknown &&
           m_accountPasswordFlag == Aster::BankPasswordFlag::Unknown && m_operatorCode.empty();
}

void AsterBankTransferRequest::clear()
{
    m_bankId.clear();
    m_bankBranchId.clear();
    m_brokerBranchId.clear();
    m_tradeDate = AsterDate();
    m_tradeTime = AsterTime();
    m_tradingDate = AsterDate();
    m_customerName.clear();
    m_idCardType = Aster::IdCardType::Unknown;
    m_idCardNumber.clear();
    m_customerType = Aster::CustomerType::Unknown;
    m_bankAccount.clear();
    Aster::eraseCtpPassword(m_bankPassword);
    m_accountId.clear();
    Aster::eraseCtpPassword(m_accountPassword);
    m_verifyCertificate = false;
    m_currency.clear();
    m_tradeAmount = 0.0;
    m_futureFetchAmount = 0.0;
    m_feePayFlag = AsterBankTransferRequest::FeePayFlag::Unknown;
    m_customerFee = 0.0;
    m_brokerFee = 0.0;
    m_message.clear();
    m_bankAccountType = Aster::BankAccountType::Unknown;
    m_deviceId.clear();
    m_bankSecuritiesAccountType = Aster::BankAccountType::Unknown;
    m_brokerIdByBank.clear();
    m_bankSecuritiesAccount.clear();
    m_bankPasswordFlag = Aster::BankPasswordFlag::Unknown;
    m_accountPasswordFlag = Aster::BankPasswordFlag::Unknown;
    m_operatorCode.clear();
}
