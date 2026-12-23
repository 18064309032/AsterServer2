#pragma once

#include <string>

#include "asterdate.h"
#include "astertypedef.h"

/**
 * @brief 单个资金账号、币种及业务类型的账户快照。
 * 保留接口回报的原始金额，缺失金额为 NaN，各计算结果不覆盖原始字段。
 */
class AsterAccount
{
public:
    /**
     * @brief 创建标识为空、业务类型未知、金额缺失的空账户。
     */
    AsterAccount();

public:
    /**
     * @brief 获取经纪公司代码。
     *
     * @return 本账户持有的只读字符串引用。
     */
    const std::string& brokerId() const noexcept;

    /**
     * @brief 设置经纪公司代码。
     *
     * @param brokerId 经纪公司代码。
     */
    void setBrokerId(const std::string& brokerId);

    /**
     * @brief 获取资金账号。
     *
     * @return 本账户持有的只读字符串引用。
     */
    const std::string& accountId() const noexcept;

    /**
     * @brief 设置资金账号。
     *
     * @param accountId 资金账号。
     */
    void setAccountId(const std::string& accountId);

    /**
     * @brief 获取币种代码。
     *
     * @return 本账户持有的只读字符串引用。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 设置币种代码。
     *
     * @param currency 币种代码。
     */
    void setCurrency(const std::string& currency);

    /**
     * @brief 获取业务类型。
     *
     * @return 业务类型。
     */
    Aster::BusinessType businessType() const noexcept;

    /**
     * @brief 设置业务类型。
     *
     * @param businessType 业务类型。
     */
    void setBusinessType(Aster::BusinessType businessType) noexcept;

    /**
     * @brief 获取上次质押金额。
     *
     * @return 上次质押金额，缺失时为 NaN。
     */
    double previousMortgage() const noexcept;

    /**
     * @brief 设置上次质押金额。
     *
     * @param previousMortgage 上次质押金额。
     */
    void setPreviousMortgage(double previousMortgage) noexcept;

    /**
     * @brief 获取上次信用额度。
     *
     * @return 上次信用额度，缺失时为 NaN。
     */
    double previousCredit() const noexcept;

    /**
     * @brief 设置上次信用额度。
     *
     * @param previousCredit 上次信用额度。
     */
    void setPreviousCredit(double previousCredit) noexcept;

    /**
     * @brief 获取上次存款额。
     *
     * @return 上次存款额，缺失时为 NaN。
     */
    double previousDeposit() const noexcept;

    /**
     * @brief 设置上次存款额。
     *
     * @param previousDeposit 上次存款额。
     */
    void setPreviousDeposit(double previousDeposit) noexcept;

    /**
     * @brief 获取上次结算准备金。
     *
     * @return 上次结算准备金，缺失时为 NaN。
     */
    double previousBalance() const noexcept;

    /**
     * @brief 设置上次结算准备金。
     *
     * @param previousBalance 上次结算准备金。
     */
    void setPreviousBalance(double previousBalance) noexcept;

    /**
     * @brief 获取上次占用的保证金。
     *
     * @return 上次占用的保证金，缺失时为 NaN。
     */
    double previousMargin() const noexcept;

    /**
     * @brief 设置上次占用的保证金。
     *
     * @param previousMargin 上次占用的保证金。
     */
    void setPreviousMargin(double previousMargin) noexcept;

    /**
     * @brief 获取期货结算准备金。
     *
     * @return 期货结算准备金，缺失时为 NaN。
     */
    double balance() const noexcept;

    /**
     * @brief 设置期货结算准备金。
     *
     * @param balance 期货结算准备金。
     */
    void setBalance(double balance) noexcept;

    /**
     * @brief 获取可用资金。
     *
     * @return 可用资金，缺失时为 NaN。
     */
    double available() const noexcept;

    /**
     * @brief 设置可用资金。
     *
     * @param available 可用资金。
     */
    void setAvailable(double available) noexcept;

