#include <chrono>
#include <iostream>
#include <vector>

#include "astertradinghours.h"

/**
 * @brief 验证常规交易时间、跨午夜归属和构造约束。
 *
 * @return 成功返回零，失败时打印对应场景并返回非零值。
 */
int main()
{
    const AsterTimeRange morning(AsterTime(9, 0), AsterTime(10, 15));
    const AsterTimeRange lateMorning(AsterTime(10, 30), AsterTime(11, 30));
    const AsterTimeRange afternoon(AsterTime(13, 30), AsterTime(15, 0));
    const AsterTimeRange overnight(AsterTime(21, 0), AsterTime(2, 30));
    const std::vector<AsterTimeRange> day{morning, lateMorning, afternoon};
    const AsterTradingHours hours(day, std::vector<AsterTimeRange>{overnight});
    const AsterTradingHours dayOnly(day);
    if (!hours.isValid() || hours.isEmpty() || !hours.hasNightSession() || hours.day() != day ||
        hours.night() != std::vector<AsterTimeRange>{overnight} || !dayOnly.isValid() ||
        dayOnly.hasNightSession() || dayOnly.nightDuration().count() != 0 || dayOnly.contains(AsterTime(0, 0)))
    {
        std::cerr << "日夜盘分组错误\n";
        return 1;
    }
    if (hours.dayDuration() != std::chrono::minutes(225) || hours.nightDuration() != std::chrono::minutes(330) ||
        hours.duration() != std::chrono::minutes(555) || dayOnly.duration() != hours.dayDuration())
    {
        std::cerr << "交易时长错误\n";
        return 1;
    }

    const AsterTimeZone zone(8 * 3600);
    const AsterDate friday(2026, 1, 9);
    const AsterDate saturday(2026, 1, 10);
    const AsterDate monday(2026, 1, 12);
    const AsterTradingDay tradingDay(monday, friday);
    const std::vector<AsterDateTimeRange> actual = hours.sessions(tradingDay, zone);
    if (actual.size() != 4 || actual.front().start() != AsterDateTime(friday, overnight.start(), zone) ||
        actual.front().end() != AsterDateTime(saturday, overnight.end(), zone) ||
        actual[1].start() != AsterDateTime(monday, morning.start(), zone) ||
        actual.back().end() != AsterDateTime(monday, afternoon.end(), zone))
    {
        std::cerr << "周末跨午夜夜盘日期错误\n";
        return 1;
    }

    const AsterTradingHours unorderedHours({afternoon, morning, lateMorning},
                                  {AsterTimeRange(AsterTime(0, 30), AsterTime(2, 30)),
                                   AsterTimeRange(AsterTime(21, 0), AsterTime(23, 0))});
    const std::vector<AsterDateTimeRange> sorted = unorderedHours.sessions(tradingDay, zone);
    if (unorderedHours.dayStart() != morning.start() || sorted.size() != 5 ||
        sorted[0].start() != AsterDateTime(friday, AsterTime(21, 0), zone) ||
        sorted[1].start() != AsterDateTime(saturday, AsterTime(0, 30), zone) ||
        unorderedHours.sessions(AsterTradingDay(monday), zone) != dayOnly.sessions(tradingDay, zone) ||
        dayOnly.sessions(tradingDay, zone) != std::vector<AsterDateTimeRange>(actual.begin() + 1, actual.end()))
    {
        std::cerr << "分段夜盘、日盘排序或无夜盘交易日错误\n";
        return 1;
    }
    if (AsterTradingHours().dayStart().isValid() || !AsterTradingHours().sessions(tradingDay, zone).empty() ||
        !hours.sessions(AsterTradingDay(), zone).empty() || !hours.sessions(tradingDay, AsterTimeZone()).empty())
    {
        std::cerr << "无效交易时段或参数处理错误\n";
        return 1;
    }

    // 按独立的分钟索引核对每分钟首尾，覆盖各端点、午休和午夜。
    for (int minute = 0; minute < 1440; ++minute)
    {
        const bool expectedDay = (minute >= 540 && minute < 615) || (minute >= 630 && minute < 690) ||
                                 (minute >= 810 && minute < 900);
        const bool expectedNight = minute >= 1260 || minute < 150;
        for (const int offset : {0, 59999})
        {
            const AsterTime time = AsterTime::fromMSecsSinceStartOfDay(minute * 60000 + offset);
            if (hours.isDaySession(time) != expectedDay || hours.isNightSession(time) != expectedNight ||
                hours.contains(time) != (expectedDay || expectedNight))
            {
                std::cerr << "时刻归属错误 " << time.toString("HH:mm:ss.zzz") << '\n';
                return 1;
            }
        }
    }
    if (hours.contains(AsterTime()) || hours.isDaySession(AsterTime()) || hours.isNightSession(AsterTime()) ||
        hours != AsterTradingHours(day, std::vector<AsterTimeRange>{overnight}) || hours == dayOnly ||
        hours == AsterTradingHours(std::vector<AsterTimeRange>{afternoon, lateMorning, morning},
                                   std::vector<AsterTimeRange>{overnight}))
    {
        std::cerr << "无效时刻或相等比较错误\n";
        return 1;
    }

    const AsterTimeRange first(AsterTime(21, 0), AsterTime(0, 0));
    const AsterTimeRange second(AsterTime(0, 0), AsterTime(2, 30));
    const AsterTradingHours split(day, std::vector<AsterTimeRange>{first, second});
    const AsterTradingHours adjacent(std::vector<AsterTimeRange>{morning, AsterTimeRange(AsterTime(10, 15), AsterTime(11, 0))},
                                     std::vector<AsterTimeRange>{AsterTimeRange(AsterTime(11, 0), AsterTime(11, 30))});
    if (!split.isValid() || split.duration() != hours.duration() || !split.isNightSession(AsterTime(0, 0)) ||
        !adjacent.isValid() || adjacent.isDaySession(AsterTime(11, 0)) || !adjacent.isNightSession(AsterTime(11, 0)))
    {
        std::cerr << "相邻区间边界错误\n";
        return 1;
    }
    const AsterTradingHours tiny(std::vector<AsterTimeRange>{AsterTimeRange(AsterTime(9, 0), AsterTime(9, 0, 0, 1))},
                                 std::vector<AsterTimeRange>{AsterTimeRange(AsterTime(23, 59, 59, 999), AsterTime(0, 0))});
    if (tiny.duration() != std::chrono::milliseconds(2) || tiny.contains(AsterTime(0, 0)))
    {
        std::cerr << "毫秒精度错误\n";
        return 1;
    }

    const AsterTimeRange empty(AsterTime(9, 0), AsterTime(9, 0));
    const AsterTimeRange partial(AsterTime(9, 0), AsterTime());
    const std::vector<AsterTradingHours> invalid{
        AsterTradingHours(),
        AsterTradingHours(std::vector<AsterTimeRange>{}, std::vector<AsterTimeRange>{overnight}),
        AsterTradingHours(std::vector<AsterTimeRange>{partial}),
        AsterTradingHours(day, std::vector<AsterTimeRange>{partial}),
        AsterTradingHours(std::vector<AsterTimeRange>{empty}),
        AsterTradingHours(day, std::vector<AsterTimeRange>{empty}),
        AsterTradingHours(std::vector<AsterTimeRange>{morning, afternoon, morning}),
        AsterTradingHours(std::vector<AsterTimeRange>{morning, AsterTimeRange(AsterTime(10, 14, 59, 999), AsterTime(11, 0))}),
        AsterTradingHours(day, std::vector<AsterTimeRange>{overnight, second}),
        AsterTradingHours(day, std::vector<AsterTimeRange>{AsterTimeRange(AsterTime(21, 0), AsterTime(9, 0, 0, 1))}),
        AsterTradingHours(day, std::vector<AsterTimeRange>{morning})
    };
    for (const AsterTradingHours& rejected : invalid)
    {
        if (rejected.isValid() || !rejected.isEmpty() || rejected.hasNightSession() ||
            rejected.duration().count() != 0 || rejected.contains(AsterTime(9, 0)))
        {
            std::cerr << "非法安排未完整拒绝\n";
            return 1;
        }
    }
    return 0;
}
