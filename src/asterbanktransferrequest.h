#pragma once

#include <string>

#include "asterdate.h"
#include "astertime.h"
#include "astertypedef.h"

/**
 * @brief 银期转账请求，方向由调用方法确定。仅限本次操作，禁止复制、持久化、广播或记录口令。
 */
class AsterBankTransferRequest
{
public:
    enum class FeePayFlag
    {
        Unknown, ///< 未指定。
        Beneficiary, ///< 收款方承担。
        Our, ///< 付款方承担。
        Shared ///< 双方分担。
    };

public:
    /**
     * @brief 创建默认对象。
     */
    AsterBankTransferRequest();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param bankId 银行代码。
     * @param accountId 投资者帐号。
     * @param bankAccount 银行帐号。
     * @param currency 币种代码。
     * @param tradeAmount 转帐金额。
     */
    AsterBankTransferRequest(
        const std::string& bankId,
        const std::string& accountId,
        const std::string& bankAccount,
        const std::string& currency,
        double tradeAmount);

    /**
     * @brief 销毁前擦除对象持有的口令。
     */
    ~AsterBankTransferRequest();

public:
    /**
     * @brief 读取银行代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& bankId() const noexcept;

    /**
     * @brief 设置银行代码。
     *
     * @param bankId 银行代码，最多 3 字节。
     */
    void setBankId(const std::string& bankId);

    /**
     * @brief 读取银行分支机构代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& bankBranchId() const noexcept;

    /**
     * @brief 设置银行分支机构代码。
     *
     * @param bankBranchId 银行分支机构代码，最多 4 字节。
     */
    void setBankBranchId(const std::string& bankBranchId);

    /**
     * @brief 读取期商分支机构代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& brokerBranchId() const noexcept;

    /**
     * @brief 设置期商分支机构代码。
     *
     * @param brokerBranchId 期商分支机构代码，最多 30 字节。
     */
    void setBrokerBranchId(const std::string& brokerBranchId);

    /**
     * @brief 读取交易日期。
     *
     * @return 当前字段值。
     */
    AsterDate tradeDate() const noexcept;

    /**
     * @brief 设置交易日期。
     *
     * @param tradeDate 交易日期。
     */
    void setTradeDate(AsterDate tradeDate) noexcept;

    /**
     * @brief 读取交易时间。
     *
     * @return 当前字段值。
     */
    AsterTime tradeTime() const noexcept;

    /**
     * @brief 设置交易时间。
     *
     * @param tradeTime 交易时间。
     */
    void setTradeTime(AsterTime tradeTime) noexcept;

    /**
     * @brief 读取交易系统日期。
     *
     * @return 当前字段值。
     */
    AsterDate tradingDate() const noexcept;

    /**
     * @brief 设置交易系统日期。
     *
     * @param tradingDate 交易系统日期。
     */
    void setTradingDate(AsterDate tradingDate) noexcept;

    /**
     * @brief 读取客户姓名。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& customerName() const noexcept;

    /**
     * @brief 设置客户姓名。
     *
     * @param customerName 客户姓名，最多 160 字节。
     */
    void setCustomerName(const std::string& customerName);

    /**
     * @brief 读取证件类型。
     *
     * @return 当前字段值。
     */
    Aster::IdCardType idCardType() const noexcept;

    /**
     * @brief 设置证件类型。
     *
     * @param idCardType 证件类型。
     */
    void setIdCardType(Aster::IdCardType idCardType) noexcept;

    /**
     * @brief 读取证件号码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& idCardNumber() const noexcept;

    /**
     * @brief 设置证件号码。
     *
     * @param idCardNumber 证件号码，最多 50 字节。
     */
    void setIdCardNumber(const std::string& idCardNumber);

    /**
     * @brief 读取客户类型。
     *
     * @return 当前字段值。
     */
    Aster::CustomerType customerType() const noexcept;

    /**
     * @brief 设置客户类型。
     *
     * @param customerType 客户类型。
     */
    void setCustomerType(Aster::CustomerType customerType) noexcept;

    /**
     * @brief 读取银行帐号。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& bankAccount() const noexcept;

    /**
     * @brief 设置银行帐号。
     *
     * @param bankAccount 银行帐号，最多 40 字节。
     */
    void setBankAccount(const std::string& bankAccount);

    /**
     * @brief 读取银行密码。
     *
     * @return 仅供同步提交的借用引用，禁止保存、广播和记录。
     */
    const std::string& bankPassword() const noexcept;

