#pragma once

#include <chrono>
#include <compare>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <string_view>

#include "asterdate.h"
#include "astertime.h"
#include "astertimezone.h"

/**
 * @brief 毫秒级时间点及其显示时区，支持当地公历 0001 至 9999 年。
 * 数字格式支持 yyyy、yy、M、MM、d、dd、H、HH、h、hh、m、mm、s、ss、
 * z、zzz、AP、ap 和 t 至 tttt。单引号包围字面量，两个单引号表示一个单引号。
 */
class AsterDateTime
{
public:
    enum class TransitionResolution
    {
        Reject, ///< 拒绝缺失或重复的当地时间。
        RelativeToBefore, ///< 按切换前的偏移解释。
        RelativeToAfter, ///< 按切换后的偏移解释。
        PreferBefore, ///< 选切换之前的时间点。
        PreferAfter, ///< 选切换之后的时间点。
        PreferStandard, ///< 优先标准时间。
        PreferDaylightSaving, ///< 优先夏令时间。
        LegacyBehavior = RelativeToBefore
    };

public:
    /**
     * @brief 构造未设置日期和时间的本地表示。
     */
    AsterDateTime() noexcept;

    /**
     * @brief 按本地时区构造。日期或时间无效时不生成时间点，保留已设置的分量。
     *
     * @param date 当地日期。
     * @param time 当地钟面时间。
     * @param resolve 跳时或回拨时的解析策略。
     */
    AsterDateTime(const AsterDate& date, const AsterTime& time, TransitionResolution resolve = TransitionResolution::LegacyBehavior);

    /**
     * @brief 按指定时区解释钟面时间。日期或时间无效、越界、时区不可用或拒绝歧义时无效。
     *
     * @param date 当地日期。
     * @param time 当地钟面时间。
     * @param zone 目标时间表示。
     * @param resolve 跳时或回拨时的解析策略。
     */
    AsterDateTime(const AsterDate& date, const AsterTime& time, const AsterTimeZone& zone, TransitionResolution resolve = TransitionResolution::LegacyBehavior);

public:
    /**
     * @brief 判断日期和时间是否均未设置。
     *
     * @return 两者均为空时为真。
     */
    bool isNull() const noexcept;

    /**
     * @brief 检查是否已解析出支持范围内的时间点。
     *
     * @return 已解析时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 读取当前时区中的日历日期。
     *
     * @return 当地日期或尚未配对的日期分量，未设置时返回空日期。
     */
    AsterDate date() const;

    /**
     * @brief 读取当地钟面时间，支持先设置时间再设置日期。
     *
     * @return 日内时间或尚未配对的时间分量。
     */
    AsterTime time() const;

    /**
     * @brief 替换日期，重新解析时间点。
     *
     * @param date 当地日期。
     * @param resolve 跳时或回拨时的解析策略。
     */
    void setDate(const AsterDate& date, TransitionResolution resolve = TransitionResolution::LegacyBehavior);

    /**
     * @brief 替换日内时间，重新解析时间点。
     *
     * @param time 当地钟面时间。
     * @param resolve 跳时或回拨时的解析策略。
     */
    void setTime(const AsterTime& time, TransitionResolution resolve = TransitionResolution::LegacyBehavior);

    /**
     * @brief 替换时区，保留钟面读数，重新解析时间点。
     *
     * @param zone 目标时间表示。
     * @param resolve 跳时或回拨时的解析策略。
     */
    void setTimeZone(const AsterTimeZone& zone, TransitionResolution resolve = TransitionResolution::LegacyBehavior);

    /**
     * @brief 按日历日平移，遇时区切换按移动方向解析。
     *
     * @param days 有符号天数。
     *
     * @return 新对象，超出日期范围时无效。
     */
    AsterDateTime addDays(std::int64_t days) const;

