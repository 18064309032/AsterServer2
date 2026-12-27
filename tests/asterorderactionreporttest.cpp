#include <iostream>

#include "asterorderactionreport.h"

/**
 * @brief 检查撤单或改单操作回报的字段读写、边界和副本独立性。
 *
 * @return 全部通过返回零，失败返回一。
 */
int main()
{
    AsterOrderActionReport item;
    if (!item.isEmpty() || item.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterOrderAction action;
    action.setExchangeCode("SHFE");
    action.setOrderSysId("  001");
    action.setActionFlag(Aster::ActionFlag::Delete);
    item.setAction(action);
    item.setRequestId(37);
    item.setOrderLocalId("  101");
    item.setActionLocalId("  102");
    item.setActionDate(AsterDate(2026, 12, 24));
    item.setActionTime(AsterTime(21, 1));
    item.setStatus(AsterOrderActionReport::Status::Rejected);
    item.setStatusMessage("撤单被拒绝");
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "完整回报被拒绝\n";
        return 1;
    }
    if (item.action().orderSysId() != "  001" || item.requestId() != 37 ||
        item.orderLocalId() != "  101" || item.actionLocalId() != "  102" ||
        item.actionDate() != AsterDate(2026, 12, 24) ||
        item.actionTime() != AsterTime(21, 1) ||
        item.status() != AsterOrderActionReport::Status::Rejected ||
        item.statusMessage() != "撤单被拒绝")
    {
        std::cerr << "字段回读错误\n";
        return 1;
    }
    const AsterOrderActionReport copy = item;
    item.setActionTime(AsterTime());
    if (item.isValid())
    {
        std::cerr << "仅提供日期校验错误\n";
        return 1;
    }
    item.setActionDate(AsterDate());
    if (!item.isValid())
    {
        std::cerr << "未提供操作时间戳校验错误\n";
        return 1;
    }
    item.setAction(AsterOrderAction());
    if (!item.isValid())
    {
        std::cerr << "拒绝回报仅有请求号校验错误\n";
        return 1;
    }
    item.setRequestId(0);
    if (item.isValid())
    {
        std::cerr << "缺少关联信息校验错误\n";
        return 1;
    }
    item.setAction(action);
    if (!item.isValid())
    {
        std::cerr << "通过原单关联校验错误\n";
        return 1;
    }
    item.setStatus(AsterOrderActionReport::Status::Unknown);
    if (item.isValid())
    {
        std::cerr << "未知操作状态校验错误\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty() || item.isValid() || !copy.isValid() || copy.action().orderSysId() != "  001")
    {
        std::cerr << "清空或副本独立性错误\n";
        return 1;
    }
    return 0;
}