    /**
     * @brief 获取可取资金。
     *
     * @return 可取资金，缺失时为 NaN。
     */
    double withdrawQuota() const noexcept;

    /**
     * @brief 设置可取资金。
     *
     * @param withdrawQuota 可取资金。
     */
    void setWithdrawQuota(double withdrawQuota) noexcept;

    /**
     * @brief 获取基本准备金。
     *
     * @return 基本准备金，缺失时为 NaN。
     */
    double reserve() const noexcept;

    /**
     * @brief 设置基本准备金。
     *
     * @param reserve 基本准备金。
     */
    void setReserve(double reserve) noexcept;

    /**
     * @brief 获取保底期货结算准备金。
     *
     * @return 保底期货结算准备金，缺失时为 NaN。
     */
    double reserveBalance() const noexcept;

    /**
     * @brief 设置保底期货结算准备金。
     *
     * @param reserveBalance 保底期货结算准备金。
     */
    void setReserveBalance(double reserveBalance) noexcept;

    /**
     * @brief 获取信用额度。
     *
     * @return 信用额度，缺失时为 NaN。
     */
    double credit() const noexcept;

    /**
     * @brief 设置信用额度。
     *
     * @param credit 信用额度。
     */
    void setCredit(double credit) noexcept;

    /**
     * @brief 获取质押金额。
     *
     * @return 质押金额，缺失时为 NaN。
     */
    double mortgage() const noexcept;

    /**
     * @brief 设置质押金额。
     *
     * @param mortgage 质押金额。
     */
    void setMortgage(double mortgage) noexcept;

    /**
     * @brief 获取入金金额。
     *
     * @return 入金金额，缺失时为 NaN。
     */
    double deposit() const noexcept;

    /**
     * @brief 设置入金金额。
     *
     * @param deposit 入金金额。
     */
    void setDeposit(double deposit) noexcept;

    /**
     * @brief 获取出金金额。
     *
     * @return 出金金额，缺失时为 NaN。
     */
    double withdraw() const noexcept;

    /**
     * @brief 设置出金金额。
     *
     * @param withdraw 出金金额。
     */
    void setWithdraw(double withdraw) noexcept;

    /**
     * @brief 获取利息基数。
     *
     * @return 利息基数，缺失时为 NaN。
     */
    double interestBase() const noexcept;

    /**
     * @brief 设置利息基数。
     *
     * @param interestBase 利息基数。
     */
    void setInterestBase(double interestBase) noexcept;

    /**
     * @brief 获取利息收入。
     *
     * @return 利息收入，缺失时为 NaN。
     */
    double interest() const noexcept;

    /**
     * @brief 设置利息收入。
     *
     * @param interest 利息收入。
     */
    void setInterest(double interest) noexcept;

    /**
     * @brief 获取资金差额。
     *
     * @return 资金差额，缺失时为 NaN。
     */
    double cashIn() const noexcept;

    /**
     * @brief 设置资金差额。
     *
     * @param cashIn 资金差额。
     */
    void setCashIn(double cashIn) noexcept;

    /**
     * @brief 获取当前保证金总额。
     *
     * @return 当前保证金总额，缺失时为 NaN。
     */
    double margin() const noexcept;

    /**
     * @brief 设置当前保证金总额。
     *
     * @param margin 当前保证金总额。
     */
    void setMargin(double margin) noexcept;

    /**
     * @brief 获取交易所保证金。
     *
     * @return 交易所保证金，缺失时为 NaN。
     */
    double exchangeMargin() const noexcept;

    /**
     * @brief 设置交易所保证金。
     *
     * @param exchangeMargin 交易所保证金。
     */
    void setExchangeMargin(double exchangeMargin) noexcept;

    /**
     * @brief 获取投资者交割保证金。
     *
     * @return 投资者交割保证金，缺失时为 NaN。
     */
    double deliveryMargin() const noexcept;

    /**
     * @brief 设置投资者交割保证金。
     *
     * @param deliveryMargin 投资者交割保证金。
     */
    void setDeliveryMargin(double deliveryMargin) noexcept;