    /**
     * @brief 按日历月平移，遇时区切换按移动方向解析。
     *
     * @param months 有符号月数。
     *
     * @return 新对象，超出日期范围时无效。
     */
    AsterDateTime addMonths(int months) const;

    /**
     * @brief 按日历年平移，遇时区切换按移动方向解析。
     *
     * @param years 有符号年数。
     *
     * @return 新对象，超出日期范围时无效。
     */
    AsterDateTime addYears(int years) const;

    /**
     * @brief 按实际秒数平移。
     *
     * @param secs 有符号秒数。
     *
     * @return 溢出或原时间无效时返回无效值。
     */
    AsterDateTime addSecs(std::int64_t secs) const;

    /**
     * @brief 按实际毫秒平移，保持时区表示。
     *
     * @param msecs 有符号毫秒数。
     *
     * @return 越界时返回无效值。
     */
    AsterDateTime addMSecs(std::int64_t msecs) const;

    /**
     * @brief 按实际时长平移。
     *
     * @param duration 有符号毫秒时长。
     *
     * @return 越界时返回无效值。
     */
    AsterDateTime addDuration(std::chrono::milliseconds duration) const;

    /**
     * @brief 比较各自时区的日历日期。
     *
     * @param other 参与操作的日期时间。
     *
     * @return 目标较早时为负，任一无效时为零。
     */
    std::int64_t daysTo(const AsterDateTime& other) const;

    /**
     * @brief 计算实际秒差，向零截断。
     *
     * @param other 参与操作的日期时间。
     *
     * @return 目标较早时为负，任一无效时为零。
     */
    std::int64_t secsTo(const AsterDateTime& other) const;

    /**
     * @brief 计算实际毫秒差。
     *
     * @param other 参与操作的日期时间。
     *
     * @return 目标较早时为负，任一无效时为零。
     */
    std::int64_t msecsTo(const AsterDateTime& other) const;

    /**
     * @brief 读取 Unix 秒数，向零截断。
     *
     * @return 无效时返回 int64 最小值，请先调用 isValid()。
     */
    std::int64_t toSecsSinceEpoch() const noexcept;

    /**
     * @brief 读取 Unix 毫秒数。
     *
     * @return 无效时返回 int64 最小值，请先调用 isValid()。
     */
    std::int64_t toMSecsSinceEpoch() const noexcept;

    /**
     * @brief 用 Unix 秒数替换时间点，保持时区，越界时无效。
     *
     * @param secs 有符号秒数。
     */
    void setSecsSinceEpoch(std::int64_t secs);

    /**
     * @brief 用 Unix 毫秒数替换时间点，保持时区并校验当地日期范围。
     *
     * @param msecs 有符号毫秒数。
     */
    void setMSecsSinceEpoch(std::int64_t msecs);

    /**
     * @brief 保持时间点并转换为UTC。
     *
     * @return 新表示，越界或时区无效时返回无效值。
     */
    AsterDateTime toUTC() const;

    /**
     * @brief 保持时间点并转换为系统本地时间。
     *
     * @return 新表示，越界或时区无效时返回无效值。
     */
    AsterDateTime toLocalTime() const;

    /**
     * @brief 保持时间点并转换为固定偏移时间。
     *
     * @param offsetSeconds 相对 UTC 的偏移秒数，东正西负。
     *
     * @return 新表示，越界或时区无效时返回无效值。
     */
    AsterDateTime toOffsetFromUtc(int offsetSeconds) const;

    /**
     * @brief 保持时间点并转换为指定时区。
     *
     * @param zone 目标时间表示。
     *
     * @return 新表示，越界或时区无效时返回无效值。
     */
    AsterDateTime toTimeZone(const AsterTimeZone& zone) const;

    /**
     * @brief 读取时间表示类型。
     *
     * @return 本地、UTC、固定偏移或后端时区。
     */
    Aster::TimeSpec timeSpec() const noexcept;

    /**
     * @brief 保留轻量表示。
     *
     * @return 当前时间表示。
     */
    AsterTimeZone timeRepresentation() const noexcept;

