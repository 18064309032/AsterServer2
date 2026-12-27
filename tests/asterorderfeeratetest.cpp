#include <iostream>

#include "asterorderfeerate.h"

/**
 * @brief 验证报单与撤单费用的值语义和边界条件。
 *
 * @return 全部通过返回零，否则返回一。
 */
int main()
{
    AsterOrderFeeRate item;
    if (!item.isEmpty() ||
        item.isValid())
    {
        std::cerr << "默认记录状态错误\n";
        return 1;
    }
    item.setBrokerId("B");
    item.setNativeInstrumentCode("MA705");
    item.setHedgeFlag(Aster::HedgeFlag::Speculation);
    item.setInvestorRange(Aster::InvestorRange::All);
    item.setOrderByVolume(0.0);
    item.setCancelByVolume(0.1);
    item.setOrderByTrade(1.0);
    item.setCancelByTrade(2.0);
    if (!item.isValid() ||
        item.isEmpty() ||
        item.brokerId() != "B" ||
        item.nativeInstrumentCode() != "MA705" ||
        item.hedgeFlag() != Aster::HedgeFlag::Speculation ||
        item.investorRange() != Aster::InvestorRange::All ||
        item.orderByVolume() != 0.0 ||
        item.cancelByVolume() != 0.1 ||
        item.orderByTrade() != 1.0 ||
        item.cancelByTrade() != 2.0)
    {
        std::cerr << "业务字段或值复制错误\n";
        return 1;
    }
    const AsterOrderFeeRate original = item;
    item.setCancelByTrade(-1.0);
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
    item.setInvestorRange(Aster::InvestorRange::Single);
    if (item.isValid())
    {
        std::cerr << "单一投资者缺少编号\n";
        return 1;
    }
    item.setInvestorId("I");
    if (!item.isValid())
    {
        std::cerr << "无法保存单一投资者费用\n";
        return 1;
    }
    return 0;
}
