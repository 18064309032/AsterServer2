#include <climits>
#include <iostream>
#include <vector>

#include "astertradingcalendar.h"

/**
 * @brief 使用合成日历验证边界、夜盘归属、区间及日期运算。
 *
 * @return 全部通过返回零，失败时输出场景并返回非零值。
 */
int main()
{
    const AsterDate friday(2026, 12, 25);
    const AsterDate start = friday.addDays(1);
    const AsterDate monday = friday.addDays(3);
    const AsterDate tuesday = monday.addDays(1);
    const AsterDate thursday = monday.addDays(3);
    const AsterDate end(2027, 1, 3);
    const AsterTradingDay first(monday, friday);
    const AsterTradingDay second(tuesday, monday);
    const AsterTradingDay third(thursday);
    const std::vector<AsterTradingDay> ordered{first, second, third};
    const AsterTradingCalendar calendar(start, end, std::vector<AsterTradingDay>{third, first, second});
    if (!calendar.isValid() || calendar.isEmpty() || calendar.startDate() != start || calendar.endDate() != end ||
        calendar.tradingDays() != ordered || calendar != AsterTradingCalendar(start, end, ordered) ||
        calendar == AsterTradingCalendar(start, end.addDays(1), ordered))
    {
        std::cerr << "日历范围、排序或比较错误\n";
        return 1;
    }
    if (!calendar.isClosedDay(start) || !calendar.isClosedDay(end) || calendar.isClosedDay(friday) ||
        calendar.contains(friday) || calendar.isTradingDay(friday) || calendar.isClosedDay(AsterDate()) ||
        calendar.isClosedDay(end.addDays(1)) || calendar.isClosedDay(monday) || !calendar.isTradingDay(monday))
    {
        std::cerr << "休市和范围外日期未正确区分\n";
        return 1;
    }
    if (!calendar.hasNightSession(monday) || calendar.nightDate(monday) != friday ||
        calendar.tradingDayForNight(friday) != monday || calendar.tradingDayForNight(monday) != tuesday ||
        calendar.tradingDayForNight(tuesday).isValid() || calendar.tradingDayForNight(AsterDate()).isValid() ||
        calendar.hasNightSession(thursday) || calendar.nightDate(thursday).isValid() ||
        calendar.tradingDay(start).isValid() || calendar.tradingDay(tuesday) != second)
    {
        std::cerr << "夜盘正反向映射或取消夜盘错误\n";
        return 1;
    }
    if (calendar.previousTradingDay(end) != thursday || calendar.nextTradingDay(start) != monday ||
        calendar.previousTradingDay(monday).isValid() || calendar.nextTradingDay(thursday).isValid() ||
        calendar.nextTradingDay(friday).isValid() || calendar.addTradingDays(end, INT_MIN).isValid() ||
        calendar.addTradingDays(start, INT_MAX).isValid() || calendar.addTradingDays(friday, 0).isValid())
    {
        std::cerr << "前后交易日或越界处理错误\n";
        return 1;
    }
    if (!calendar.tradingDays(friday, end).empty() || !calendar.tradingDays(start, end.addDays(1)).empty() ||
        !calendar.tradingDays(end, start).empty() || calendar.tradingDaysTo(friday, end) != 0)
    {
        std::cerr << "非法查询区间处理错误\n";
        return 1;
    }

    // 使用逐日扫描作为二分查找的独立对照。
    for (AsterDate from = start; from <= end; from = from.addDays(1))
    {
        for (int step = -4; step <= 4; ++step)
        {
            AsterDate expected = from;
            int remaining = step;
            while (remaining != 0)
            {
                const int direction = remaining > 0 ? 1 : -1;
                expected = expected.addDays(direction);
                if (expected < start || expected > end)
                {
                    expected = AsterDate();
                    break;
                }
                if (expected == monday || expected == tuesday || expected == thursday)
                {
                    remaining -= direction;
                }
            }
            if (calendar.addTradingDays(from, step) != expected)
            {
                std::cerr << "交易日平移错误 " << from.toString() << ' ' << step << '\n';
                return 1;
            }
        }
        for (AsterDate to = from; to <= end; to = to.addDays(1))
        {
            std::vector<AsterTradingDay> expected;
            int count = 0;
            for (const AsterTradingDay& day : ordered)
            {
                if (day.date() >= from && day.date() <= to)
                {
                    expected.push_back(day);
                    if (day.date() > from)
                    {
                        ++count;
                    }
                }
            }
            if (calendar.tradingDays(from, to) != expected || calendar.tradingDaysTo(from, to) != count ||
                calendar.tradingDaysTo(to, from) != -count)
            {
                std::cerr << "区间查询或差值错误\n";
                return 1;
            }
        }
    }
    const AsterTradingCalendar closed(start, end, std::vector<AsterTradingDay>{});
    const AsterTradingCalendar single(monday, monday, std::vector<AsterTradingDay>{first});
    if (!closed.isValid() || !closed.isEmpty() || !closed.isClosedDay(start) || closed.nextTradingDay(start).isValid() ||
        !single.isValid() || single.tradingDays(monday, monday).size() != 1)
    {
        std::cerr << "空日历或单日日历错误\n";
        return 1;
    }
    const std::vector<AsterTradingCalendar> invalid{
        AsterTradingCalendar(),
        AsterTradingCalendar(AsterDate(), end, std::vector<AsterTradingDay>{}),
        AsterTradingCalendar(start, AsterDate(), std::vector<AsterTradingDay>{}),
        AsterTradingCalendar(end, start, std::vector<AsterTradingDay>{}),
        AsterTradingCalendar(start, end, std::vector<AsterTradingDay>{first, AsterTradingDay()}),
        AsterTradingCalendar(start, end, std::vector<AsterTradingDay>{first, second, AsterTradingDay(monday)}),
        AsterTradingCalendar(start, end, std::vector<AsterTradingDay>{first, AsterTradingDay(tuesday, friday)}),
        AsterTradingCalendar(start, end, std::vector<AsterTradingDay>{first, AsterTradingDay(friday)}),
        AsterTradingCalendar(start, end, std::vector<AsterTradingDay>{first, AsterTradingDay(end.addDays(1))})
    };
    for (const AsterTradingCalendar& rejected : invalid)
    {
        if (rejected.isValid() || !rejected.isEmpty() || rejected.contains(start) || rejected.isClosedDay(monday))
        {
            std::cerr << "非法日历未整体拒绝\n";
            return 1;
        }
    }
    return 0;
}
