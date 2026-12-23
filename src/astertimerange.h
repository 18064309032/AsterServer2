#pragma once

#include <chrono>
#include <string>
#include <string_view>

#include "astertime.h"

/**
 * @brief 每日重复的左闭右开时间区间 [start, end)，不含日期、时区或交易日规则。
 */
class AsterTimeRange
{
public:
    /**
     * @brief 构造两个端点均未设置的无效区间。
     */
    AsterTimeRange() noexcept;

    /**
     * @brief 保存两个端点。起点晚于终点时跨午夜，相同时为空区间。
     *
     * @param start 包含的开始时间。
     * @param end 不包含的结束时间。
     */
    AsterTimeRange(const AsterTime& start, const AsterTime& end) noexcept;

public:
    /**
     * @brief 检查区间是否尚未设置任何端点。
     *
     * @return 两个端点均为空时为真。
     */
    bool isNull() const noexcept;

    /**
     * @brief 检查两个端点。
     *
     * @return 两个端点都有效时为真，包括有效空区间。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断区间是否为有效的零长度区间。
     *
     * @return 仅两端有效且相同时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 读取起点。
     *
     * @return 保存的起点，可能无效。
     */
    AsterTime start() const noexcept;

    /**
     * @brief 读取终点。
     *
     * @return 保存的终点，可能无效。
     */
    AsterTime end() const noexcept;

    /**
     * @brief 更新起点，允许分步设置端点。
     *
     * @param start 包含的开始时间。
     */
    void setStart(const AsterTime& start) noexcept;

    /**
     * @brief 更新终点，允许分步设置端点。
     *
     * @param end 不包含的结束时间。
     */
    void setEnd(const AsterTime& end) noexcept;

    /**
     * @brief 判断终点是否位于次日。
     *
     * @return 有效区间的终点早于起点时为真。
     */
    bool crossesMidnight() const noexcept;

    /**
     * @brief 按左闭右开规则判断时刻归属。
     *
     * @param time 待判断的日内时刻。
     *
     * @return 时刻和区间都有效且时刻在区间内时为真。
     */
    bool contains(const AsterTime& time) const noexcept;

    /**
     * @brief 检查整个目标区间是否被覆盖，包括跨午夜的部分。
     *
     * @param range 待比较区间。
     *
     * @return 任一无效时为假。所有有效区间均包含空区间。
     */
    bool contains(const AsterTimeRange& range) const noexcept;

    /**
     * @brief 检查两个区间是否有共同的时刻。
     *
     * @param range 待比较区间。
     *
     * @return 无效、为空或仅端点相接时为假。
     */
    bool intersects(const AsterTimeRange& range) const noexcept;

    /**
     * @brief 检查区间是否首尾相接且没有重叠。
     *
     * @param range 待比较区间。
     *
     * @return 两个非空有效区间相邻时为真。
     */
    bool isAdjacentTo(const AsterTimeRange& range) const noexcept;

    /**
     * @brief 计算完整秒数，舍去不足一秒的余量。
     *
     * @return 区间长度，无效时返回零。
     */
    int durationSecs() const noexcept;

    /**
     * @brief 计算钟面毫秒差，跨午夜时加一天。
     *
     * @return 区间长度，无效时返回零。
     */
    int durationMSecs() const noexcept;

    /**
     * @brief 以标准库时长表示区间长度。
     *
     * @return 毫秒精度的钟面时长，无效时为零。
     */
    std::chrono::milliseconds duration() const noexcept;

    /**
     * @brief 按 HH:mm:ss-HH:mm:ss 输出，不显示毫秒。
     *
     * @return 无效时返回空串。
     */
    std::string toString() const;

    /**
     * @brief 两端使用同一种格式，以短横线连接。
     *
     * @param format 单个端点的 AsterTime 格式。
     *
     * @return 区间无效或端点输出为空时返回空串。
     */
    std::string toString(std::string_view format) const;

    /**
     * @brief 按顺序比较两个端点。
     *
     * @param other 另一个区间。
     *
     * @return 对应端点分别相等时为真。
     */
    bool operator==(const AsterTimeRange& other) const noexcept;

public:
    /**
     * @brief 解析 HH:mm:ss-HH:mm:ss。
     *
     * @param text 完整区间文本。
     *
     * @return 任一端点解析失败时返回未设置的区间。
     */
    static AsterTimeRange fromString(std::string_view text);

    /**
     * @brief 使用相同格式解析两端，跳过端点格式中自带的短横线。
     *
     * @param text 完整区间文本。
     * @param format 单个端点的 AsterTime 格式。
     *
     * @return 分隔符缺失或任一端点非法时返回未设置的区间。
     */
    static AsterTimeRange fromString(std::string_view text, std::string_view format);

private:
    static constexpr int m_msecsPerDay = 86400000; ///< 日内循环的毫秒数。

    AsterTime m_start; ///< 包含的起点。
    AsterTime m_end; ///< 不包含的终点。
};
