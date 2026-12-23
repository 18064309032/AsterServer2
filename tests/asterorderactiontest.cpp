#include <iostream>
#include <limits>

#include "asterorderaction.h"

/**
 * @brief 检查字段往返、业务边界、异常输入及副本独立性。
 *
 * @return 通过返回零，失败时输出具体场景并返回一。
 */
int main()
{
    AsterOrderAction item;
    if (!item.isEmpty() || item.isValid())
    {
        std::cerr << "初始状态错误\n";
        return 1;
    }
    item.setBrokerId("B1");
    item.setInvestorId("I1");
    item.setUserId("U1");
    item.setInvestUnitId("unit");
    item.setExchangeCode("CZCE");
    item.setInstrumentCode("MA2705");
    item.setOrderRef("000001");
    item.setOrderSysId(" 0123");
    item.setFrontId(1);
    item.setSessionId(2);
    item.setRequestId(3);
    item.setOrderActionRef(12);
    item.setActionFlag(Aster::ActionFlag::Modify);
    item.setLimitPrice(2500.0);
    item.setVolumeChange(-1);
    item.setMemo("test");
    item.setMacAddress("00:00:00:00:00:00");
    item.setIpAddress("192.0.2.1");
    item.setSessionRequestSequence(5);
    if (!item.isValid() || item.isEmpty() ||
        item.brokerId() != "B1" ||
        item.investorId() != "I1" ||
        item.userId() != "U1" ||
        item.investUnitId() != "unit" ||
        item.exchangeCode() != "CZCE" ||
        item.instrumentCode() != "MA2705" ||
        item.orderRef() != "000001" ||
        item.orderSysId() != " 0123" ||
        item.frontId() != 1 ||
        item.sessionId() != 2 ||
        item.requestId() != 3 ||
        item.orderActionRef() != 12 ||
        item.actionFlag() != Aster::ActionFlag::Modify ||
        item.limitPrice() != 2500.0 ||
        item.volumeChange() != -1 ||
        item.memo() != "test" ||
        item.macAddress() != "00:00:00:00:00:00" ||
        item.ipAddress() != "192.0.2.1" ||
        item.sessionRequestSequence() != 5)
    {
        std::cerr << "字段读写错误\n";
        return 1;
    }
    const AsterOrderAction original = item;
    if (!item.isModify() || item.isCancel())
    {
        std::cerr << "操作类型错误\n";
        return 1;
    }
    item.setLimitPrice(std::numeric_limits<double>::quiet_NaN());
    item.setVolumeChange(0);
    if (item.isValid())
    {
        std::cerr << "无变更的改单应无效\n";
        return 1;
    }
    item.setActionFlag(Aster::ActionFlag::Delete);
    item.setOrderRef("");
    item.setSessionId(0);
    item.setFrontId(0);
    if (!item.isValid() || !item.isCancel() || item.isModify())
    {
        std::cerr << "交易所编号定位失败\n";
        return 1;
    }
    item.setOrderSysId("   ");
    if (item.isValid())
    {
        std::cerr << "未拦截缺失定位信息的撤单\n";
        return 1;
    }
    item.setOrderSysId("");
    item.setOrderRef("000003");
    item.setFrontId(1);
    item.setSessionId(2);
    if (!item.isValid())
    {
        std::cerr << "前置会话定位失败\n";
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
    item.setActionFlag(static_cast<Aster::ActionFlag>(-1));
    if (item.isValid())
    {
        std::cerr << "异常字段 ActionFlag 未识别\n";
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