    /**
     * @brief 擦除旧值并保存银行密码。
     *
     * @param bankPassword 银行密码，最多 40 字节。
     */
    void setBankPassword(const std::string& bankPassword);

    /**
     * @brief 读取投资者帐号。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& accountId() const noexcept;

    /**
     * @brief 设置投资者帐号。
     *
     * @param accountId 投资者帐号，最多 12 字节。
     */
    void setAccountId(const std::string& accountId);

    /**
     * @brief 读取期货密码。
     *
     * @return 仅供同步提交的借用引用，禁止保存、广播和记录。
     */
    const std::string& accountPassword() const noexcept;

    /**
     * @brief 擦除旧值并保存期货密码。
     *
     * @param accountPassword 期货密码，最多 40 字节。
     */
    void setAccountPassword(const std::string& accountPassword);

    /**
     * @brief 读取验证客户证件号码标志。
     *
     * @return 当前字段值。
     */
    bool verifyCertificate() const noexcept;

    /**
     * @brief 设置验证客户证件号码标志。
     *
     * @param verifyCertificate 验证客户证件号码标志。
     */
    void setVerifyCertificate(bool verifyCertificate) noexcept;

    /**
     * @brief 读取币种代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 设置币种代码。
     *
     * @param currency 币种代码，最多 3 字节。
     */
    void setCurrency(const std::string& currency);

    /**
     * @brief 读取转帐金额。
     *
     * @return 当前字段值。
     */
    double tradeAmount() const noexcept;

    /**
     * @brief 设置转帐金额。
     *
     * @param tradeAmount 转帐金额。
     */
    void setTradeAmount(double tradeAmount) noexcept;

    /**
     * @brief 读取期货可取金额。
     *
     * @return 当前字段值。
     */
    double futureFetchAmount() const noexcept;

    /**
     * @brief 设置期货可取金额。
     *
     * @param futureFetchAmount 期货可取金额。
     */
    void setFutureFetchAmount(double futureFetchAmount) noexcept;

    /**
     * @brief 读取费用支付标志。
     *
     * @return 当前字段值。
     */
    FeePayFlag feePayFlag() const noexcept;

    /**
     * @brief 设置费用支付标志。
     *
     * @param feePayFlag 费用支付标志。
     */
    void setFeePayFlag(FeePayFlag feePayFlag) noexcept;

    /**
     * @brief 读取应收客户费用。
     *
     * @return 当前字段值。
     */
    double customerFee() const noexcept;

    /**
     * @brief 设置应收客户费用。
     *
     * @param customerFee 应收客户费用。
     */
    void setCustomerFee(double customerFee) noexcept;

    /**
     * @brief 读取应收期货公司费用。
     *
     * @return 当前字段值。
     */
    double brokerFee() const noexcept;

    /**
     * @brief 设置应收期货公司费用。
     *
     * @param brokerFee 应收期货公司费用。
     */
    void setBrokerFee(double brokerFee) noexcept;

    /**
     * @brief 读取发送方给接收方的消息。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& message() const noexcept;

    /**
     * @brief 设置发送方给接收方的消息。
     *
     * @param message 发送方给接收方的消息，最多 128 字节。
     */
    void setMessage(const std::string& message);

    /**
     * @brief 读取银行帐号类型。
     *
     * @return 当前字段值。
     */
    Aster::BankAccountType bankAccountType() const noexcept;

    /**
     * @brief 设置银行帐号类型。
     *
     * @param bankAccountType 银行帐号类型。
     */
    void setBankAccountType(Aster::BankAccountType bankAccountType) noexcept;

    /**
     * @brief 读取渠道标志。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& deviceId() const noexcept;

    /**
     * @brief 设置渠道标志。
     *
     * @param deviceId 渠道标志，最多 2 字节。
     */
    void setDeviceId(const std::string& deviceId);

    /**
     * @brief 读取期货单位帐号类型。
     *
     * @return 当前字段值。
     */
    Aster::BankAccountType bankSecuritiesAccountType() const noexcept;

    /**
     * @brief 设置期货单位帐号类型。
     *
     * @param bankSecuritiesAccountType 期货单位帐号类型。
     */
    void setBankSecuritiesAccountType(Aster::BankAccountType bankSecuritiesAccountType) noexcept;

