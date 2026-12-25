#include <iostream>
#include <string>

#include "asterfrontinfo.h"

/**
 * @brief 验证前置连接信息的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterFrontInfo initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterFrontInfo item(AsterCtpAddress("tcp://localhost:9000"), 3, 10);
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "有效参数被拒绝\n";
        return 1;
    }
    if (item.address() != AsterCtpAddress("tcp://localhost:9000"))
    {
        std::cerr << "前置地址读取错误\n";
        return 1;
    }
    if (item.queryFrequency() != 3)
    {
        std::cerr << "查询频率读取错误\n";
        return 1;
    }
    if (item.ftdPackageFrequency() != 10)
    {
        std::cerr << "FTD频率读取错误\n";
        return 1;
    }
    item.setQueryFrequency(-1);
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
