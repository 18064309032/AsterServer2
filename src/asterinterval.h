#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>

/**
 * @brief 保留原始数值和单位的 K 线周期，不负责计算交易日历边界。
 */
class AsterInterval
{
public:
    enum class Unit
    {
        Unknown, ///< 未知单位。
        Second, ///< 秒。
        Minute, ///< 分钟。
        Hour, ///< 小时。
        Day, ///< 日。
        Week, ///< 周。
        Month, ///< 月。
        Quarter, ///< 季度。
        Year ///< 年。
    };

public:
    /**
     * @brief 创建数值为零、单位未知的无效周期。
     */
    AsterInterval() noexcept;

    /**
     * @brief 创建指定周期，参数无效时恢复默认无效状态。
     *
     * @param value 正整数周期数。
     * @param unit 秒至年的周期单位。
     */
    AsterInterval(int value, Unit unit) noexcept;

public:
    /**
     * @brief 检查周期是否可用。
     *
     * @return 数值为正且单位受支持时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 获取周期数值。
     *
     * @return 原单位下的数量，无效时为零。
     */
    int value() const noexcept;

    /**
     * @brief 获取周期单位。
     *
     * @return 原始单位，无效时为 Unknown。
     */
    Unit unit() const noexcept;

    /**
     * @brief 按单位判断是否为日内周期。
     *
     * @return 单位为秒、分钟或小时时为真。
     */
    bool isIntraday() const noexcept;

    /**
     * @brief 判断是否依赖交易日历。
     *
     * @return 单位为日、周、月、季度或年时为真。
     */
    bool isCalendar() const noexcept;

    /**
     * @brief 将固定时长换算为秒。
     *
     * @return 日内周期的秒数，日历周期及无效周期返回零。
     */
    std::int64_t toSeconds() const noexcept;

    /**
     * @brief 将日内周期换算为毫秒。
     *
     * @return 毫秒数，日历周期或无效周期返回零。
     */
    std::int64_t toMilliseconds() const noexcept;

    /**
     * @brief 将日内周期精确换算为分钟。
     *
     * @return 整分钟数，不能精确换算或周期无效时返回零。
     */
    std::int64_t toMinutes() const noexcept;

    /**
     * @brief 将日内周期精确换算为小时。
     *
     * @return 整小时数，不能精确换算或周期无效时返回零。
     */
    std::int64_t toHours() const noexcept;

    /**
     * @brief 判断当前周期是否为指定周期的正整数倍，不检查交易时段对齐。
     *
     * @param other 作为基准的周期。
     *
     * @return 存在正整数倍关系时为真，包括一倍。
     */
    bool isMultipleOf(const AsterInterval& other) const noexcept;

    /**
     * @brief 日内周期按秒比较，月、季度和年按月比较，日和周仅与相同单位比较。
     *
     * @param other 作为基准的周期。
     *
     * @return 正整数倍数，无效、不可比或无法整除时返回零。
     */
    std::int64_t multipleOf(const AsterInterval& other) const noexcept;

    /**
     * @brief 输出正整数和区分大小写的单位后缀。
     *
     * @return 规范周期字符串，无效时返回空串。
     */
    std::string toString() const;

    /**
     * @brief 比较数值和原始单位，不进行时长换算。
     *
     * @param other 待比较的周期。
     *
     * @return 数值与单位均相同时为真。
     */
    bool operator==(const AsterInterval& other) const noexcept;

public:
    /**
     * @brief 创建以秒为单位的周期。
     *
     * @param value 正整数周期数。
     *
     * @return 指定周期，非正数返回无效周期。
     */
    static AsterInterval seconds(int value) noexcept;

    /**
     * @brief 创建以分钟为单位的周期。
     *
     * @param value 正整数周期数。
     *
     * @return 指定周期，非正数返回无效周期。
     */
    static AsterInterval minutes(int value) noexcept;

    /**
     * @brief 创建以小时为单位的周期。
     *
     * @param value 正整数周期数。
     *
     * @return 指定周期，非正数返回无效周期。
     */
    static AsterInterval hours(int value) noexcept;

    /**
     * @brief 创建以日为单位的周期。
     *
     * @param value 正整数周期数。
     *
     * @return 指定周期，非正数返回无效周期。
     */
    static AsterInterval days(int value) noexcept;

    /**
     * @brief 创建以周为单位的周期。
     *
     * @param value 正整数周期数。
     *
     * @return 指定周期，非正数返回无效周期。
     */
    static AsterInterval weeks(int value) noexcept;

    /**
     * @brief 创建以月为单位的周期。
     *
     * @param value 正整数周期数。
     *
     * @return 指定周期，非正数返回无效周期。
     */
    static AsterInterval months(int value) noexcept;

    /**
     * @brief 创建以季度为单位的周期。
     *
     * @param value 正整数周期数。
     *
     * @return 指定周期，非正数返回无效周期。
     */
    static AsterInterval quarters(int value) noexcept;

    /**
     * @brief 创建以年为单位的周期。
     *
     * @param value 正整数周期数。
     *
     * @return 指定周期，非正数返回无效周期。
     */
    static AsterInterval years(int value) noexcept;

    /**
     * @brief 解析十进制正整数及单个单位后缀，允许前导零。
     *
     * @param text 单位限 s、m、h、d、w、M、Q、Y，不接受符号和空白。
     *
     * @return 对应周期，格式错误或超出 int 范围时返回无效周期。
     */
    static AsterInterval fromString(std::string_view text) noexcept;

private:
    /**
     * @brief 将月、季度和年统一为月数以比较倍数。
     *
     * @return 月数，其他单位返回零。
     */
    std::int64_t monthCount() const noexcept;

private:
    int m_value;                ///< 周期数值
    Unit m_unit; ///< 周期单位
};

/**
 * @brief 使用原始数值和单位为周期生成哈希值。
 */
template<>
struct std::hash<AsterInterval>
{
    /**
     * @brief 计算与相等比较一致的哈希值。
     *
     * @param interval 待计算的周期。
     *
     * @return 周期哈希值。
     */
    std::size_t operator()(const AsterInterval& interval) const noexcept;
};