    /**
     * @brief 读取期货公司银行编码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& brokerIdByBank() const noexcept;

    /**
     * @brief 设置期货公司银行编码。
     *
     * @param brokerIdByBank 期货公司银行编码，最多 32 字节。
     */
    void setBrokerIdByBank(const std::string& brokerIdByBank);

    /**
     * @brief 读取期货单位帐号。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& bankSecuritiesAccount() const noexcept;

    /**
     * @brief 设置期货单位帐号。
     *
     * @param bankSecuritiesAccount 期货单位帐号，最多 40 字节。
     */
    void setBankSecuritiesAccount(const std::string& bankSecuritiesAccount);

    /**
     * @brief 读取银行密码标志。
     *
     * @return 当前字段值。
     */
    Aster::BankPasswordFlag bankPasswordFlag() const noexcept;

    /**
     * @brief 设置银行密码标志。
     *
     * @param bankPasswordFlag 银行密码标志。
     */
    void setBankPasswordFlag(Aster::BankPasswordFlag bankPasswordFlag) noexcept;

    /**
     * @brief 读取期货资金密码核对标志。
     *
     * @return 当前字段值。
     */
    Aster::BankPasswordFlag accountPasswordFlag() const noexcept;

    /**
     * @brief 设置期货资金密码核对标志。
     *
     * @param accountPasswordFlag 期货资金密码核对标志。
     */
    void setAccountPasswordFlag(Aster::BankPasswordFlag accountPasswordFlag) noexcept;

    /**
     * @brief 读取交易柜员。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& operatorCode() const noexcept;

    /**
     * @brief 设置交易柜员。
     *
     * @param operatorCode 交易柜员，最多 16 字节。
     */
    void setOperatorCode(const std::string& operatorCode);

    /**
     * @brief 检查字段、枚举及跨字段约束。不判断柜台权限或交易准入。
     *
     * @return 本地格式和业务约束均满足时返回 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断所有字段是否仍取默认值。
     *
     * @return 全部字段与默认构造一致时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除本次数据并恢复默认状态。
     */
    void clear();

private:
    AsterBankTransferRequest(const AsterBankTransferRequest&) = delete;
    AsterBankTransferRequest& operator=(const AsterBankTransferRequest&) = delete;
    AsterBankTransferRequest(AsterBankTransferRequest&&) = delete;
    AsterBankTransferRequest& operator=(AsterBankTransferRequest&&) = delete;

private:
    std::string m_bankId; ///< 银行代码。
    std::string m_bankBranchId; ///< 银行分支机构代码。
    std::string m_brokerBranchId; ///< 期商分支机构代码。
    AsterDate m_tradeDate; ///< 交易日期。
    AsterTime m_tradeTime; ///< 交易时间。
    AsterDate m_tradingDate; ///< 交易系统日期。
    std::string m_customerName; ///< 客户姓名。
    Aster::IdCardType m_idCardType; ///< 证件类型。
    std::string m_idCardNumber; ///< 证件号码。
    Aster::CustomerType m_customerType; ///< 客户类型。
    std::string m_bankAccount; ///< 银行帐号。
    std::string m_bankPassword; ///< 银行密码。
    std::string m_accountId; ///< 投资者帐号。
    std::string m_accountPassword; ///< 期货密码。
    bool m_verifyCertificate; ///< 验证客户证件号码标志。
    std::string m_currency; ///< 币种代码。
    double m_tradeAmount; ///< 转帐金额。
    double m_futureFetchAmount; ///< 期货可取金额。
    FeePayFlag m_feePayFlag; ///< 费用支付标志。
    double m_customerFee; ///< 应收客户费用。
    double m_brokerFee; ///< 应收期货公司费用。
    std::string m_message; ///< 发送方给接收方的消息。
    Aster::BankAccountType m_bankAccountType; ///< 银行帐号类型。
    std::string m_deviceId; ///< 渠道标志。
    Aster::BankAccountType m_bankSecuritiesAccountType; ///< 期货单位帐号类型。
    std::string m_brokerIdByBank; ///< 期货公司银行编码。
    std::string m_bankSecuritiesAccount; ///< 期货单位帐号。
    Aster::BankPasswordFlag m_bankPasswordFlag; ///< 银行密码标志。
    Aster::BankPasswordFlag m_accountPasswordFlag; ///< 期货资金密码核对标志。
    std::string m_operatorCode; ///< 交易柜员。
};
