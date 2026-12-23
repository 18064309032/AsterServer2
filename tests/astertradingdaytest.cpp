#include <iostream>

#include "astertradingday.h"

/**
 * @brief 验证交易日、可选夜盘与日期约束。
 *
 * @return 成功返回零，失败返回非零值。
 */
int main()
{
    const AsterDate friday(2026, 12, 25);
    const AsterDate monday(2026, 12, 28);
    const AsterTradingDay empty;
    const AsterTradingDay day(monday);
    const AsterTradingDay night(monday, friday);
    if (empty.isValid() || empty.hasNightSession() || !day.isValid() || day.hasNightSession() ||
        day.nightDate().isValid() || day.date() != monday || day != AsterTradingDay(monday, AsterDate()))
    {
        std::cerr << "无效记录或无夜盘记录错误\n";
        return 1;
    }
    if (!night.isValid() || night.date() != monday || !night.hasNightSession() || night.nightDate() != friday ||
        night == day || night != AsterTradingDay(monday, friday))
    {
        std::cerr << "跨周夜盘记录错误\n";
        return 1;
    }
    if (AsterTradingDay(monday, monday).isValid() || AsterTradingDay(friday, monday).isValid() ||
        AsterTradingDay(AsterDate(), friday).isValid() || AsterTradingDay(AsterDate(), friday).hasNightSession())
    {
        std::cerr << "非法日期组合未被拒绝\n";
        return 1;
    }
    return 0;
}
