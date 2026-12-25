#include <iostream>
#include <string>

#include "asterusersysteminfo.h"

/**
 * @brief 验证终端采集与注册信息的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterUserSystemInfo initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterUserSystemInfo item("9999", "test", std::vector<std::uint8_t>{1, 0, 2});
    if (item.isEmpty() || !item.isValid())
    {
        std::cerr << "有效参数被拒绝\n";
        return 1;
    }
    if (item.brokerId() != "9999")
    {
        std::cerr << "经纪公司代码读取错误\n";
        return 1;
    }
    if (item.userId() != "test")
    {
        std::cerr << "用户代码读取错误\n";
        return 1;
    }
    if (item.clientSystemInfo().size() != 3 || item.clientSystemInfo()[1] != 0)
    {
        std::cerr << "终端二进制数据丢失\n";
        return 1;
    }
    item.setClientSystemInfo(std::vector<std::uint8_t>(274, 1));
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
