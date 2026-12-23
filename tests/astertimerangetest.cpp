#include <array>
#include <cstdint>
#include <iostream>

#include "astertimerange.h"

/**
 * @brief 用每小时一位的集合独立验证所有整点端点组合。
 *
 * @return 全部通过返回零，首次失败时输出位置并返回非零值。
 */
int main()
{
    const AsterTimeRange unset;
    AsterTimeRange night;
    night.setStart(AsterTime(21, 0));
    if (!unset.isNull() || unset.isValid() || unset.isEmpty() || night.isNull() || night.isValid() ||
        night.contains(AsterTime(22, 0)) || !night.toString().empty() || night.durationMSecs() != 0)
    {
        std::cerr << "未设置或仅设置起点的区间状态错误\n";
        return 1;
    }
    night.setEnd(AsterTime(2, 30));
    const AsterTimeRange empty(night.start(), night.start());
    if (!night.crossesMidnight() || !night.contains(night.start()) || !night.contains(AsterTime(0, 0)) ||
        night.contains(night.end()) || night.contains(AsterTime()) || night.contains(unset) ||
        night.duration() != std::chrono::minutes(330) || night.durationSecs() != 19800 ||
        !empty.isValid() || !empty.isEmpty() || empty.isNull() || !night.contains(empty) ||
        empty.intersects(night) || unset.isAdjacentTo(night))
    {
        std::cerr << "夜盘或空区间判断错误\n";
        return 1;
    }
    const AsterTimeRange tick(AsterTime(23, 59, 59, 999), AsterTime(0, 0));
    if (tick.durationMSecs() != 1 || tick.durationSecs() != 0 || !tick.contains(tick.start()) ||
        tick.contains(tick.end()) || !night.contains(tick) || tick.toString("HH:mm:ss.zzz") != "23:59:59.999-00:00:00.000")
    {
        std::cerr << "午夜毫秒边界错误\n";
        return 1;
    }
    if (night.toString() != "21:00:00-02:30:00" || AsterTimeRange::fromString(night.toString()) != night ||
        AsterTimeRange::fromString(tick.toString("HH:mm:ss.zzz"), "HH:mm:ss.zzz") != tick ||
        AsterTimeRange::fromString("21:00-02:30", "HH:mm") != night ||
        AsterTimeRange::fromString("21-00-02-30", "HH-mm") != night ||
        AsterTimeRange::fromString("9:00 PM-2:30 AM", "h:mm AP") != night ||
        !AsterTimeRange::fromString("24:00-01:00", "HH:mm").isNull() ||
        !AsterTimeRange::fromString("09:00:00-").isNull() ||
        !AsterTimeRange::fromString("09:00:00").isNull() ||
        !AsterTimeRange::fromString("09:00:00-10:00:00-11:00:00").isNull())
    {
        std::cerr << "格式化或解析错误\n";
        return 1;
    }

    std::array<AsterTimeRange, 24 * 24> ranges;
    std::array<std::uint32_t, 24 * 24> masks{};
    for (int start = 0; start < 24; ++start)
    {
        for (int end = 0; end < 24; ++end)
        {
            const std::size_t index = start * 24 + end;
            ranges[index] = AsterTimeRange(AsterTime(start, 0), AsterTime(end, 0));
            int hours = 0;
            for (int hour = start; hour != end; hour = (hour + 1) % 24)
            {
                masks[index] |= 1u << hour;
                ++hours;
            }
            if (ranges[index].durationSecs() != hours * 3600)
            {
                std::cerr << "持续时间错误 " << index << '\n';
                return 1;
            }
            for (int hour = 0; hour < 24; ++hour)
            {
                const bool inside = (masks[index] & (1u << hour)) != 0;
                if (ranges[index].contains(AsterTime(hour, 0)) != inside ||
                    ranges[index].contains(AsterTime(hour, 59, 59, 999)) != inside)
                {
                    std::cerr << "时刻归属错误 " << index << ' ' << hour << '\n';
                    return 1;
                }
            }
        }
    }
    for (std::size_t i = 0; i < ranges.size(); ++i)
    {
        const std::uint32_t neighbors = ((masks[i] << 1) | (masks[i] >> 23)) |
                                        ((masks[i] >> 1) | (masks[i] << 23));
        for (std::size_t j = 0; j < ranges.size(); ++j)
        {
            const bool overlap = (masks[i] & masks[j]) != 0;
            const bool adjacent = !overlap && (neighbors & masks[j]) != 0;
            const bool covered = (masks[i] & masks[j]) == masks[j];
            if (ranges[i].intersects(ranges[j]) != overlap || ranges[i].contains(ranges[j]) != covered ||
                ranges[i].isAdjacentTo(ranges[j]) != adjacent)
            {
                std::cerr << "区间关系错误 " << i << ' ' << j << '\n';
                return 1;
            }
        }
    }
    return 0;
}
