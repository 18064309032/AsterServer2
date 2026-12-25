#include <chrono>
#include <iostream>

#include "asterdatetimerange.h"

/**
 * @brief 验证日期时间区间的端点、实际时长、时区转换和区间关系。
 *
 * @return 全部通过返回零，失败时输出对应场景。
 */
int main()
{
    const AsterTimeZone zone(8 * 3600);
    const AsterDateTime start(AsterDate(2027, 1, 5), AsterTime(21, 0), zone);
    const AsterDateTime end(AsterDate(2027, 1, 6), AsterTime(2, 30), zone);
    const AsterDateTimeRange unset;
    AsterDateTimeRange night;
    night.setStart(start);
    if (!unset.isNull() || unset.isValid() || unset.isEmpty() || night.isNull() || night.isValid() ||
        night.contains(start) || !night.toString().empty() || night.durationMSecs() != 0)
    {
        std::cerr << "未设置或仅设置一个端点的区间状态错误\n";
        return 1;
    }
    night.setEnd(end);
    if (!night.isValid() || night.isEmpty() || night.start() != start || night.end() != end ||
        !night.contains(start) || !night.contains(end.addMSecs(-1)) || night.contains(end) ||
        night.contains(start.addMSecs(-1)) || night.contains(AsterDateTime()) ||
        night.durationSecs() != 19800 || night.duration() != std::chrono::minutes(330) ||
        night.toString() != "[2027-01-05 21:00:00.000 +08:00, 2027-01-06 02:30:00.000 +08:00)")
    {
        std::cerr << "跨午夜区间边界、时长或格式错误 " << night.toString() << '\n';
        return 2;
    }
    const AsterDateTimeRange reversed(end, start);
    const AsterDateTimeRange empty(start, start);
    if (reversed.isValid() || reversed.isEmpty() || reversed.contains(empty) || reversed.durationMSecs() != 0 ||
        !empty.isValid() || !empty.isEmpty() || empty.contains(start) || !night.contains(empty) ||
        empty.intersects(night) || empty.isAdjacentTo(night) || night.contains(unset))
    {
        std::cerr << "反向或零时长区间判断错误\n";
        return 3;
    }
    const AsterDateTimeRange utc(start.toUTC(), end.toUTC());
    const AsterDateTimeRange last(end.addMSecs(-1), end.toUTC());
    const AsterDateTimeRange next(end.toUTC(), end.addSecs(1));
    const AsterDateTimeRange overlap(end.addMSecs(-1), end.addMSecs(1));
    if (night != utc || !utc.contains(start) || !night.contains(utc) || !night.contains(last) ||
        last.durationMSecs() != 1 || last.durationSecs() != 0 || !night.intersects(last) ||
        night.intersects(next) || !night.isAdjacentTo(next) || !next.isAdjacentTo(night) ||
        !night.intersects(overlap) || !overlap.intersects(night) || night.contains(overlap) ||
        night.isAdjacentTo(overlap))
    {
        std::cerr << "跨时区比较或毫秒级区间关系错误\n";
        return 4;
    }
    const AsterDateTimeRange longRange(start, start.addDays(30));
    night.clear();
    if (!night.isNull() || night != unset || longRange.durationMSecs() != 2592000000LL)
    {
        std::cerr << "清空区间或长时间跨度计算错误\n";
        return 5;
    }
    return 0;
}
