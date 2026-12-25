#include "asterctpfields.h"

#include "asterbankbalancerequest.h"

AsterBankBalanceRequest::AsterBankBalanceRequest()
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

AsterBankBalanceRequest::AsterBankBalanceRequest(
    const std::string& bankId,
    const std::string& accountId,
    const std::string& bankAccount,
    const std::string& currency)
    : AsterBankBalanceRequest()
{
    setBankId(bankId);
    setAccountId(accountId);
    setBankAccount(bankAccount);
    setCurrency(currency);
}

AsterBankBalanceRequest::~AsterBankBalanceRequest()
{
    Aster::eraseCtpPassword(m_bankPassword);
    Aster::eraseCtpPassword(m_accountPassword);
}

const std::string& AsterBankBalanceRequest::bankId() const noexcept
{
    return m_bankId;
}

void AsterBankBalanceRequest::setBankId(const std::string& bankId)
{
    m_bankId = bankId;
}

const std::string& AsterBankBalanceRequest::bankBranchId() const noexcept
{
    return m_bankBranchId;
}

void AsterBankBalanceRequest::setBankBranchId(const std::string& bankBranchId)
{
    m_bankBranchId = bankBranchId;
}

const std::string& AsterBankBalanceRequest::brokerBranchId() const noexcept
{
    return m_brokerBranchId;
}

void AsterBankBalanceRequest::setBrokerBranchId(const std::string& brokerBranchId)
{
    m_brokerBranchId = brokerBranchId;
}

AsterDate AsterBankBalanceRequest::tradeDate() const noexcept
{
    return m_tradeDate;
}

void AsterBankBalanceRequest::setTradeDate(AsterDate tradeDate) noexcept
{
    m_tradeDate = tradeDate;
}

AsterTime AsterBankBalanceRequest::tradeTime() const noexcept
{
    return m_tradeTime;
}

void AsterBankBalanceRequest::setTradeTime(AsterTime tradeTime) noexcept
{
    m_tradeTime = tradeTime;
}

AsterDate AsterBankBalanceRequest::tradingDate() const noexcept
{
    return m_tradingDate;
}

void AsterBankBalanceRequest::setTradingDate(AsterDate tradingDate) noexcept
{
    m_tradingDate = tradingDate;
}

const std::string& AsterBankBalanceRequest::customerName() const noexcept
{
    return m_customerName;
}

void AsterBankBalanceRequest::setCustomerName(const std::string& customerName)
{
    m_customerName = customerName;
}

Aster::IdCardType AsterBankBalanceRequest::idCardType() const noexcept
{
    return m_idCardType;
}

void AsterBankBalanceRequest::setIdCardType(Aster::IdCardType idCardType) noexcept
{
    m_idCardType = idCardType;
}

const std::string& AsterBankBalanceRequest::idCardNumber() const noexcept
{
    return m_idCardNumber;
}

void AsterBankBalanceRequest::setIdCardNumber(const std::string& idCardNumber)
{
    m_idCardNumber = idCardNumber;
}

Aster::CustomerType AsterBankBalanceRequest::customerType() const noexcept
{
    return m_customerType;
}

void AsterBankBalanceRequest::setCustomerType(Aster::CustomerType customerType) noexcept
{
    m_customerType = customerType;
}

const std::string& AsterBankBalanceRequest::bankAccount() const noexcept
{
    return m_bankAccount;
}

void AsterBankBalanceRequest::setBankAccount(const std::string& bankAccount)
{
    m_bankAccount = bankAccount;
}

const std::string& AsterBankBalanceRequest::bankPassword() const noexcept
{
    return m_bankPassword;
}

void AsterBankBalanceRequest::setBankPassword(const std::string& bankPassword)
{
    if (&bankPassword == &m_bankPassword)
    {
        return;
    }
    Aster::eraseCtpPassword(m_bankPassword);
    m_bankPassword = bankPassword;
}

const std::string& AsterBankBalanceRequest::accountId() const noexcept
{
    return m_accountId;
}

void AsterBankBalanceRequest::setAccountId(const std::string& accountId)
{
    m_accountId = accountId;
}

const std::string& AsterBankBalanceRequest::accountPassword() const noexcept
{
    return m_accountPassword;
}

void AsterBankBalanceRequest::setAccountPassword(const std::string& accountPassword)
{
    if (&accountPassword == &m_accountPassword)
    {
        return;
    }
    Aster::eraseCtpPassword(m_accountPassword);
    m_accountPassword = accountPassword;
}

bool AsterBankBalanceRequest::verifyCertificate() const noexcept
{
    return m_verifyCertificate;
}