    /**
     * @brief 获取交易所交割保证金。
     *
     * @return 交易所交割保证金，缺失时为 NaN。
     */
    double exchangeDeliveryMargin() const noexcept;

    /**
     * @brief 设置交易所交割保证金。
     *
     * @param exchangeDeliveryMargin 交易所交割保证金。
     */
    void setExchangeDeliveryMargin(double exchangeDeliveryMargin) noexcept;

    /**
     * @brief 获取冻结的保证金。
     *
     * @return 冻结的保证金，缺失时为 NaN。
     */
    double frozenMargin() const noexcept;

    /**
     * @brief 设置冻结的保证金。
     *
     * @param frozenMargin 冻结的保证金。
     */
    void setFrozenMargin(double frozenMargin) noexcept;

    /**
     * @brief 获取冻结的资金。
     *
     * @return 冻结的资金，缺失时为 NaN。
     */
    double frozenCash() const noexcept;

    /**
     * @brief 设置冻结的资金。
     *
     * @param frozenCash 冻结的资金。
     */
    void setFrozenCash(double frozenCash) noexcept;

    /**
     * @brief 获取冻结的手续费。
     *
     * @return 冻结的手续费，缺失时为 NaN。
     */
    double frozenCommission() const noexcept;

    /**
     * @brief 设置冻结的手续费。
     *
     * @param frozenCommission 冻结的手续费。
     */
    void setFrozenCommission(double frozenCommission) noexcept;

    /**
     * @brief 获取手续费。
     *
     * @return 手续费，缺失时为 NaN。
     */
    double commission() const noexcept;

    /**
     * @brief 设置手续费。
     *
     * @param commission 手续费。
     */
    void setCommission(double commission) noexcept;

    /**
     * @brief 获取平仓盈亏。
     *
     * @return 平仓盈亏，缺失时为 NaN。
     */
    double closeProfit() const noexcept;

    /**
     * @brief 设置平仓盈亏。
     *
     * @param closeProfit 平仓盈亏。
     */
    void setCloseProfit(double closeProfit) noexcept;

    /**
     * @brief 获取持仓盈亏。
     *
     * @return 持仓盈亏，缺失时为 NaN。
     */
    double positionProfit() const noexcept;

    /**
     * @brief 设置持仓盈亏。
     *
     * @param positionProfit 持仓盈亏。
     */
    void setPositionProfit(double positionProfit) noexcept;

    /**
     * @brief 获取上次货币质入金额。
     *
     * @return 上次货币质入金额，缺失时为 NaN。
     */
    double previousFundMortgageIn() const noexcept;

    /**
     * @brief 设置上次货币质入金额。
     *
     * @param previousFundMortgageIn 上次货币质入金额。
     */
    void setPreviousFundMortgageIn(double previousFundMortgageIn) noexcept;

    /**
     * @brief 获取上次货币质出金额。
     *
     * @return 上次货币质出金额，缺失时为 NaN。
     */
    double previousFundMortgageOut() const noexcept;

    /**
     * @brief 设置上次货币质出金额。
     *
     * @param previousFundMortgageOut 上次货币质出金额。
     */
    void setPreviousFundMortgageOut(double previousFundMortgageOut) noexcept;

    /**
     * @brief 获取货币质入金额。
     *
     * @return 货币质入金额，缺失时为 NaN。
     */
    double fundMortgageIn() const noexcept;

    /**
     * @brief 设置货币质入金额。
     *
     * @param fundMortgageIn 货币质入金额。
     */
    void setFundMortgageIn(double fundMortgageIn) noexcept;

    /**
     * @brief 获取货币质出金额。
     *
     * @return 货币质出金额，缺失时为 NaN。
     */
    double fundMortgageOut() const noexcept;

    /**
     * @brief 设置货币质出金额。
     *
     * @param fundMortgageOut 货币质出金额。
     */
    void setFundMortgageOut(double fundMortgageOut) noexcept;