    /**
     * @brief 解析当前时区。
     *
     * @return 对应的后端时区。
     */
    AsterTimeZone timeZone() const;

    /**
     * @brief 读取相对 UTC 的偏移秒数。
     *
     * @return 不可用时返回零。
     */
    int offsetFromUtc() const;

    /**
     * @brief 判断该时间点是否使用夏令时。
     *
     * @return 不可用时返回假。
     */
    bool isDaylightTime() const;

    /**
     * @brief 读取当前时区缩写。
     *
     * @return 不可用时返回空串。
     */
    std::string timeZoneAbbreviation() const;

    /**
     * @brief 转换为标准库时间点，调用前应确认有效。
     *
     * @return 秒精度时间点。
     */
    std::chrono::sys_seconds toStdSysSeconds() const noexcept;

    /**
     * @brief 转换为标准库时间点，调用前应确认有效。
     *
     * @return 毫秒精度时间点。
     */
    std::chrono::sys_time<std::chrono::milliseconds> toStdSysMilliseconds() const noexcept;

    /**
     * @brief 按 yyyy-MM-dd HH:mm:ss 输出本地读数。
     *
     * @return 无效时为空串。
     */
    std::string toString() const;

    /**
     * @brief 按数字字段输出。t 至 tttt 依次表示缩写、紧凑偏移、带冒号偏移和时区标识。
     *
     * @param format 日期时间格式。
     *
     * @return 无效日期时间或非法格式返回空串。
     */
    std::string toString(std::string_view format) const;

    /**
     * @brief 交换时间点、时区和未配对的时间。
     *
     * @param other 参与操作的日期时间。
     */
    void swap(AsterDateTime& other) noexcept;

    /**
     * @brief 按绝对时间比较，忽略表示类型。
     *
     * @param other 参与操作的日期时间。
     *
     * @return 同一毫秒或均无效时为真。
     */
    bool operator==(const AsterDateTime& other) const noexcept;

    /**
     * @brief 按绝对时间比较，忽略表示类型。
     *
     * @param other 参与操作的日期时间。
     *
     * @return 无效值排在有效值之前。
     */
    std::strong_ordering operator<=>(const AsterDateTime& other) const noexcept;

public:
    /**
     * @brief 从系统时钟一次读取当前时间。
     *
     * @return 当前日期时间，无法转换时无效。
     */
    static AsterDateTime currentDateTime();

    /**
     * @brief 从系统时钟一次读取当前时间。
     *
     * @param zone 目标时间表示。
     *
     * @return 当前日期时间，无法转换时无效。
     */
    static AsterDateTime currentDateTime(const AsterTimeZone& zone);

    /**
     * @brief 从系统时钟一次读取当前时间。
     *
     * @return 当前日期时间，无法转换时无效。
     */
    static AsterDateTime currentDateTimeUtc();

    /**
     * @brief 读取系统时钟相对于 Unix 纪元的计数。
     *
     * @return 当前秒数。
     */
    static std::int64_t currentSecsSinceEpoch() noexcept;

    /**
     * @brief 从 Unix 时间戳构造，默认使用系统本地时间。
     *
     * @param secs 有符号秒数。
     * @param zone 目标时间表示。
     *
     * @return 时间点超出当地日期范围时无效。
     */
    static AsterDateTime fromSecsSinceEpoch(std::int64_t secs, const AsterTimeZone& zone = AsterTimeZone(AsterTimeZone::LocalTime));

    /**
     * @brief 读取系统时钟相对于 Unix 纪元的计数。
     *
     * @return 当前毫秒数。
     */
    static std::int64_t currentMSecsSinceEpoch() noexcept;

