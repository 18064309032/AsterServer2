#include <iostream>
#include <string>

#include "asteroptionselfcloseaction.h"

/**
 * @brief 验证期权自对冲撤销的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterOptionSelfCloseAction initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterOptionSelfCloseAction item("TEST01", "EX", "S01");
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
    if (item.exchangeCode() != "EX")
    {
        std::cerr << "交易所代码读取错误\n";
        return 1;
    }
    if (item.optionSelfCloseSysId() != "S01")
    {
        std::cerr << "期权自对冲操作编号读取错误\n";
        return 1;
    }
    item.setOptionSelfCloseSysId("");
    if (item.isValid())
    {
        std::cerr << "缺少定位字段仍然通过\n";
        return 1;
    }
    item.setFrontId(1);
    item.setSessionId(2);
    item.setOptionSelfCloseRef("33");
    if (!item.isValid() || !item.hasSessionTarget())
    {
        std::cerr << "会话定位失败\n";
        return 1;
    }
    item.setSessionId(0);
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
