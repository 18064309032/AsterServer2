#pragma once

#include <chrono>
#include <compare>
#include <cstdint>
#include <string>
#include <string_view>

/**
 * @brief 公历日期，范围 0001-01-01 至 9999-12-31。无效日期彼此相等，排在有效日期之前。
 */
class AsterDate
{
public:
    /**
     * @brief 构造无效日期。
     */
    AsterDate() noexcept;

    /**
     * @brief 按公历构造，非法输入产生无效日期。
     *
     * @param year 公历年份。
     * @param month 月份，1 至 12。
     * @param day 日号。
     */
    AsterDate(int year, int month, int day) noexcept;

    /**
     * @brief 转换标准库日期，越界或非法时产生无效日期。
     *
     * @param date 待转换或比较的日期。
     */
    explicit AsterDate(std::chrono::year_month_day date) noexcept;

public:
    /**
     * @brief 检查日期状态。
     *
     * @return 无效时为真。
     */
    bool isNull() const noexcept;

    /**
     * @brief 检查日期状态。
     *
     * @return 有效时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 读取公历日期字段。
     *
     * @return 年份，无效时为 0。
     */
    int year() const noexcept;

    /**
     * @brief 读取公历日期字段。
     *
     * @return 月份，无效时为 0。
     */
    int month() const noexcept;

    /**
     * @brief 读取公历日期字段。
     *
     * @return 日号，无效时为 0。
     */
    int day() const noexcept;

    /**
     * @brief 读取公历日期字段。
     *
     * @return 星期一至日为 1 至 7，无效时为 0。
     */
    int dayOfWeek() const noexcept;

    /**
     * @brief 读取公历日期字段。
     *
     * @return 年内序号，从 1 开始，无效时为 0。
     */
    int dayOfYear() const noexcept;

    /**
     * @brief 读取公历日期字段。
     *
     * @return 当月天数，无效时为 0。
     */
    int daysInMonth() const noexcept;

    /**
     * @brief 读取公历日期字段。
     *
     * @return 当年天数，无效时为 0。
     */
    int daysInYear() const noexcept;

    /**
     * @brief 读取公历日期字段。
     *
     * @return 季度，1 至 4，无效时为 0。
     */
    int quarter() const noexcept;

    /**
     * @brief 按 ISO 8601 以周四所属年份确定周所属年份。
     *
     * @param year 可空输出指针，写入 ISO 周所属年份。
     *
     * @return 周序号，无效时周序号和周所属年份均为 0。
     */
    int weekNumber(int* year = nullptr) const noexcept;

    /**
     * @brief 替换日期，失败时清空原值。
     *
     * @param year 公历年份。
     * @param month 月份，1 至 12。
     * @param day 日号。
     *
     * @return 设置成功时为真。
     */
    bool setDate(int year, int month, int day) noexcept;

    /**
     * @brief 分解日期，跳过空指针，无效日期输出全零。
     *
     * @param year 可空输出指针，写入公历年份。
     * @param month 可空输出指针，写入月份，1 至 12。
     * @param day 可空输出指针，写入日号。
     */
    void getDate(int* year, int* month, int* day) const noexcept;

    /**
     * @brief 按自然日平移。
     *
     * @param days 有符号天数。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate addDays(std::int64_t days) const noexcept;

    /**
     * @brief 按月平移，日号超过目标月末时取月末。
     *
     * @param months 有符号月数。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate addMonths(int months) const noexcept;

    /**
     * @brief 按年平移，闰日遇平年取二月末。
     *
     * @param years 有符号年数。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate addYears(int years) const noexcept;

    /**
     * @brief 计算从本日到目标的有符号天数。
     *
     * @param date 待转换或比较的日期。
     *
     * @return 目标较早时为负，任一无效时为 0。
     */
    std::int64_t daysTo(const AsterDate& date) const noexcept;

    /**
     * @brief 仅判断周六和周日。
     *
     * @return 周末为真，无效时为假。
     */
    bool isWeekend() const noexcept;

    /**
     * @brief 求本周首日。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate startOfWeek() const noexcept;

    /**
     * @brief 求本周末日。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate endOfWeek() const noexcept;

    /**
     * @brief 判断是否为月末。
     *
     * @return 末日为真，无效时为假。
     */
    bool isMonthEnd() const noexcept;