    /**
     * @brief 获取货币质押余额。
     *
     * @return 货币质押余额，缺失时为 NaN。
     */
    double fundMortgageAvailable() const noexcept;

    /**
     * @brief 设置货币质押余额。
     *
     * @param fundMortgageAvailable 货币质押余额。
     */
    void setFundMortgageAvailable(double fundMortgageAvailable) noexcept;

    /**
     * @brief 获取可质押货币金额。
     *
     * @return 可质押货币金额，缺失时为 NaN。
     */
    double mortgageableFund() const noexcept;

    /**
     * @brief 设置可质押货币金额。
     *
     * @param mortgageableFund 可质押货币金额。
     */
    void setMortgageableFund(double mortgageableFund) noexcept;

    /**
     * @brief 获取特殊产品占用保证金。
     *
     * @return 特殊产品占用保证金，缺失时为 NaN。
     */
    double specialProductMargin() const noexcept;

    /**
     * @brief 设置特殊产品占用保证金。
     *
     * @param specialProductMargin 特殊产品占用保证金。
     */
    void setSpecialProductMargin(double specialProductMargin) noexcept;

    /**
     * @brief 获取特殊产品冻结保证金。
     *
     * @return 特殊产品冻结保证金，缺失时为 NaN。
     */
    double specialProductFrozenMargin() const noexcept;

    /**
     * @brief 设置特殊产品冻结保证金。
     *
     * @param specialProductFrozenMargin 特殊产品冻结保证金。
     */
    void setSpecialProductFrozenMargin(double specialProductFrozenMargin) noexcept;

    /**
     * @brief 获取特殊产品手续费。
     *
     * @return 特殊产品手续费，缺失时为 NaN。
     */
    double specialProductCommission() const noexcept;

    /**
     * @brief 设置特殊产品手续费。
     *
     * @param specialProductCommission 特殊产品手续费。
     */
    void setSpecialProductCommission(double specialProductCommission) noexcept;

    /**
     * @brief 获取特殊产品冻结手续费。
     *
     * @return 特殊产品冻结手续费，缺失时为 NaN。
     */
    double specialProductFrozenCommission() const noexcept;

    /**
     * @brief 设置特殊产品冻结手续费。
     *
     * @param specialProductFrozenCommission 特殊产品冻结手续费。
     */
    void setSpecialProductFrozenCommission(double specialProductFrozenCommission) noexcept;

    /**
     * @brief 获取特殊产品持仓盈亏。
     *
     * @return 特殊产品持仓盈亏，缺失时为 NaN。
     */
    double specialProductPositionProfit() const noexcept;

    /**
     * @brief 设置特殊产品持仓盈亏。
     *
     * @param specialProductPositionProfit 特殊产品持仓盈亏。
     */
    void setSpecialProductPositionProfit(double specialProductPositionProfit) noexcept;

    /**
     * @brief 获取特殊产品平仓盈亏。
     *
     * @return 特殊产品平仓盈亏，缺失时为 NaN。
     */
    double specialProductCloseProfit() const noexcept;

    /**
     * @brief 设置特殊产品平仓盈亏。
     *
     * @param specialProductCloseProfit 特殊产品平仓盈亏。
     */
    void setSpecialProductCloseProfit(double specialProductCloseProfit) noexcept;

    /**
     * @brief 获取按算法计算的特殊产品持仓盈亏。
     *
     * @return 按算法计算的特殊产品持仓盈亏，缺失时为 NaN。
     */
    double specialProductPositionProfitByAlgorithm() const noexcept;

    /**
     * @brief 设置按算法计算的特殊产品持仓盈亏。
     *
     * @param specialProductPositionProfitByAlgorithm 按算法计算的特殊产品持仓盈亏。
     */
    void setSpecialProductPositionProfitByAlgorithm(double specialProductPositionProfitByAlgorithm) noexcept;

