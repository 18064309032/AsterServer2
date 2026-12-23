#include <iostream>

#include "asterinvestor.h"

/**
 * @brief 检查字段往返、业务边界、异常输入及副本独立性。
 *
 * @return 通过返回零，失败时输出具体场景并返回一。
 */
int main()
{
    AsterInvestor item;
    if (!item.isEmpty() || item.isValid())
    {
        std::cerr << "初始状态错误\n";
        return 1;
    }
    item.setBrokerId("B1");
    item.setInvestorId("I1");
    item.setInvestorGroupId("G1");
    item.setName("测试投资者");
    item.setIdCardType(Aster::IdCardType::Passport);
    item.setIdCardNumber("TEST0001");
    item.setActive(true);
    item.setTelephone("TEST-TEL");
    item.setAddress("测试地址");
    item.setOpenDate(AsterDate(2026, 1, 5));
    item.setMobile("TEST-MOBILE");
    item.setCommissionModelId("C01");
    item.setMarginModelId("M01");
    item.setOrderFrequencyControlled(true);
    item.setOpenVolumeLimited(true);
    if (!item.isValid() || item.isEmpty() ||
        item.brokerId() != "B1" ||
        item.investorId() != "I1" ||
        item.investorGroupId() != "G1" ||
        item.name() != "测试投资者" ||
        item.idCardType() != Aster::IdCardType::Passport ||
        item.idCardNumber() != "TEST0001" ||
        item.isActive() != true ||
        item.telephone() != "TEST-TEL" ||
        item.address() != "测试地址" ||
        item.openDate() != AsterDate(2026, 1, 5) ||
        item.mobile() != "TEST-MOBILE" ||
        item.commissionModelId() != "C01" ||
        item.marginModelId() != "M01" ||
        item.isOrderFrequencyControlled() != true ||
        item.isOpenVolumeLimited() != true)
    {
        std::cerr << "字段读写错误\n";
        return 1;
    }
    const AsterInvestor original = item;
    item.setActive(false);
    item.setMobile("");
    item.setIdCardType(Aster::IdCardType::Unknown);
    item.setIdCardNumber("");
    item.setOpenDate(AsterDate());
    if (!item.isValid() || item.isActive())
    {
        std::cerr << "非活跃或缺省证件信息的投资者状态错误\n";
        return 1;
    }
    item = original;
    item.setBrokerId("  ");
    if (item.isValid())
    {
        std::cerr << "异常字段 BrokerId 未识别\n";
        return 1;
    }
    item = original;
    item.setIdCardType(static_cast<Aster::IdCardType>(-1));
    if (item.isValid())
    {
        std::cerr << "异常字段 IdCardType 未识别\n";
        return 1;
    }
    item = original;
    item.setInvestorId("");
    if (item.isValid())
    {
        std::cerr << "异常字段 InvestorId 未识别\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty() || item.isValid() || !original.isValid())
    {
        std::cerr << "清空或副本独立性错误\n";
        return 1;
    }
    return 0;
}
