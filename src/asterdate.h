#pragma once

#include <chrono>
#include <compare>
#include <string>
#include <string_view>

class AsterDate
{
public:
    /**
     * @brief 构造公历日期，非法输入抛出 std::invalid_argument。
     *
     * @param year 年份 1 至 9999。
     * @param month 月份。
     * @param day 日。
     */
    AsterDate(int year, int month, int day);

public:
    /**
     * @brief 读取年月日分量。
     *
     * @return 年份。
     */
    int year() const;

    /**
     * @brief 读取年月日分量。
     *
     * @return 月份。
     */
    int month() const;

    /**
     * @brief 读取年月日分量。
     *
     * @return 日。
     */
    int day() const;

    /**
     * @brief 按 ISO 星期编号读取。
     *
     * @return 周一为 1，周日为 7。
     */
    int dayOfWeek() const;

    /**
     * @brief 计算年内序号。
     *
     * @return 从 1 起算。
     */
    int dayOfYear() const;

    /**
     * @brief 获取当月天数。
     *
     * @return 当月天数。
     */
    int daysInMonth() const;

    /**
     * @brief 获取当年天数。
     *
     * @return 当年天数。
     */
    int daysInYear() const;

    /**
     * @brief 按公历判断闰年。
     *
     * @return 闰年返回真。
     */
    bool isLeapYear() const;

    /**
     * @brief 偏移自然日，越界抛出 std::out_of_range。
     *
     * @param count 有符号天数。
     *
     * @return 新日期。
     */
    AsterDate addDays(int count) const;

    /**
     * @brief 按月偏移，月末截断，越界抛出 std::out_of_range。
     *
     * @param count 有符号月数。
     *
     * @return 新日期。
     */
    AsterDate addMonths(int count) const;

    /**
     * @brief 按年偏移，闰日截断，越界抛出 std::out_of_range。
     *
     * @param count 有符号年数。
     *
     * @return 新日期。
     */
    AsterDate addYears(int count) const;

    /**
     * @brief 计算自然日差。
     *
     * @param other 目标日期。
     *
     * @return 目标减当前日期。
     */
    int daysTo(const AsterDate& other) const;

    /**
     * @brief 输出公历日期。
     *
     * @param compact 是否省略分隔符。
     *
     * @return 四位年、两位月和日。
     */
    std::string toString(bool compact = false) const;

    /**
     * @brief 转换为标准库日期。
     *
     * @return 日期副本。
     */
    std::chrono::year_month_day toChrono() const;

    /**
     * @brief 比较值是否相同。
     *
     * @param other 另一个值。
     *
     * @return 相等时为真。
     */
    bool operator==(const AsterDate& other) const = default;

    /**
     * @brief 按时间先后比较。
     *
     * @param other 另一个值。
     *
     * @return 时间顺序。
     */
    std::strong_ordering operator<=>(const AsterDate& other) const = default;

public:
    /**
     * @brief 检查输入范围和月份实际天数。
     *
     * @param year 年份。
     * @param month 月份。
     * @param day 日。
     *
     * @return 日期合法时为真。
     */
    static bool isValid(int year, int month, int day);

    /**
     * @brief 严格解析 YYYYMMDD 或 YYYY-MM-DD。
     *
     * @param text 日期文本。
     *
     * @return 合法值，非法文本抛出 std::invalid_argument。
     */
    static AsterDate fromString(std::string_view text);

    /**
     * @brief 读取指定时区的当前自然日期。
     *
     * @param zone 调用期间有效的时区。
     *
     * @return 当前自然日期。
     */
    static AsterDate currentDate(const std::chrono::time_zone& zone);

private:
    std::chrono::year_month_day m_date; ///< 已验证的公历日期。
};
