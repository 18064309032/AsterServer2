#include <cmath>
#include <iostream>
#include <limits>

#include "asterpricelevel.h"

/**
 * @brief 检查盘口档位的空值、整体赋值、比较和异常输入。
 *
 * @return 通过返回零，失败时输出具体原因并返回一。
 */
int main()
{
    AsterPriceLevel level;
    if (!level.isEmpty() || level.isValid() || !std::isnan(level.price()) ||
        level.volume() != 0 || level != AsterPriceLevel())
    {
        std::cerr << "默认档位状态或空值比较错误\n";
        return 1;
    }

    level = AsterPriceLevel(2500.5, 100);
    const AsterPriceLevel copy = level;
    if (!level.isValid() || level.isEmpty() || level.price() != 2500.5 || level.volume() != 100 ||
        level != AsterPriceLevel(2500.5, 100) || level == AsterPriceLevel(2501.0, 100) ||
        level == AsterPriceLevel(2500.5, 101))
    {
        std::cerr << "档位整体赋值或比较错误\n";
        return 1;
    }

    level.clear();
    if (level != AsterPriceLevel() || !level.isEmpty() || level.isValid() || !copy.isValid())
    {
        std::cerr << "清空档位或副本独立性错误\n";
        return 1;
    }

    const double missing = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();
    const AsterPriceLevel invalid[] = {
        AsterPriceLevel(0.0, 1), AsterPriceLevel(-1.0, 1), AsterPriceLevel(infinity, 1),
        AsterPriceLevel(-infinity, 1), AsterPriceLevel(missing, 1),
        AsterPriceLevel(2500.0, 0), AsterPriceLevel(2500.0, -1), AsterPriceLevel(0.0, 0)
    };
    for (const AsterPriceLevel& item : invalid)
    {
        if (item.isValid() || item.isEmpty() || item == level || item != item)
        {
            std::cerr << "无效档位与空档位区分错误\n";
            return 1;
        }
    }
    if (AsterPriceLevel(missing, 0) != level || AsterPriceLevel(missing, 1) == AsterPriceLevel(missing, 2))
    {
        std::cerr << "缺失价格时的数量比较错误\n";
        return 1;
    }
    return 0;
}