    /**
     * @brief 求本月首日。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate startOfMonth() const noexcept;

    /**
     * @brief 求本月末日。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate endOfMonth() const noexcept;

    /**
     * @brief 判断是否为季度末。
     *
     * @return 末日为真，无效时为假。
     */
    bool isQuarterEnd() const noexcept;

    /**
     * @brief 求本季度首日。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate startOfQuarter() const noexcept;

    /**
     * @brief 求本季度末日。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate endOfQuarter() const noexcept;

    /**
     * @brief 判断是否为年末。
     *
     * @return 末日为真，无效时为假。
     */
    bool isYearEnd() const noexcept;

    /**
     * @brief 求本年首日。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate startOfYear() const noexcept;

    /**
     * @brief 求本年末日。
     *
     * @return 新日期，输入无效或越界时返回无效日期。
     */
    AsterDate endOfYear() const noexcept;

    /**
     * @brief 读取儒略日编号。
     *
     * @return 无效时返回零。
     */
    std::int64_t toJulianDay() const noexcept;

    /**
     * @brief 转换为标准库日期。
     *
     * @return 无效时年月日均为零。
     */
    std::chrono::year_month_day toChrono() const noexcept;

    /**
     * @brief 按 yyyy-MM-dd 输出。
     *
     * @return 无效时为空串。
     */
    std::string toString() const;

    /**
     * @brief 输出定宽日期，y、M、d 为保留字符。
     *
     * @param format 数字格式，yyyy、MM、dd 各一次，其余字符按字面匹配。
     *
     * @return 日期或格式无效时为空串。
     */
    std::string toString(std::string_view format) const;

    /**
     * @brief 按儒略日编号比较。
     *
     * @param other 比较对象。
     *
     * @return 两者相等时为真。
     */
    bool operator==(const AsterDate& other) const noexcept;

    /**
     * @brief 按儒略日编号比较。
     *
     * @param other 比较对象。
     *
     * @return 无效日期排在有效日期之前。
     */
    std::strong_ordering operator<=>(const AsterDate& other) const noexcept;

public:
    /**
     * @brief 读取系统本地日期。
     *
     * @return 读取失败时返回无效日期。
     */
    static AsterDate currentDate();

    /**
     * @brief 解析 yyyy-MM-dd 或 yyyyMMdd。
     *
     * @param text 完整日期文本。
     *
     * @return 失败时返回无效日期。
     */
    static AsterDate fromString(std::string_view text);

    /**
     * @brief 严格解析定宽日期，y、M、d 为保留字符。
     *
     * @param text 完整日期文本。
     * @param format 数字格式，yyyy、MM、dd 各一次，其余字符按字面匹配。
     *
     * @return 格式或日期错误时返回无效日期。
     */
    static AsterDate fromString(std::string_view text, std::string_view format);

    /**
     * @brief 从儒略日编号构造。
     *
     * @param day 儒略日编号。
     *
     * @return 范围外返回无效日期。
     */
    static AsterDate fromJulianDay(std::int64_t day) noexcept;

    /**
     * @brief 检查公历范围。
     *
     * @param year 公历年份。
     * @param month 月份，1 至 12。
     * @param day 日号。
     *
     * @return 日期存在且在支持范围内时为真。
     */
    static bool isValid(int year, int month, int day) noexcept;

    /**
     * @brief 按公历规则检查闰年。
     *
     * @param year 公历年份。
     *
     * @return 范围内的闰年为真。
     */
    static bool isLeapYear(int year) noexcept;

private:
    /**
     * @brief 检查定宽日期格式，禁止重复字段和不完整字段。
     *
     * @param format 待检查的格式。
     *
     * @return 年、月、日各出现一次时为真。
     */
    static bool isValidFormat(std::string_view format) noexcept;

private:
    static constexpr std::int64_t m_epochDay = 2440588; ///< Unix 纪元的儒略日编号。
    static constexpr std::int64_t m_firstDay = 1721426; ///< 最小有效儒略日编号。
    static constexpr std::int64_t m_lastDay = 5373484; ///< 最大有效儒略日编号。

    std::int64_t m_julianDay; ///< 儒略日编号，0 表示无效日期。
};