    /**
     * @brief 从 Unix 时间戳构造，默认使用系统本地时间。
     *
     * @param msecs 有符号毫秒数。
     * @param zone 目标时间表示。
     *
     * @return 时间点超出当地日期范围时无效。
     */
    static AsterDateTime fromMSecsSinceEpoch(std::int64_t msecs, const AsterTimeZone& zone = AsterTimeZone(AsterTimeZone::LocalTime));

    /**
     * @brief 解析 yyyy-MM-dd 加空格或 T 及 HH:mm:ss，允许小数秒和 Z 或数值偏移。
     *
     * @param text 完整输入文本。
     *
     * @return 纯日期使用午夜，无偏移使用本地时间，失败时无效。
     */
    static AsterDateTime fromString(std::string_view text);

    /**
     * @brief 解析完整年月日与可选数字时间。时区字段须在末尾，支持 Z、数值偏移和 IANA 标识。
     *
     * @param text 完整输入文本。
     * @param format 日期时间格式。
     *
     * @return 字段重复、非法日期、时区不可用或存在多余文本时无效。
     */
    static AsterDateTime fromString(std::string_view text, std::string_view format);

private:
    /**
     * @brief 计算本地日历读数相对 1970 年元旦零时的毫秒数。
     *
     * @return 时区不可用或当地日期越界返回无效哨兵。
     */
    std::int64_t wallMSecs() const;

    /**
     * @brief 按时间点读取偏移、缩写和夏令时状态。
     *
     * @return 系统数据库不可用或时间无效时为空。
     */
    std::optional<std::chrono::sys_info> systemInfo() const;

private:
    /**
     * @brief 查询当地时间对应的候选偏移，保留跳时和回拨信息。
     *
     * @param local 待解释的当地日期时间。
     * @param zone 目标时间表示。
     *
     * @return 数据库异常由构造函数处理。
     */
    static std::chrono::local_info localInfo(std::chrono::local_time<std::chrono::milliseconds> local, const AsterTimeZone& zone);

    /**
     * @brief 解析有效时区。查找失败时传播标准库异常。
     *
     * @param zone 目标时间表示。
     * @param fixed 固定时区信息输出参数。
     *
     * @return 借用标准库时区指针，固定偏移返回空指针。
     */
    static const std::chrono::time_zone* resolveZone(const AsterTimeZone& zone, std::chrono::sys_info& fixed);

    /**
     * @brief 解析带符号的 UTC 偏移，支持小时、分钟和秒。
     *
     * @param text 完整输入文本。
     *
     * @return 偏移秒数，非法时返回最大允许值加一。
     */
    static int parseOffset(std::string_view text) noexcept;

    /**
     * @brief 取出非空格式的下一个数字字段、时区字段或字面量并推进视图。
     *
     * @param format 日期时间格式。
     *
     * @return 借用格式存储，非法宽度或未闭合引号返回空视图。
     */
    static std::string_view takeToken(std::string_view& format) noexcept;

private:
    static constexpr std::int64_t m_invalid = (std::numeric_limits<std::int64_t>::min)(); ///< 无效时间戳。
    static constexpr std::int64_t m_day = 86400000; ///< 每个自然日的钟面毫秒数。
    static constexpr std::int64_t m_firstWall = -719162 * m_day; ///< 0001-01-01 零点。
    static constexpr std::int64_t m_lastWall = 2932897 * m_day - 1; ///< 9999-12-31 最后一毫秒。
    static constexpr std::int64_t m_min = m_firstWall - m_day; ///< 为时区换算预留一天。
    static constexpr std::int64_t m_max = m_lastWall + m_day; ///< UTC 毫秒预检上界。
    static constexpr std::int64_t m_span = m_max - m_min; ///< 最大允许平移量。

    AsterTimeZone m_zone; ///< 日期时间的表示方式。
    std::int64_t m_msecs; ///< UTC Unix 毫秒时间戳。
    AsterDate m_pendingDate; ///< 在设置时间前单独指定的日期。
    AsterTime m_pendingTime; ///< 在设置日期前单独指定的时间。
};
