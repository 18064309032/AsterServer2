#include <iostream>
#include <string>

#include "astercombinationrequest.h"

/**
 * @brief 验证组合申请或拆分的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterCombinationRequest initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterCombinationRequest item("TEST01", 2, AsterCombinationRequest::Direction::Combine);
    item.setDirection(Aster::Direction::Sell);
    item.setHedgeFlag(Aster::HedgeFlag::Speculation);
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
    if (item.combDirection() != AsterCombinationRequest::Direction::Combine)
    {
        std::cerr << "组合指令方向读取错误\n";
        return 1;
    }
    item.setDirection(Aster::Direction::Unknown);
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
