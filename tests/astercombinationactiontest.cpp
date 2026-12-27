#include <iostream>

#include "astercombinationaction.h"

/**
 * @brief 验证组合申请回报的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterCombinationAction item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    AsterCombinationRequest request;
    request.setNativeInstrumentCode("MA705");
    request.setCombActionRef("42");
    request.setVolume(2);
    item.setRequest(request);
    request.clear();
    item.setBrokerId("B");
    item.setInvestorId("I");
    item.setTradingDate(AsterDate(2026, 6, 8));
    item.setStatus(AsterOrderActionReport::Status::Accepted);
    item.setSequence(3);
    if (!item.isValid() ||
        item.isEmpty() ||
        item.request().combActionRef() != "42" ||
        item.request().nativeInstrumentCode() != "MA705" ||
        item.brokerId() != "B" ||
        item.investorId() != "I" ||
        item.tradingDate() != AsterDate(2026, 6, 8) ||
        item.status() != AsterOrderActionReport::Status::Accepted ||
        item.sequence() != 3)
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterCombinationAction original = item;
    item.setSequence(-1);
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
    item = original;
    item.setStatus(AsterOrderActionReport::Status::Rejected);
    if (!item.isValid())
    {
        std::cerr << "拒绝回报不要求已分配系统编号\n";
        return 1;
    }
    return 0;
}
