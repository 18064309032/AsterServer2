#include <iostream>
#include <string>

#include "asterexecorderrequest.h"

/**
 * @brief 验证期权执行宣告的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterExecOrderRequest initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterExecOrderRequest item("TEST01", 2, AsterExecOrderRequest::Type::Abandon);
    item.setOffsetFlag(Aster::OffsetFlag::Open);
    item.setHedgeFlag(Aster::HedgeFlag::Speculation);
    item.setPositionDirection(Aster::PositionDirection::Short);
    item.setCloseFlag(AsterExecOrderRequest::CloseFlag::NotToClose);
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "有效参数被拒绝\n";
        return 1;
    }
    if (item.nativeInstrumentCode() != "TEST01")
    {
        std::cerr << "CTP 原生合约代码读取错误\n";
        return 1;
    }
    if (item.volume() != 2)
    {
        std::cerr << "数量读取错误\n";
        return 1;
    }
    if (item.actionType() != AsterExecOrderRequest::Type::Abandon)
    {
        std::cerr << "执行类型读取错误\n";
        return 1;
    }
    item.setVolume(0);
    if (item.isValid())
    {
        std::cerr << "无效参数未被拒绝\n";
        return 1;
    }
    item.clear();
    if (!item.isEmpty())
    {
        std::cerr << "清空后仍有残留\n";
        return 1;
    }
    return 0;
}
