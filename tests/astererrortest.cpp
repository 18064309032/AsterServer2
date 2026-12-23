#include <iostream>
#include <string>

#include "astererror.h"

/**
 * @brief 验证成功状态、错误描述、按码比较及清除操作。
 *
 * @return 通过返回零，失败时输出原因并返回一。
 */
int main()
{
    AsterError error;
    if (error || error.hasError() || error.code() != 0 || !error.message().empty() || !error.toString().empty())
    {
        std::cerr << "默认构造应表示成功\n";
        return 1;
    }

    const AsterError success(0, "请求成功");
    if (success || success != error || !success.message().empty() || !success.toString().empty())
    {
        std::cerr << "零错误码应忽略描述\n";
        return 1;
    }

    std::string message("行情尚未登录");
    error = AsterError(-3, message);
    message.clear();
    if (!error || !error.hasError() || error.code() != -3 || error.message() != "行情尚未登录" ||
        error.toString() != "[-3] 行情尚未登录")
    {
        std::cerr << "错误码或 UTF-8 描述保存异常\n";
        return 1;
    }

    const AsterError other(3, "");
    if (!other || other.toString() != "[3]" || error == other || error != AsterError(-3, "不同描述"))
    {
        std::cerr << "空描述处理或按错误码比较异常\n";
        return 1;
    }

    const AsterError copy = error;
    error.clear();
    if (error || error != success || !error.message().empty() || copy.toString() != "[-3] 行情尚未登录")
    {
        std::cerr << "清除错误或副本独立性异常\n";
        return 1;
    }
    return 0;
}
