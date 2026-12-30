#pragma once

#include <chrono>

#include "asterdatetime.h"

/**
 * @brief 一段日盘或夜盘连续交易区间，保存实际时间，不包含集合竞价阶段。
 */
class AsterTradingSession
{
public:
    enum class Type
    {
        Night,
        Day
    };

public:
    /**
     * @brief 复制类型和实际边界，不校正输入或推算日期，通过 isValid() 判断有效性。
     *
     * @param type 日盘或夜盘。
     * @param start 包含的实际开始时间。
     * @param end 不包含的实际结束时间。
     */
    AsterTradingSession(AsterTradingSession::Type type, const AsterDateTime& start, const AsterDateTime& end);

public:
    /**
     * @brief 读取区间类型。
     *
     * @return 保存的日盘或夜盘类型。
     */
    AsterTradingSession::Type type() const noexcept;

    /**
     * @brief 读取实际开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const AsterDateTime& startTime() const noexcept;

    /**
     * @brief 读取实际结束时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const AsterDateTime& endTime() const noexcept;

    /**
     * @brief 检查类型、两个时间的有效性及边界先后，不限制单段为一天以内。
     *
     * @return 类型合法、两个时间已设置且开始早于结束时为 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 按左闭右开检查时间归属。
     *
     * @param point 待查实际时间。
     *
     * @return 本区间或输入时间无效时为 false，否则返回是否位于区间。
     */
    bool contains(const AsterDateTime& point) const noexcept;

    /**
     * @brief 判断两个实际区间是否重叠，相接不算重叠。
     *
     * @param other 另一区间，不要求类型相同。
     *
     * @return 任一区间无效时为 false，否则返回是否存在交集。
     */
    bool overlaps(const AsterTradingSession& other) const noexcept;

    /**
     * @brief 计算实际经过时长，无效区间抛出 std::invalid_argument。
     *
     * @return 结束减开始的微秒时长。
     */
    std::chrono::microseconds duration() const;

private:
    AsterTradingSession::Type m_type; ///< 日盘或夜盘
    AsterDateTime m_startTime; ///< 实际开始时间，包含该边界
    AsterDateTime m_endTime;   ///< 实际结束时间，不包含该边界
};
