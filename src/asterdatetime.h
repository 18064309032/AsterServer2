#pragma once

#include <chrono>
#include <compare>
#include <cstdint>
#include <string>
#include <string_view>

#include "asterdate.h"
#include "astertime.h"

class AsterDateTime
{
public:
    /**
     * @brief 构造未设置时间，以标准库微秒时间点最小值表示。
     */
    AsterDateTime();

    /**
     * @brief 构造绝对时间，UTC 年份超出 1 至 9999 抛出 std::out_of_range。
     *
     * @param point 微秒时间点。
     */
    explicit AsterDateTime(std::chrono::sys_time<std::chrono::microseconds> point);

public:
    /**
     * @brief 判断是否已设置合法时间。
     *
     * @return 未设置时为 false，否则为 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 转换为自然日期，未设置或超出日期范围抛出 std::invalid_argument。
     *
     * @param zone 目标时区。
     *
     * @return 当地自然日期。
     */
    AsterDate date(const std::chrono::time_zone& zone) const;

    /**
     * @brief 提取当地时刻，未设置时抛出 std::invalid_argument。
     *
     * @param zone 目标时区。
     *
     * @return 当地时刻。
     */
    AsterTime time(const std::chrono::time_zone& zone) const;

    /**
     * @brief 按实际经过时间偏移，未设置时抛出 std::invalid_argument，越界抛出 std::out_of_range。
     *
     * @param offset 有符号时长。
     *
     * @return 新时间点。
     */
    AsterDateTime addDuration(std::chrono::microseconds offset) const;

    /**
     * @brief 计算绝对时间差，任一时间未设置时抛出 std::invalid_argument。
     *
     * @param other 目标。
     *
     * @return 目标减当前时间。
     */
    std::chrono::microseconds durationTo(const AsterDateTime& other) const;

    /**
     * @brief 格式化当地日期时间，文本不含时区。
     *
     * @param zone 指定时区。
     *
     * @return 带微秒的日期时间，未设置时返回空字符串。
     */
    std::string toString(const std::chrono::time_zone& zone) const;

    /**
     * @brief 获取标准库时间点。
     *
     * @return 时间点副本，未设置时为标准库微秒时间点最小值，调用方须检查有效性。
     */
    std::chrono::sys_time<std::chrono::microseconds> toChrono() const;

    /**
     * @brief 按指定单位向下取整，未设置时抛出 std::invalid_argument。
     *
     * @return 相对于 Unix 纪元的计数。
     */
    std::int64_t secondsSinceEpoch() const;

    /**
     * @brief 按指定单位向下取整，未设置时抛出 std::invalid_argument。
     *
     * @return 相对于 Unix 纪元的计数。
     */
    std::int64_t millisecondsSinceEpoch() const;

    /**
     * @brief 按指定单位向下取整，未设置时抛出 std::invalid_argument。
     *
     * @return 相对于 Unix 纪元的计数。
     */
    std::int64_t microsecondsSinceEpoch() const;

    /**
     * @brief 比较值是否相同，两个未设置时间相等。
     *
     * @param other 另一个值。
     *
     * @return 相等时为真。
     */
    bool operator==(const AsterDateTime& other) const = default;

    /**
     * @brief 按时间先后比较，未设置时间排在有效时间之前。
     *
     * @param other 另一个值。
     *
     * @return 时间顺序。
     */
    std::strong_ordering operator<=>(const AsterDateTime& other) const = default;

public:
    /**
     * @brief 读取系统时钟。
     *
     * @return 当前绝对时间。
     */
    static AsterDateTime currentDateTime();

    /**
     * @brief 组合当地时间。歧义或不存在的时刻由标准库抛出异常。
     *
     * @param date 自然日期。
     * @param time 日内时刻。
     * @param zone 来源时区。
     *
     * @return 唯一绝对时间点。
     */
    static AsterDateTime fromDateTime(const AsterDate& date, const AsterTime& time, const std::chrono::time_zone& zone);

    /**
     * @brief 解析 YYYY-MM-DD HH:MM:SS，支持 T 分隔及微秒小数。
     *
     * @param text 当地日期时间文本。
     * @param zone 来源时区。
     *
     * @return 绝对时间。格式错误、越界或时区歧义抛出异常。
     */
    static AsterDateTime fromString(std::string_view text, const std::chrono::time_zone& zone);

    /**
     * @brief 从 Unix 纪元计数转换，越界抛出 std::out_of_range。
     *
     * @param value 秒数。
     *
     * @return 绝对时间点。
     */
    static AsterDateTime fromSecondsSinceEpoch(std::int64_t value);

    /**
     * @brief 从 Unix 纪元计数转换，越界抛出 std::out_of_range。
     *
     * @param value 毫秒数。
     *
     * @return 绝对时间点。
     */
    static AsterDateTime fromMillisecondsSinceEpoch(std::int64_t value);

    /**
     * @brief 从 Unix 纪元计数转换，越界抛出 std::out_of_range。
     *
     * @param value 微秒数。
     *
     * @return 绝对时间点。
     */
    static AsterDateTime fromMicrosecondsSinceEpoch(std::int64_t value);

private:
    std::chrono::sys_time<std::chrono::microseconds> m_timePoint; ///< 统一按系统时间保存，不保留时区；最小值表示未设置。
};
