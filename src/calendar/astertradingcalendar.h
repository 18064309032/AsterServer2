#pragma once

#include <string>
#include <vector>

#include "calendar/astertradinghours.h"

class AsterTradingCalendar
{
public:
    /**
     * @brief 按完整日历快照构建，范围内未列出的日期视为休市。冲突抛出 std::invalid_argument。
     *
     * @param exchangeId 交易所标识。
     * @param start 覆盖首日。
     * @param end 覆盖末日。
     * @param days 完整记录，按值持有。
     */
    AsterTradingCalendar(std::string exchangeId, AsterDate start, AsterDate end, std::vector<AsterTradingDay> days);

public:
    /**
     * @brief 读取所属交易所。
     *
     * @return 随日历存活的只读标识。
     */
    const std::string& exchangeId() const;

    /**
     * @brief 读取日历覆盖边界。
     *
     * @return 首日。
     */
    AsterDate startDate() const;

    /**
     * @brief 读取日历覆盖边界。
     *
     * @return 末日。
     */
    AsterDate endDate() const;

    /**
     * @brief 检查完整快照的覆盖范围。
     *
     * @param date 自然日期。
     *
     * @return 范围内为真。
     */
    bool covers(const AsterDate& date) const;

    /**
     * @brief 判断自然日期是否为交易日。超出覆盖范围抛出 std::out_of_range。
     *
     * @param date 自然日期。
     *
     * @return 交易日为真。
     */
    bool isTradingDay(const AsterDate& date) const;

    /**
     * @brief 查询交易日。超出覆盖范围抛出 std::out_of_range。
     *
     * @param date 自然日期。
     *
     * @return 借用日历记录，已知休市为空指针。
     */
    const AsterTradingDay* tradingDay(const AsterDate& date) const;

    /**
     * @brief 按闭区间查询，逆序抛出 std::invalid_argument。超出覆盖范围抛出 std::out_of_range。
     *
     * @param first 起始日期。
     * @param last 截止日期。
     *
     * @return 按升序复制的交易日记录。
     */
    std::vector<AsterTradingDay> tradingDays(const AsterDate& first, const AsterDate& last) const;

    /**
     * @brief 查询严格相邻的交易日。超出覆盖范围抛出 std::out_of_range。
     *
     * @param date 自然日期。
     *
     * @return 借用日历记录，已知范围内没有时为空指针。
     */
    const AsterTradingDay* previousTradingDay(const AsterDate& date) const;

    /**
     * @brief 查询严格相邻的交易日。超出覆盖范围抛出 std::out_of_range。
     *
     * @param date 自然日期。
     *
     * @return 借用日历记录，已知范围内没有时为空指针。
     */
    const AsterTradingDay* nextTradingDay(const AsterDate& date) const;

    /**
     * @brief 从有效交易日偏移，起点休市抛出 std::invalid_argument。超出覆盖范围抛出 std::out_of_range。
     *
     * @param date 交易日期。
     * @param count 有符号交易日数。
     *
     * @return 借用日历记录，目标超出范围时为空指针。
     */
    const AsterTradingDay* addTradingDays(const AsterDate& date, int count) const;

    /**
     * @brief 按交易日序号作差，端点休市抛出 std::invalid_argument。超出覆盖范围抛出 std::out_of_range。
     *
     * @param first 起始交易日。
     * @param last 目标交易日。
     *
     * @return 有符号交易日数。
     */
    int tradingDaysTo(const AsterDate& first, const AsterDate& last) const;

    /**
     * @brief 按夜盘开始日查找严格晚于该日的归属。超出覆盖范围抛出 std::out_of_range。
     *
     * @param date 夜盘开始的自然日。
     *
     * @return 借用日历记录，未安排夜盘时为空指针。
     */
    const AsterTradingDay* tradingDayForNight(const AsterDate& date) const;

    /**
     * @brief 按实际时间区间匹配交易日，归属冲突抛出 std::invalid_argument。超出覆盖范围抛出 std::out_of_range。
     *
     * @param point 绝对时间。
     * @param hours 已验证的品种交易时段。
     * @param zone 交易所时区。
     *
     * @return 借用日历记录，非交易时段为空指针。
     */
    const AsterTradingDay* resolveTradingDay(const AsterDateTime& point, const AsterTradingHours& hours, const std::chrono::time_zone& zone) const;

private:
    /**
     * @brief 检查覆盖范围并二分查找。超出覆盖范围抛出 std::out_of_range。
     *
     * @param date 自然日期。
     *
     * @return 首个不早于给定日期的下标，未找到时为记录数。
     */
    std::size_t lowerIndex(const AsterDate& date) const;

private:
    std::string m_exchangeId; ///< 交易所标识。
    AsterDate m_startDate; ///< 完整覆盖范围首日。
    AsterDate m_endDate; ///< 完整覆盖范围末日。
    std::vector<AsterTradingDay> m_tradingDays; ///< 升序、唯一的交易日记录。
};
