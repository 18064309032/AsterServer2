#include <cstdint>
#include <iostream>
#include <limits>

#include "asterdatetime.h"

/**
 * @brief 检查无效分量、合法午夜、分步赋值及行情时间转换。
 *
 * @return 全部通过返回零，失败时输出原因并返回一。
 */
int main()
{
    const AsterDate date(2027, 1, 8);
    const AsterTime time(21, 0, 0, 500);
    const AsterTimeZone zone(8 * 3600);
    if (AsterDateTime(date, AsterTime()).isValid() || AsterDateTime(AsterDate(), time).isValid() ||
        !AsterDateTime(AsterDate(), AsterTime(), zone).isNull())
    {
        std::cerr << "无效日期或时间不应生成有效时间点\n";
        return 1;
    }
    AsterDateTime dateOnly(date, AsterTime::fromString("23:59:59", 1000), zone);
    AsterDateTime timeOnly(AsterDate(), time, zone);
    if (dateOnly.isValid() || dateOnly.isNull() || dateOnly.date() != date || dateOnly.time().isValid() ||
        timeOnly.isValid() || timeOnly.isNull() || timeOnly.date().isValid() || timeOnly.time() != time)
    {
        std::cerr << "日期或时间缺失时应保留另一分量\n";
        return 1;
    }
    dateOnly.swap(timeOnly);
    dateOnly.setDate(date);
    timeOnly.setTime(time);
    const AsterDateTime expected(date, time, zone);
    if (!expected.isValid() || dateOnly != expected || timeOnly != expected)
    {
        std::cerr << "交换后补齐日期或时间失败\n";
        return 1;
    }
    dateOnly.setTime(AsterTime());
    timeOnly.setDate(AsterDate());
    if (dateOnly.isValid() || timeOnly.isValid())
    {
        std::cerr << "清空任一分量后时间点应无效\n";
        return 1;
    }
    dateOnly.setMSecsSinceEpoch(0);
    dateOnly.setMSecsSinceEpoch((std::numeric_limits<std::int64_t>::min)());
    if (!dateOnly.isNull())
    {
        std::cerr << "设置时间戳后不应残留待配对的日期\n";
        return 1;
    }
    const AsterDateTime midnight(date, AsterTime::fromString("00:00:00", 0), zone);
    if (!midnight.isValid() || midnight.date() != date || midnight.time() != AsterTime(0, 0))
    {
        std::cerr << "有效午夜不应被当作无效时间\n";
        return 1;
    }
    return 0;
}
