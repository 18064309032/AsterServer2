#pragma once

#include <compare>
#include <cstdint>
#include <string>
#include <string_view>

/**
 * @brief 毫秒精度的日内时间，不含日期或时区。午夜有效，无效值排在午夜之前。
 * 格式字段为 H/HH、h/hh、m/mm、s/ss、z/zzz 和 AP/ap。
 * 单引号包围字面量，两个连续单引号输出一个单引号。
 */
class AsterTime
{
public:
    /**
     * @brief 构造无效时间。
     */
    AsterTime() noexcept;

    /**
     * @brief 按 24 小时制构造，越界时无效。
     *
     * @param h 小时，0 至 23。
     * @param m 分钟，0 至 59。
     * @param s 秒，0 至 59。
     * @param ms 毫秒，0 至 999。
     */
    AsterTime(int h, int m, int s = 0, int ms = 0) noexcept;

public:
    /**
     * @brief 检查时间状态。
     *
     * @return 未设置或无效时为真。
     */
    bool isNull() const noexcept;

    /**
     * @brief 检查时间状态。
     *
     * @return 时间位于当天范围内时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 读取小时（0 至 23）。
     *
     * @return 对应分量，无效时返回 -1。
     */
    int hour() const noexcept;

    /**
     * @brief 读取分钟（0 至 59）。
     *
     * @return 对应分量，无效时返回 -1。
     */
    int minute() const noexcept;

    /**
     * @brief 读取秒（0 至 59）。
     *
     * @return 对应分量，无效时返回 -1。
     */
    int second() const noexcept;

    /**
     * @brief 读取毫秒（0 至 999）。
     *
     * @return 对应分量，无效时返回 -1。
     */
    int msec() const noexcept;

    /**
     * @brief 替换全部时间分量，失败时清空原值。
     *
     * @param h 小时，0 至 23。
     * @param m 分钟，0 至 59。
     * @param s 秒，0 至 59。
     * @param ms 毫秒，0 至 999。
     *
     * @return 设置成功时为真。
     */
    bool setHMS(int h, int m, int s, int ms = 0) noexcept;

    /**
     * @brief 按秒平移，跨午夜时循环。
     *
     * @param s 有符号偏移量，单位为秒。
     *
     * @return 新时间，原值无效时仍无效。
     */
    AsterTime addSecs(int s) const noexcept;

    /**
     * @brief 按毫秒平移，先取余以避免有符号溢出。
     *
     * @param ms 有符号偏移量，单位为毫秒。
     *
     * @return 新时间，原值无效时仍无效。
     */
    AsterTime addMSecs(int ms) const noexcept;

    /**
     * @brief 分别舍去两端毫秒后计算同日秒差。
     *
     * @param time 同一天内的目标时间。
     *
     * @return 目标较早时为负，任一无效时为 0。
     */
    int secsTo(AsterTime time) const noexcept;

    /**
     * @brief 计算同日毫秒差。
     *
     * @param time 同一天内的目标时间。
     *
     * @return 目标较早时为负，任一无效时为 0。
     */
    int msecsTo(AsterTime time) const noexcept;

    /**
     * @brief 读取当天零点以来的毫秒数。
     *
     * @return 有效时为 0 至 86399999，无效时为 -1。
     */
    int msecsSinceStartOfDay() const noexcept;

    /**
     * @brief 按 HH:mm:ss 输出，不显示毫秒。
     *
     * @return 无效时返回空串。
     */
    std::string toString() const;

    /**
     * @brief 按指定格式输出，h 在带有 AP 或 ap 时使用十二小时制。
     *
     * @param format 时间格式字符串。
     *
     * @return 无效时间或引号不闭合时返回空串。
     */
    std::string toString(std::string_view format) const;

    /**
     * @brief 按当天毫秒数比较。
     *
     * @param other 参与比较的时间。
     *
     * @return 两者相等时为真，两个无效值相等。
     */
    bool operator==(const AsterTime& other) const noexcept;

    /**
     * @brief 按当天毫秒数比较。
     *
     * @param other 参与比较的时间。
     *
     * @return 无效时间排在有效时间之前。
     */
    std::strong_ordering operator<=>(const AsterTime& other) const noexcept;

public:
    /**
     * @brief 一次读取 Windows 系统本地时间。
     *
     * @return 当前时分秒和毫秒。
     */
    static AsterTime currentTime();

    /**
     * @brief 按当天经过的毫秒数构造，不跨日折返。
     *
     * @param msecs 当天毫秒数，0 至 86399999。
     *
     * @return 越界时返回无效时间。
     */
    static AsterTime fromMSecsSinceStartOfDay(int msecs) noexcept;

    /**
     * @brief 解析 HH:mm:ss，可附加一至三位小数秒。
     *
     * @param text 待解析的时间文本。
     *
     * @return 解析失败时返回无效时间。
     */
    static AsterTime fromString(std::string_view text);

    /**
     * @brief 解析整秒时间并设置独立的毫秒分量，不进行进位或跨日折返。
     *
     * @param text HH:mm:ss 格式的时间文本，不含小数秒。
     * @param ms 毫秒，取值范围为 0 至 999。
     *
     * @return 时间解析失败或毫秒越界时返回无效时间。
     */
    static AsterTime fromString(std::string_view text, int ms);

    /**
     * @brief 完整匹配格式，省略的分量补零。
     *
     * @param text 待解析的时间文本。
     * @param format 时间格式字符串。
     *
     * @return 无数字字段、字段冲突或越界时返回无效时间。
     */
    static AsterTime fromString(std::string_view text, std::string_view format);

    /**
     * @brief 检查 24 小时制时间分量。
     *
     * @param h 小时，0 至 23。
     * @param m 分钟，0 至 59。
     * @param s 秒，0 至 59。
     * @param ms 毫秒，0 至 999。
     *
     * @return 所有分量均在范围内时为真。
     */
    static bool isValid(int h, int m, int s, int ms = 0) noexcept;

private:
    /**
     * @brief 跳过引号中的字面量，检测上下午标记。
     *
     * @param format 时间格式字符串。
     *
     * @return 含有上下午标记时为真。
     */
    static bool hasDayPeriod(std::string_view format) noexcept;

    /**
     * @brief 从非空格式开头取出一个字段或字面量，同时推进视图。
     *
     * @param format 时间格式字符串。
     *
     * @return 借用原格式存储，引号不闭合时返回空视图。
     */
    static std::string_view takeToken(std::string_view& format) noexcept;

private:
    static constexpr int m_msecsPerSecond = 1000; ///< 每秒毫秒数。
    static constexpr int m_msecsPerMinute = 60000; ///< 每分钟毫秒数。
    static constexpr int m_msecsPerHour = 3600000; ///< 每小时毫秒数。
    static constexpr int m_msecsPerDay = 86400000; ///< 每天毫秒数。

    std::int32_t m_msecs; ///< 当天零点起的毫秒数，-1 表示无效时间。
};
