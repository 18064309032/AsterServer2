#include <iostream>

#include "astertime.h"

/**
 * @brief 检查独立毫秒分量的边界、无效时间及原有解析接口。
 *
 * @return 全部通过返回零，失败时输出原因并返回一。
 */
int main()
{
    if (AsterTime::fromString("00:00:00", 0) != AsterTime(0, 0) ||
        AsterTime::fromString("09:30:00", 5) != AsterTime(9, 30, 0, 5) ||
        AsterTime::fromString("23:59:59", 999) != AsterTime(23, 59, 59, 999))
    {
        std::cerr << "独立毫秒分量解析错误\n";
        return 1;
    }
    if (AsterTime::fromString("00:00:00", -1).isValid() ||
        AsterTime::fromString("23:59:59", 1000).isValid() ||
        AsterTime::fromString("09:30:00", 1500).isValid())
    {
        std::cerr << "越界毫秒不应发生进位或跨日折返\n";
        return 1;
    }
    if (AsterTime::fromString("", 0).isValid() ||
        AsterTime::fromString("24:00:00", 500).isValid() ||
        AsterTime::fromString("09:30", 500).isValid() ||
        AsterTime::fromString("09:30:00.123", 500).isValid())
    {
        std::cerr << "独立毫秒重载应拒绝无效时间或重复的小数秒\n";
        return 1;
    }
    if (AsterTime::fromString("09:30:00.500") != AsterTime::fromString("09:30:00", 500) ||
        AsterTime::fromString("09:30", "HH:mm") != AsterTime(9, 30))
    {
        std::cerr << "原有时间解析接口异常\n";
        return 1;
    }
    return 0;
}
