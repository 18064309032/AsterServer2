#include <iostream>
#include <string>
#include <type_traits>

#include "asterloginrequest.h"

static_assert(!std::is_copy_constructible_v<AsterLoginRequest> && !std::is_move_constructible_v<AsterLoginRequest>);

/**
 * @brief 验证交易登录请求，验证码由调用方另外提交的初始化、字段组合与边界。
 *
 * @return 通过返回零，失败返回一。
 */
int main()
{
    AsterLoginRequest initial;
    if (!initial.isEmpty() || initial.isValid())
    {
        std::cerr << "默认状态错误\n";
        return 1;
    }
    AsterLoginRequest item("9999", "test", "test");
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
    if (item.password() != "test")
    {
        std::cerr << "密码读取错误\n";
        return 1;
    }
    item.setPassword(std::string(41, 'x'));
    if (item.isValid())
    {
        std::cerr << "无效参数未被拒绝\n";
        return 1;
    }
    item.setPassword(std::string(40, 'a'));
    if (!item.isValid())
    {
        std::cerr << "口令长度边界错误\n";
        return 1;
    }
    item.setPassword(std::string("x\0y", 3));
    if (item.isValid())
    {
        std::cerr << "未拒绝内嵌空字符\n";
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