void AsterBankBalanceRequest::setVerifyCertificate(bool verifyCertificate) noexcept
{
    m_verifyCertificate = verifyCertificate;
}

const std::string& AsterBankBalanceRequest::currency() const noexcept
{
    return m_currency;
}

void AsterBankBalanceRequest::setCurrency(const std::string& currency)
{
    m_currency = currency;
}

Aster::BankAccountType AsterBankBalanceRequest::bankAccountType() const noexcept
{
    return m_bankAccountType;
}

void AsterBankBalanceRequest::setBankAccountType(Aster::BankAccountType bankAccountType) noexcept
{
    m_bankAccountType = bankAccountType;
}

const std::string& AsterBankBalanceRequest::deviceId() const noexcept
{
    return m_deviceId;
}

void AsterBankBalanceRequest::setDeviceId(const std::string& deviceId)
{
    m_deviceId = deviceId;
}

Aster::BankAccountType AsterBankBalanceRequest::bankSecuritiesAccountType() const noexcept
{
    return m_bankSecuritiesAccountType;
}

void AsterBankBalanceRequest::setBankSecuritiesAccountType(Aster::BankAccountType bankSecuritiesAccountType) noexcept
{
    m_bankSecuritiesAccountType = bankSecuritiesAccountType;
}

const std::string& AsterBankBalanceRequest::brokerIdByBank() const noexcept
{
    return m_brokerIdByBank;
}

void AsterBankBalanceRequest::setBrokerIdByBank(const std::string& brokerIdByBank)
{
    m_brokerIdByBank = brokerIdByBank;
}

const std::string& AsterBankBalanceRequest::bankSecuritiesAccount() const noexcept
{
    return m_bankSecuritiesAccount;
}

void AsterBankBalanceRequest::setBankSecuritiesAccount(const std::string& bankSecuritiesAccount)
{
    m_bankSecuritiesAccount = bankSecuritiesAccount;
}

Aster::BankPasswordFlag AsterBankBalanceRequest::bankPasswordFlag() const noexcept
{
    return m_bankPasswordFlag;
}

void AsterBankBalanceRequest::setBankPasswordFlag(Aster::BankPasswordFlag bankPasswordFlag) noexcept
{
    m_bankPasswordFlag = bankPasswordFlag;
}

Aster::BankPasswordFlag AsterBankBalanceRequest::accountPasswordFlag() const noexcept
{
    return m_accountPasswordFlag;
}

void AsterBankBalanceRequest::setAccountPasswordFlag(Aster::BankPasswordFlag accountPasswordFlag) noexcept
{
    m_accountPasswordFlag = accountPasswordFlag;
}

const std::string& AsterBankBalanceRequest::operatorCode() const noexcept
{
    return m_operatorCode;
}

void AsterBankBalanceRequest::setOperatorCode(const std::string& operatorCode)
{
    m_operatorCode = operatorCode;
}

bool AsterBankBalanceRequest::isValid() const noexcept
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

bool AsterBankBalanceRequest::isEmpty() const noexcept
{
    return m_bankId.empty() && m_bankBranchId.empty() && m_brokerBranchId.empty() &&
           m_tradeDate.isNull() && m_tradeTime.isNull() && m_tradingDate.isNull() && m_customerName.empty() &&
           m_idCardType == Aster::IdCardType::Unknown && m_idCardNumber.empty() &&
           m_customerType == Aster::CustomerType::Unknown && m_bankAccount.empty() && m_bankPassword.empty() &&
           m_accountId.empty() && m_accountPassword.empty() && !m_verifyCertificate &&
           m_currency.empty() && m_bankAccountType == Aster::BankAccountType::Unknown && m_deviceId.empty() &&
           m_bankSecuritiesAccountType == Aster::BankAccountType::Unknown && m_brokerIdByBank.empty() &&
           m_bankSecuritiesAccount.empty() && m_bankPasswordFlag == Aster::BankPasswordFlag::Unknown &&
           m_accountPasswordFlag == Aster::BankPasswordFlag::Unknown && m_operatorCode.empty();
}

void AsterBankBalanceRequest::clear()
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
    m_bankAccountType = Aster::BankAccountType::Unknown;
    m_deviceId.clear();
    m_bankSecuritiesAccountType = Aster::BankAccountType::Unknown;
    m_brokerIdByBank.clear();
    m_bankSecuritiesAccount.clear();
    m_bankPasswordFlag = Aster::BankPasswordFlag::Unknown;
    m_accountPasswordFlag = Aster::BankPasswordFlag::Unknown;
    m_operatorCode.clear();
}
