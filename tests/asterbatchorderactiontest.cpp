#include <iostream>
#include <string>

#include "asterbatchorderaction.h"

/**
 * @brief 验证交易所范围内的批量撤单的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterBatchOrderAction initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterBatchOrderAction item("EX", 2, 55);
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "有效参数被拒绝\n";
        return 1;
    }
    if (item.exchangeCode() != "EX")
    {
        std::cerr << "交易所代码读取错误\n";
        return 1;
    }
    if (item.frontId() != 2)
    {
        std::cerr << "前置编号读取错误\n";
        return 1;
    }
    if (item.sessionId() != 55)
    {
        std::cerr << "会话编号读取错误\n";
        return 1;
    }
    item.setExchangeCode("");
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
