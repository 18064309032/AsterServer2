#include <iostream>
#include <limits>
#include <string>
#include <unordered_map>

#include "asterinterval.h"

/**
 * @brief 检查八种单位、周期分类、格式往返、相等语义及整数边界。
 *
 * @return 通过返回零，失败时报告具体场景并返回一。
 */
int main()
{
    const AsterInterval invalid;
    if (invalid.isValid() || invalid.value() != 0 || invalid.unit() != Aster::IntervalUnit::Unknown ||
        invalid.isIntraday() || invalid.isCalendar() || invalid.toSeconds() || !invalid.toString().empty() ||
        AsterInterval::minutes(0).isValid() || AsterInterval::days(-1).isValid() ||
        AsterInterval(1, Aster::IntervalUnit::Unknown).isValid() ||
        AsterInterval(1, static_cast<Aster::IntervalUnit>(255)).isValid())
    {
        std::cerr << "无效周期判断错误\n";
        return 1;
    }
    const AsterInterval seconds = AsterInterval::seconds(7);
    if (!seconds.isValid() || seconds.value() != 7 || seconds.unit() != Aster::IntervalUnit::Second ||
        seconds.toString() != "7s" || AsterInterval::fromString("7s") != seconds ||
        !seconds.isIntraday() || seconds.isCalendar() || seconds.toSeconds() != 7)
    {
        std::cerr << "秒周期转换或分类错误\n";
        return 1;
    }
    const AsterInterval minutes = AsterInterval::minutes(7);
    if (!minutes.isValid() || minutes.value() != 7 || minutes.unit() != Aster::IntervalUnit::Minute ||
        minutes.toString() != "7m" || AsterInterval::fromString("7m") != minutes ||
        !minutes.isIntraday() || minutes.isCalendar() || minutes.toSeconds() != 420)
    {
        std::cerr << "分钟周期转换或分类错误\n";
        return 1;
    }
    const AsterInterval hours = AsterInterval::hours(7);
    if (!hours.isValid() || hours.value() != 7 || hours.unit() != Aster::IntervalUnit::Hour ||
        hours.toString() != "7h" || AsterInterval::fromString("7h") != hours ||
        !hours.isIntraday() || hours.isCalendar() || hours.toSeconds() != 25200)
    {
        std::cerr << "小时周期转换或分类错误\n";
        return 1;
    }
    const AsterInterval days = AsterInterval::days(7);
    if (!days.isValid() || days.value() != 7 || days.unit() != Aster::IntervalUnit::Day ||
        days.toString() != "7d" || AsterInterval::fromString("7d") != days ||
        days.isIntraday() || !days.isCalendar() || days.toSeconds())
    {
        std::cerr << "日周期转换或分类错误\n";
        return 1;
    }
    const AsterInterval weeks = AsterInterval::weeks(7);
    if (!weeks.isValid() || weeks.value() != 7 || weeks.unit() != Aster::IntervalUnit::Week ||
        weeks.toString() != "7w" || AsterInterval::fromString("7w") != weeks ||
        weeks.isIntraday() || !weeks.isCalendar() || weeks.toSeconds())
    {
        std::cerr << "周周期转换或分类错误\n";
        return 1;
    }
    const AsterInterval months = AsterInterval::months(7);
    if (!months.isValid() || months.value() != 7 || months.unit() != Aster::IntervalUnit::Month ||
        months.toString() != "7M" || AsterInterval::fromString("7M") != months ||
        months.isIntraday() || !months.isCalendar() || months.toSeconds())
    {
        std::cerr << "月周期转换或分类错误\n";
        return 1;
    }
    const AsterInterval quarters = AsterInterval::quarters(7);
    if (!quarters.isValid() || quarters.value() != 7 || quarters.unit() != Aster::IntervalUnit::Quarter ||
        quarters.toString() != "7Q" || AsterInterval::fromString("7Q") != quarters ||
        quarters.isIntraday() || !quarters.isCalendar() || quarters.toSeconds())
    {
        std::cerr << "季度周期转换或分类错误\n";
        return 1;
    }
    const AsterInterval years = AsterInterval::years(7);
    if (!years.isValid() || years.value() != 7 || years.unit() != Aster::IntervalUnit::Year ||
        years.toString() != "7Y" || AsterInterval::fromString("7Y") != years ||
        years.isIntraday() || !years.isCalendar() || years.toSeconds())
    {
        std::cerr << "年周期转换或分类错误\n";
        return 1;
    }
    if (AsterInterval::minutes(60) == AsterInterval::hours(1) ||
        AsterInterval::months(3) == AsterInterval::quarters(1) || minutes == AsterInterval::minutes(8))
    {
        std::cerr << "周期比较忽略了数值或单位\n";
        return 1;
    }
    const int maximum = std::numeric_limits<int>::max();
    const std::string text = std::to_string(maximum);
    if (AsterInterval::fromString(text + "h").toSeconds() != static_cast<std::int64_t>(maximum) * 3600 ||
        AsterInterval::fromString(text + "0h").isValid() || AsterInterval::fromString("005m").toString() != "5m")
    {
        std::cerr << "整数边界或前导零处理错误\n";
        return 1;
    }
    for (const std::string_view input : {"", "1", "m", "0m", "-5m", "+5m", " 5m", "5m ", "5 m",
                                         "5.0m", "5mm", "5x", "1H", "1q", "1y", "1D", "1S"})
    {
        if (AsterInterval::fromString(input).isValid())
        {
            std::cerr << "错误接受无效周期 " << input << '\n';
            return 1;
        }
    }
    if (minutes.toMilliseconds() != 420000 || hours.toMinutes() != 420 || hours.toHours() != 7 ||
        AsterInterval::seconds(3600).toHours() != 1 || AsterInterval::seconds(61).toMinutes() != 0 ||
        AsterInterval::minutes(90).toHours() != 0 || days.toMilliseconds() != 0 ||
        weeks.toMinutes() != 0 || years.toHours() != 0 || invalid.toMilliseconds() != 0 ||
        AsterInterval::hours(maximum).toMilliseconds() != static_cast<std::int64_t>(maximum) * 3600000)
    {
        std::cerr << "精确换算或毫秒边界错误\n";
        return 1;
    }
    if (hours.multipleOf(minutes) != 60 || !hours.isMultipleOf(seconds) || minutes.isMultipleOf(hours) ||
        AsterInterval::minutes(5).multipleOf(AsterInterval::minutes(3)) != 0 ||
        AsterInterval::hours(1).multipleOf(AsterInterval::minutes(60)) != 1 ||
        hours.multipleOf(invalid) != 0 || invalid.isMultipleOf(invalid) || invalid.isMultipleOf(hours) ||
        AsterInterval::hours(maximum).multipleOf(AsterInterval::seconds(1)) !=
            static_cast<std::int64_t>(maximum) * 3600)
    {
        std::cerr << "日内周期倍数错误\n";
        return 1;
    }
    if (years.multipleOf(quarters) != 4 || quarters.multipleOf(months) != 3 ||
        AsterInterval::years(maximum).multipleOf(AsterInterval::months(1)) !=
            static_cast<std::int64_t>(maximum) * 12 ||
        days.multipleOf(AsterInterval::days(1)) != 7 || weeks.multipleOf(weeks) != 1 ||
        weeks.isMultipleOf(days) || days.isMultipleOf(hours) || months.isMultipleOf(weeks) ||
        hours.isMultipleOf(days) || AsterInterval::years(1).isMultipleOf(AsterInterval::months(5)))
    {
        std::cerr << "日历周期倍数错误\n";
        return 1;
    }
    std::unordered_map<AsterInterval, int> index;
    index.emplace(AsterInterval::hours(1), 1);
    index.emplace(AsterInterval::minutes(60), 2);
    index.emplace(AsterInterval::fromString("01h"), 3);
    if (index.size() != 2 || index.at(AsterInterval::fromString("1h")) != 1 ||
        index.at(AsterInterval::minutes(60)) != 2)
    {
        std::cerr << "周期哈希键与相等规则不一致\n";
        return 1;
    }
    return 0;
}