    /**
     * @brief 获取特殊产品交易所保证金。
     *
     * @return 特殊产品交易所保证金，缺失时为 NaN。
     */
    double specialProductExchangeMargin() const noexcept;

    /**
     * @brief 设置特殊产品交易所保证金。
     *
     * @param specialProductExchangeMargin 特殊产品交易所保证金。
     */
    void setSpecialProductExchangeMargin(double specialProductExchangeMargin) noexcept;

    /**
     * @brief 获取延时换汇冻结金额。
     *
     * @return 延时换汇冻结金额，缺失时为 NaN。
     */
    double frozenSwap() const noexcept;

    /**
     * @brief 设置延时换汇冻结金额。
     *
     * @param frozenSwap 延时换汇冻结金额。
     */
    void setFrozenSwap(double frozenSwap) noexcept;

    /**
     * @brief 获取剩余换汇额度。
     *
     * @return 剩余换汇额度，缺失时为 NaN。
     */
    double remainingSwap() const noexcept;

    /**
     * @brief 设置剩余换汇额度。
     *
     * @param remainingSwap 剩余换汇额度。
     */
    void setRemainingSwap(double remainingSwap) noexcept;

    /**
     * @brief 获取交易日。
     *
     * @return 交易日。
     */
    AsterDate tradingDate() const noexcept;

    /**
     * @brief 设置交易日。
     *
     * @param tradingDate 交易日。
     */
    void setTradingDate(const AsterDate& tradingDate) noexcept;

    /**
     * @brief 获取结算编号。
     *
     * @return 结算编号。
     */
    int settlementId() const noexcept;

    /**
     * @brief 设置结算编号。
     *
     * @param settlementId 结算编号。
     */
    void setSettlementId(int settlementId) noexcept;

    /**
     * @brief 检查账户身份、业务类型、交易日和资金字段。余额和可用资金允许为零或负数。
     *
     * @return 标识有效、余额和可用资金有限且其余已填字段有效时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查账户是否仍处于默认状态，已填零金额与缺失金额分别处理。
     *
     * @return 所有字段均为默认值时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 检查是否存在当前保证金占用。
     *
     * @return 对应字段中至少一个是有限正数时为真。
     */
    bool hasMargin() const noexcept;

    /**
     * @brief 检查是否存在基础冻结金额。
     *
     * @return 对应字段中至少一个是有限正数时为真。
     */
    bool hasFrozen() const noexcept;

    /**
     * @brief 检查是否存在可用资金。
     *
     * @return 对应字段中至少一个是有限正数时为真。
     */
    bool hasAvailable() const noexcept;

    /**
     * @brief 计算平仓盈亏与持仓盈亏之和，不扣除手续费。
     *
     * @return 计算结果，必要字段缺失、无效或结果溢出时返回 NaN。
     */
    double totalProfit() const noexcept;

    /**
     * @brief 计算扣除手续费后的交易盈亏，不含出入金、利息和其他资金调整。
     *
     * @return 计算结果，必要字段缺失、无效或结果溢出时返回 NaN。
     */
    double netProfit() const noexcept;

    /**
     * @brief 计算入金减出金后的净额。
     *
     * @return 计算结果，必要字段缺失、无效或结果溢出时返回 NaN。
     */
    double netDeposit() const noexcept;

    /**
     * @brief 计算冻结保证金、冻结资金与冻结手续费之和，不另加特殊产品和换汇冻结。
     *
     * @return 计算结果，必要字段缺失、无效或结果溢出时返回 NaN。
     */
    double totalFrozen() const noexcept;

    /**
     * @brief 计算当前保证金占余额的比例，以小数表示，要求余额为正。
     *
     * @return 计算结果，必要字段缺失、无效或结果溢出时返回 NaN。
     */
    double marginRatio() const noexcept;

    /**
     * @brief 计算可用资金占余额的比例，以小数表示，要求余额为正。
     *
     * @return 计算结果，必要字段缺失、无效或结果溢出时返回 NaN。
     */
    double availableRatio() const noexcept;

