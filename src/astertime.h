#pragma once

#include <chrono>
#include <compare>
#include <cstdint>
#include <string>
#include <string_view>

class AsterTime
{
public:
    /**
     * @brief 构造未设置时刻，以 -1 微秒表示，不占用有效零点。
     */
    AsterTime();

    /**
     * @brief 构造时刻，越界抛出 std::invalid_argument。
     *
     * @param hour 小时。
     * @param minute 分钟。
     * @param second 秒。
     * @param microsecond 秒内微秒数。
     */
    AsterTime(int hour, int minute, int second = 0, int microsecond = 0);

public:
    /**
     * @brief 检查当前对象是否为已设置的合法日内时刻。
     *
     * @return 零点起算微秒数在 [0, 86400000000) 内时为 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 读取日内时刻分量，未设置时抛出 std::invalid_argument。
     *
     * @return 小时。
     */
    int hour() const;

    /**
     * @brief 读取日内时刻分量，未设置时抛出 std::invalid_argument。
     *
     * @return 分钟。
     */
    int minute() const;

    /**
     * @brief 读取日内时刻分量，未设置时抛出 std::invalid_argument。
     *
     * @return 秒。
     */
    int second() const;

    /**
     * @brief 读取日内时刻分量，未设置时抛出 std::invalid_argument。
     *
     * @return 秒内毫秒。
     */
    int millisecond() const;

    /**
     * @brief 读取日内时刻分量，未设置时抛出 std::invalid_argument。
     *
     * @return 秒内微秒。
     */
    int microsecond() const;

    /**
     * @brief 计算同日偏移，未设置时抛出 std::invalid_argument。
     *
     * @param offset 有符号时长。
     *
     * @return 同日时刻，跨日抛出 std::out_of_range。
     */
    AsterTime addDuration(std::chrono::microseconds offset) const;

    /**
     * @brief 不推断跨日，计算同日差值，任一时刻未设置时抛出 std::invalid_argument。
     *
     * @param other 目标时刻。
     *
     * @return 目标减当前时刻。
     */
    std::chrono::microseconds durationTo(const AsterTime& other) const;

    /**
     * @brief 输出固定精度时间。
     *
     * @return 包含六位小数秒的文本，未设置时返回空字符串。
     */
    std::string toString() const;

    /**
     * @brief 计算零点以来的完整毫秒，未设置时抛出 std::invalid_argument。
     *
     * @return 毫秒数。
     */
    std::int64_t millisecondsSinceStartOfDay() const;

    /**
     * @brief 计算零点以来的微秒，未设置时抛出 std::invalid_argument。
     *
     * @return 微秒数。
     */
    std::int64_t microsecondsSinceStartOfDay() const;

    /**
     * @brief 比较值是否相同，两个未设置时刻相等。
     *
     * @param other 另一个值。
     *
     * @return 相等时为真。
     */
    bool operator==(const AsterTime& other) const = default;

    /**
     * @brief 按时间先后比较，未设置时刻排在有效时刻之前。
     *
     * @param other 另一个值。
     *
     * @return 时间顺序。
     */
    std::strong_ordering operator<=>(const AsterTime& other) const = default;

public:
    /**
     * @brief 检查时刻，不接受 24 时或闰秒。
     *
     * @param hour 小时。
     * @param minute 分钟。
     * @param second 秒。
     * @param microsecond 秒内微秒。
     *
     * @return 合法时为真。
     */
    static bool isValid(int hour, int minute, int second = 0, int microsecond = 0);

    /**
     * @brief 从零点起算，负值（含空值标记 -1）或越界抛出 std::out_of_range。
     *
     * @param value 微秒数。
     *
     * @return 日内时刻。
     */
    static AsterTime fromMicroseconds(std::int64_t value);

    /**
     * @brief 从零点起算，负值（含空值标记 -1）或越界抛出 std::out_of_range。
     *
     * @param value 毫秒数。
     *
     * @return 日内时刻。
     */
    static AsterTime fromMilliseconds(std::int64_t value);

    /**
     * @brief 读取指定时区当前时刻。
     *
     * @param zone 指定时区。
     *
     * @return 当前时刻。
     */
    static AsterTime currentTime(const std::chrono::time_zone& zone);

    /**
     * @brief 严格解析 HH:MM:SS，可附 1 至 6 位小数秒。
     *
     * @param text 时间文本。
     *
     * @return 合法值，空字符串及其他非法文本抛出 std::invalid_argument。
     */
    static AsterTime fromString(std::string_view text);

private:
    std::chrono::microseconds m_time; ///< 零点起算微秒数，有效范围为 [0, 86400000000)，-1 表示未设置。
};
