#include <cmath>
#include <iostream>
#include <limits>

#include "asteraccount.h"

/**
 * @brief 检查账户回报字段、资金计算、缺失数据与异常输入。
 *
 * @return 全部通过返回零，失败时报告具体场景并返回一。
 */
int main()
{
    AsterAccount account;
    if (account.isValid() || !account.isEmpty() || account.hasMargin() || account.hasFrozen() ||
        account.hasAvailable() || !std::isnan(account.totalProfit()) || !std::isnan(account.netProfit()) ||
        !std::isnan(account.netDeposit()) || !std::isnan(account.totalFrozen()) ||
        !std::isnan(account.marginRatio()) || !std::isnan(account.availableRatio()))
    {
        std::cerr << "空账户或缺失数据计算错误\n";
        return 1;
    }
    account.setBrokerId("9999");
    account.setAccountId("000012");
    account.setCurrency("CNY");
    account.setBusinessType(Aster::BusinessType::Futures);
    account.setPreviousMortgage(4.5);
    account.setPreviousCredit(5.5);
    account.setPreviousDeposit(6.5);
    account.setPreviousBalance(7.5);
    account.setPreviousMargin(8.5);
    account.setBalance(100000.0);
    account.setAvailable(75000.0);
    account.setWithdrawQuota(11.5);
    account.setReserve(12.5);
    account.setReserveBalance(13.5);
    account.setCredit(14.5);
    account.setMortgage(15.5);
    account.setDeposit(5000.0);
    account.setWithdraw(2000.0);
    account.setInterestBase(18.5);
    account.setInterest(19.5);
    account.setCashIn(20.5);
    account.setMargin(25000.0);
    account.setExchangeMargin(22.5);
    account.setDeliveryMargin(23.5);
    account.setExchangeDeliveryMargin(24.5);
    account.setFrozenMargin(500.0);
    account.setFrozenCash(200.0);
    account.setFrozenCommission(10.0);
    account.setCommission(300.0);
    account.setCloseProfit(-1500.0);
    account.setPositionProfit(800.0);
    account.setPreviousFundMortgageIn(31.5);
    account.setPreviousFundMortgageOut(32.5);
    account.setFundMortgageIn(33.5);
    account.setFundMortgageOut(34.5);
    account.setFundMortgageAvailable(35.5);
    account.setMortgageableFund(36.5);
    account.setSpecialProductMargin(37.5);
    account.setSpecialProductFrozenMargin(38.5);
    account.setSpecialProductCommission(39.5);
    account.setSpecialProductFrozenCommission(40.5);
    account.setSpecialProductPositionProfit(41.5);
    account.setSpecialProductCloseProfit(42.5);
    account.setSpecialProductPositionProfitByAlgorithm(43.5);
    account.setSpecialProductExchangeMargin(44.5);
    account.setFrozenSwap(45.5);
    account.setRemainingSwap(46.5);
    account.setTradingDate(AsterDate(2027, 1, 5));
    account.setSettlementId(1);
    if (!account.isValid() || account.isEmpty() ||
        account.brokerId() != "9999" ||
        account.accountId() != "000012" ||
        account.currency() != "CNY" ||
        account.businessType() != Aster::BusinessType::Futures ||
        account.previousMortgage() != 4.5 ||
        account.previousCredit() != 5.5 ||
        account.previousDeposit() != 6.5 ||
        account.previousBalance() != 7.5 ||
        account.previousMargin() != 8.5 ||
        account.balance() != 100000.0 ||
        account.available() != 75000.0 ||
        account.withdrawQuota() != 11.5 ||
        account.reserve() != 12.5 ||
        account.reserveBalance() != 13.5 ||
        account.credit() != 14.5 ||
        account.mortgage() != 15.5 ||
        account.deposit() != 5000.0 ||
        account.withdraw() != 2000.0 ||
        account.interestBase() != 18.5 ||
        account.interest() != 19.5 ||
        account.cashIn() != 20.5 ||
        account.margin() != 25000.0 ||
        account.exchangeMargin() != 22.5 ||
        account.deliveryMargin() != 23.5 ||
        account.exchangeDeliveryMargin() != 24.5 ||
        account.frozenMargin() != 500.0 ||
        account.frozenCash() != 200.0 ||
        account.frozenCommission() != 10.0 ||
        account.commission() != 300.0 ||
        account.closeProfit() != -1500.0 ||
        account.positionProfit() != 800.0 ||
        account.previousFundMortgageIn() != 31.5 ||
        account.previousFundMortgageOut() != 32.5 ||
        account.fundMortgageIn() != 33.5 ||
        account.fundMortgageOut() != 34.5 ||
        account.fundMortgageAvailable() != 35.5 ||
        account.mortgageableFund() != 36.5 ||
        account.specialProductMargin() != 37.5 ||
        account.specialProductFrozenMargin() != 38.5 ||
        account.specialProductCommission() != 39.5 ||
        account.specialProductFrozenCommission() != 40.5 ||
        account.specialProductPositionProfit() != 41.5 ||
        account.specialProductCloseProfit() != 42.5 ||
        account.specialProductPositionProfitByAlgorithm() != 43.5 ||
        account.specialProductExchangeMargin() != 44.5 ||
        account.frozenSwap() != 45.5 ||
        account.remainingSwap() != 46.5 ||
        account.tradingDate() != AsterDate(2027, 1, 5) ||
        account.settlementId() != 1)
    {
        std::cerr << "账户回报字段读写错误\n";
        return 1;
    }
    const AsterAccount original = account;
    if (!account.hasMargin() || !account.hasFrozen() || !account.hasAvailable() ||
        account.totalProfit() != -700.0 || account.netProfit() != -1000.0 ||
        account.netDeposit() != 3000.0 || account.totalFrozen() != 710.0 ||
        account.marginRatio() != 0.25 || account.availableRatio() != 0.75)
    {
        std::cerr << "账户金额合计或比例错误\n";
        return 1;
    }
    account.setAvailable(-5000.0);
    account.setWithdraw(6000.0);
    if (!account.isValid() || account.hasAvailable() || account.availableRatio() != -0.05 ||
        account.netDeposit() != -1000.0)
    {
        std::cerr << "负可用资金或净出金处理错误\n";
        return 1;
    }
    for (const double balance : {0.0, -100.0})
    {
        account.setBalance(balance);
        if (!account.isValid() || !std::isnan(account.marginRatio()) || !std::isnan(account.availableRatio()))
        {
            std::cerr << "非正余额的账户状态或比例错误\n";
            return 1;
        }
    }
    account.setFrozenMargin(0.0);
    account.setFrozenCash(0.0);
    account.setFrozenCommission(0.0);
    if (account.hasFrozen() || account.totalFrozen() != 0.0)
    {
        std::cerr << "特殊产品或换汇冻结被重复计入\n";
        return 1;
    }
    const double missing = std::numeric_limits<double>::quiet_NaN();
    account.setFrozenMargin(missing);
    account.setFrozenCash(5.0);
    account.setCommission(missing);
    if (!account.hasFrozen() || !std::isnan(account.totalFrozen()) || !std::isnan(account.netProfit()) ||
        account.totalProfit() != -700.0)
    {
        std::cerr << "部分缺失的金额不应按零处理\n";
        return 1;
    }
    account.clear();
    account.setBrokerId("9999");
    account.setAccountId("000012");
    account.setCurrency("CNY");
    account.setBusinessType(Aster::BusinessType::Stock);
    account.setTradingDate(AsterDate(2027, 1, 5));
    account.setBalance(0.0);
    account.setAvailable(0.0);
    if (!account.isValid() || account.isEmpty() || account.hasAvailable() || account.hasMargin())
    {
        std::cerr << "零资金账户或可缺省字段处理错误\n";
        return 1;
    }
    account = original;
    account.setBrokerId("");
    if (account.isValid())
    {
        std::cerr << "异常字段 BrokerId 未识别\n";
        return 1;
    }
    account = original;
    account.setAccountId(std::string("A\0B", 3));
    if (account.isValid())
    {
        std::cerr << "异常字段 AccountId 未识别\n";
        return 1;
    }
    account = original;
    account.setCurrency("C NY");
    if (account.isValid())
    {
        std::cerr << "异常字段 Currency 未识别\n";
        return 1;
    }
    account = original;
    account.setBusinessType(static_cast<Aster::BusinessType>(-1));
    if (account.isValid())
    {
        std::cerr << "异常字段 BusinessType 未识别\n";
        return 1;
    }
    account = original;
    account.setBusinessType(Aster::BusinessType::Unknown);
    if (account.isValid())
    {
        std::cerr << "异常字段 BusinessType 未识别\n";
        return 1;
    }
    account = original;
    account.setTradingDate(AsterDate());
    if (account.isValid())
    {
        std::cerr << "异常字段 TradingDate 未识别\n";
        return 1;
    }
    account = original;
    account.setBalance(missing);
    if (account.isValid())
    {
        std::cerr << "异常字段 Balance 未识别\n";
        return 1;
    }
    account = original;
    account.setAvailable(missing);
    if (account.isValid())
    {
        std::cerr << "异常字段 Available 未识别\n";
        return 1;
    }
    account = original;
    account.setMargin(-1.0);
    if (account.isValid())
    {
        std::cerr << "异常字段 Margin 未识别\n";
        return 1;
    }
    account = original;
    account.setFrozenCash(-1.0);
    if (account.isValid())
    {
        std::cerr << "异常字段 FrozenCash 未识别\n";
        return 1;
    }
    account = original;
    account.setSpecialProductCloseProfit(std::numeric_limits<double>::infinity());
    if (account.isValid())
    {
        std::cerr << "异常字段 SpecialProductCloseProfit 未识别\n";
        return 1;
    }
    account = original;
    account.setPositionProfit(std::numeric_limits<double>::max());
    account.setCloseProfit(std::numeric_limits<double>::max());
    if (!std::isnan(account.totalProfit()) || !std::isnan(account.netProfit()))
    {
        std::cerr << "盈亏计算溢出未识别\n";
        return 1;
    }
    account.clear();
    if (!account.isEmpty() || account.isValid() || !account.accountId().empty() ||
        !std::isnan(account.balance()) || account.businessType() != Aster::BusinessType::Unknown ||
        !original.isValid() || original.accountId() != "000012")
    {
        std::cerr << "清空账户或副本独立性错误\n";
        return 1;
    }
    return 0;
}
