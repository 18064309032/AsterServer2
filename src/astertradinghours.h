#pragma once

#include <chrono>
#include <vector>

#include "asterdatetimerange.h"
#include "astertimerange.h"
#include "astertradingday.h"

/**
 * @brief 品种每日的常规交易时间安排，按日盘和夜盘分组，不判断交易日和节假日。
 */
class AsterTradingHours
{
public:
    /**
     * @brief 创建空且无效的交易时间安排。
     */
    AsterTradingHours() noexcept;

    /**
     * @brief 按原顺序复制区间。缺少日盘、存在空区间、无效端点或任意重叠时，整个对象为空且无效。
     *
     * @param day 日盘区间，至少一段。
     * @param night 可选的夜盘区间，允许跨午夜。
     */
    explicit AsterTradingHours(const std::vector<AsterTimeRange>& day,
                               const std::vector<AsterTimeRange>& night = std::vector<AsterTimeRange>());

public:
    /**
     * @brief 检查构造时是否已接受完整安排。
     *
     * @return 至少有一段日盘且所有区间通过校验时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断是否未保存任何区间。
     *
     * @return 两组均为空时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 按输入顺序获取日盘区间。
     *
     * @return 由当前对象持有的只读引用，对象销毁或重新赋值后不再使用。
     */
    const std::vector<AsterTimeRange>& day() const noexcept;

    /**
     * @brief 按输入顺序获取夜盘区间。
     *
     * @return 由当前对象持有的只读引用，对象销毁或重新赋值后不再使用。
     */
    const std::vector<AsterTimeRange>& night() const noexcept;

    /**
     * @brief 获取最早的日盘开盘时间。
     *
     * @return 日盘起始时间，未配置时返回无效时间。
     */
    AsterTime dayStart() const noexcept;

    /**
     * @brief 将日夜盘转换为实际日期时间区间，凌晨夜盘段从夜盘日期的次日开始。
     *
     * @param tradingDay 交易日及其对应的夜盘日期。
     * @param timeZone 交易所时区。
     *
     * @return 按开始时间升序排列的左闭右开区间，参数或区间无效时返回空列表。
     */
    std::vector<AsterDateTimeRange> sessions(const AsterTradingDay& tradingDay, const AsterTimeZone& timeZone) const;

    /**
     * @brief 检查是否配置夜盘。
     *
     * @return 包含至少一段夜盘时为真。
     */
    bool hasNightSession() const noexcept;

    /**
     * @brief 按照左闭右开规则检查日盘和夜盘。
     *
     * @param time 待判断的日内时刻。
     *
     * @return 任一时段包含该时刻时为真。
     */
    bool contains(const AsterTime& time) const noexcept;

    /**
     * @brief 检查日盘归属，按配置分组判断。
     *
     * @param time 待判断的日内时刻。
     *
     * @return 时刻位于该组区间内时为真，无效时刻返回假。
     */
    bool isDaySession(const AsterTime& time) const noexcept;

    /**
     * @brief 检查夜盘归属，按配置分组判断。
     *
     * @param time 待判断的日内时刻。
     *
     * @return 时刻位于该组区间内时为真，无效时刻返回假。
     */
    bool isNightSession(const AsterTime& time) const noexcept;

    /**
     * @brief 计算日夜盘合计钟面时长，不计休市间隔。
     *
     * @return 毫秒精度总时长，空安排为零。
     */
    std::chrono::milliseconds duration() const noexcept;

    /**
     * @brief 计算日盘所有区间的钟面时长之和。
     *
     * @return 毫秒精度时长，未配置时为零。
     */
    std::chrono::milliseconds dayDuration() const noexcept;

    /**
     * @brief 计算夜盘所有区间的钟面时长之和。
     *
     * @return 毫秒精度时长，未配置时为零。
     */
    std::chrono::milliseconds nightDuration() const noexcept;

    /**
     * @brief 按日夜盘分组、区间顺序和端点比较。
     *
     * @param other 另一个交易时间安排。
     *
     * @return 两组逐项相同时为真。
     */
    bool operator==(const AsterTradingHours& other) const noexcept;

private:
    /**
     * @brief 校验一组区间，允许首尾相邻。
     *
     * @param ranges 同一场次的区间列表。
     *
     * @return 所有区间均有效、非空且互不重叠时为真，空列表也通过。
     */
    static bool validRanges(const std::vector<AsterTimeRange>& ranges) noexcept;

    /**
     * @brief 检查一组区间内的时刻归属。
     *
     * @param ranges 同一场次的区间列表。
     * @param time 待判断的日内时刻。
     *
     * @return 至少一个区间包含目标时刻时为真。
     */
    static bool containsTime(const std::vector<AsterTimeRange>& ranges, const AsterTime& time) noexcept;

    /**
     * @brief 累加已校验的区间时长。
     *
     * @param ranges 同一场次的区间列表。
     *
     * @return 该组总时长。
     */
    static std::chrono::milliseconds totalDuration(const std::vector<AsterTimeRange>& ranges) noexcept;

private:
    std::vector<AsterTimeRange> m_day; ///< 日盘时间区间。
    std::vector<AsterTimeRange> m_night; ///< 夜盘时间区间。
};
