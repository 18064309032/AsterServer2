#pragma once

#include <chrono>
#include <cstdint>
#include <string>

#include "asterdatetime.h"

/**
 * @brief 时间轴上的左闭右开区间 [start, end)，端点保留各自的时区表示。
 */
class AsterDateTimeRange
{
public:
    /**
     * @brief 构造两个端点均未设置的无效区间。
     */
    AsterDateTimeRange() noexcept;

    /**
     * @brief 复制实际起止时间，保留原始顺序，跨午夜时须提供正确的结束日期。
     *
     * @param start 包含的起点。
     * @param end 不包含的终点。
     */
    AsterDateTimeRange(const AsterDateTime& start, const AsterDateTime& end);

public:
    /**
     * @brief 检查两个端点是否都未设置。
     *
     * @return 两端均为 null 时返回真。
     */
    bool isNull() const noexcept;

    /**
     * @brief 按实际时间顺序检查端点。
     *
     * @return 两端有效且起点不晚于终点时返回真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断区间是否为零时长。
     *
     * @return 仅有效且两端为同一时刻的区间返回真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 获取起点。
     *
     * @return 区间持有的起点引用。
     */
    const AsterDateTime& start() const noexcept;

    /**
     * @brief 获取终点。
     *
     * @return 区间持有的终点引用。
     */
    const AsterDateTime& end() const noexcept;

    /**
     * @brief 替换起点，保留终点。
     *
     * @param start 新的起点。
     */
    void setStart(const AsterDateTime& start);

    /**
     * @brief 替换终点，保留起点。
     *
     * @param end 新的终点。
     */
    void setEnd(const AsterDateTime& end);

    /**
     * @brief 按左闭右开规则判断指定时刻的归属。
     *
     * @param dateTime 待检查的时刻。
     *
     * @return 区间有效且时刻落在区间内时返回真。
     */
    bool contains(const AsterDateTime& dateTime) const noexcept;

    /**
     * @brief 判断另一区间是否完全包含在当前区间中。
     *
     * @param range 待检查的区间。
     *
     * @return 任一区间无效时返回假，有效空区间是任意有效区间的子集。
     */
    bool contains(const AsterDateTimeRange& range) const noexcept;

    /**
     * @brief 判断两个区间是否重叠。
     *
     * @param range 待比较的区间。
     *
     * @return 两者具有正时长的交集时返回真。
     */
    bool intersects(const AsterDateTimeRange& range) const noexcept;

    /**
     * @brief 判断两个区间是否首尾相接。
     *
     * @param range 待比较的区间。
     *
     * @return 两者均有效、非空且一方终点等于另一方起点时返回真。
     */
    bool isAdjacentTo(const AsterDateTimeRange& range) const noexcept;

    /**
     * @brief 计算区间所含的完整秒数。
     *
     * @return 实际时长向下取整到秒，无效区间返回零。
     */
    std::int64_t durationSecs() const;

    /**
     * @brief 计算两个端点在时间轴上的距离。
     *
     * @return 实际毫秒数，无效区间返回零。
     */
    std::int64_t durationMSecs() const;

    /**
     * @brief 获取标准库毫秒时长。
     *
     * @return 区间时长，无效区间返回零。
     */
    std::chrono::milliseconds duration() const;

    /**
     * @brief 清除两个端点，恢复默认构造状态。
     */
    void clear() noexcept;

    /**
     * @brief 按 [start, end) 输出带毫秒和时区偏移的日期时间。
     *
     * @return 区间文本，无效区间返回空字符串。
     */
    std::string toString() const;

    /**
     * @brief 按两个端点的实际时刻比较，不要求时区表示相同。
     *
     * @param other 待比较的区间。
     *
     * @return 对应端点分别相等时返回真。
     */
    bool operator==(const AsterDateTimeRange& other) const noexcept = default;

private:
    AsterDateTime m_start; ///< 包含的起点。
    AsterDateTime m_end; ///< 不包含的终点。
};
