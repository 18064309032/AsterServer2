#include <iostream>

#include "asterbrokertradingparams.h"

/**
 * @brief 验证经纪公司对投资者的交易参数的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterBrokerTradingParams item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    item.setBrokerId("B");
    item.setInvestorId("I");
    item.setMarginPriceType(AsterBrokerTradingParams::MarginPriceType::Last);
    item.setProfitAlgorithm(AsterBrokerTradingParams::ProfitAlgorithm::OnlyLoss);
    item.setCloseProfitPolicy(AsterBrokerTradingParams::CloseProfitPolicy::Include);
    if (!item.isValid() ||
        item.isEmpty() ||
        item.brokerId() != "B" ||
        item.investorId() != "I" ||
        item.marginPriceType() != AsterBrokerTradingParams::MarginPriceType::Last ||
        item.profitAlgorithm() != AsterBrokerTradingParams::ProfitAlgorithm::OnlyLoss ||
        item.closeProfitPolicy() != AsterBrokerTradingParams::CloseProfitPolicy::Include)
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterBrokerTradingParams original = item;
    item.setProfitAlgorithm(AsterBrokerTradingParams::ProfitAlgorithm::Unknown);
    if (item.isValid() ||
        !original.isValid())
    {
        std::cerr << "异常输入校验或副本隔离失败\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "重置后仍有数据\n";
        return 1;
    }
    return 0;
}