    /**
     * @brief 将身份、交易日期和资金信息全部恢复为默认值。
     */
    void clear();

private:
    /**
     * @brief 检查持仓标识的格式。
     *
     * @param code 待检查的编码。
     *
     * @return 非空且不含 ASCII 空白和控制字符时为真。
     */
    static bool isValidCode(const std::string& code) noexcept;

    /**
     * @brief 检查可缺省的非负字段。
     *
     * @param value 待检查的字段。
     *
     * @return 值为 NaN 或有限非负数时为真。
     */
    static bool isNonNegativeOrMissing(double value) noexcept;

    /**
     * @brief 判断金额是否为有限正数。
     *
     * @param value 待判断的金额。
     *
     * @return 有限且大于零时为真。
     */
    static bool isPositive(double value) noexcept;

private:
    std::string m_brokerId;                              ///< 经纪公司代码
    std::string m_accountId;                             ///< 资金账号
    std::string m_currency;                              ///< 币种代码
    Aster::BusinessType m_businessType;                  ///< 业务类型

    double m_previousMortgage;                           ///< 上次质押金额
    double m_previousCredit;                             ///< 上次信用额度
    double m_previousDeposit;                            ///< 上次存款额
    double m_previousBalance;                            ///< 上次结算准备金
    double m_previousMargin;                             ///< 上次占用的保证金

    double m_balance;                                    ///< 期货结算准备金
    double m_available;                                  ///< 可用资金
    double m_withdrawQuota;                              ///< 可取资金
    double m_reserve;                                    ///< 基本准备金
    double m_reserveBalance;                             ///< 保底期货结算准备金
    double m_credit;                                     ///< 信用额度
    double m_mortgage;                                   ///< 质押金额

    double m_deposit;                                    ///< 入金金额
    double m_withdraw;                                   ///< 出金金额
    double m_interestBase;                               ///< 利息基数
    double m_interest;                                   ///< 利息收入
    double m_cashIn;                                     ///< 资金差额

    double m_margin;                                     ///< 当前保证金总额
    double m_exchangeMargin;                             ///< 交易所保证金
    double m_deliveryMargin;                             ///< 投资者交割保证金
    double m_exchangeDeliveryMargin;                     ///< 交易所交割保证金

    double m_frozenMargin;                               ///< 冻结的保证金
    double m_frozenCash;                                 ///< 冻结的资金
    double m_frozenCommission;                           ///< 冻结的手续费

    double m_commission;                                 ///< 手续费
    double m_closeProfit;                                ///< 平仓盈亏
    double m_positionProfit;                             ///< 持仓盈亏

    double m_previousFundMortgageIn;                     ///< 上次货币质入金额
    double m_previousFundMortgageOut;                    ///< 上次货币质出金额
    double m_fundMortgageIn;                             ///< 货币质入金额
    double m_fundMortgageOut;                            ///< 货币质出金额
    double m_fundMortgageAvailable;                      ///< 货币质押余额
    double m_mortgageableFund;                           ///< 可质押货币金额

    double m_specialProductMargin;                       ///< 特殊产品占用保证金
    double m_specialProductFrozenMargin;                 ///< 特殊产品冻结保证金
    double m_specialProductCommission;                   ///< 特殊产品手续费
    double m_specialProductFrozenCommission;             ///< 特殊产品冻结手续费
    double m_specialProductPositionProfit;               ///< 特殊产品持仓盈亏
    double m_specialProductCloseProfit;                  ///< 特殊产品平仓盈亏
    double m_specialProductPositionProfitByAlgorithm;    ///< 按算法计算的特殊产品持仓盈亏
    double m_specialProductExchangeMargin;               ///< 特殊产品交易所保证金

    double m_frozenSwap;                                 ///< 延时换汇冻结金额
    double m_remainingSwap;                              ///< 剩余换汇额度

    AsterDate m_tradingDate;                             ///< 交易日
    int m_settlementId;                                  ///< 结算编号
};
