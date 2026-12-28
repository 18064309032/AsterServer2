#pragma once

#include <chrono>

#include "asterdatetime.h"
#include "calendar/astertradingday.h"

enum class AsterSessionType
{
    Night,
    Day
};

class AsterTradingSession
{
public:
    /**
     * @brief 日盘限当日，夜盘可延至次日，非法区间抛出 std::invalid_argument。
     *
     * @param type 所属时段。
     * @param start 包含的开始时刻。
     * @param end 不包含的结束时刻。
     * @param startDayOffset 开始日偏移。
     * @param endDayOffset 结束日偏移。
     */
    AsterTradingSession(AsterSessionType type, AsterTime start, AsterTime end, int startDayOffset = 0, int endDayOffset = 0);

public:
    /**
     * @brief 读取时段配置。
     *
     * @return 时段类型。
     */
    AsterSessionType type() const;

    /**
     * @brief 读取时段配置。
     *
     * @return 开始时刻。
     */
    AsterTime startTime() const;

    /**
     * @brief 读取时段配置。
     *
     * @return 结束时刻。
     */
    AsterTime endTime() const;

    /**
     * @brief 读取时段配置。
     *
     * @return 开始日偏移。
     */
    int startDayOffset() const;

    /**
     * @brief 读取时段配置。
     *
     * @return 结束日偏移。
     */
    int endDayOffset() const;

    /**
     * @brief 检查单段是否跨日。
     *
     * @return 跨日时为真。
     */
    bool isOvernight() const;

    /**
     * @brief 按当地钟面计算计划时长。
     *
     * @return 未计入时区切换的时长。
     */
    std::chrono::microseconds duration() const;

    /**
     * @brief 按交易日期或夜盘起点计算实际边界。
     *
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 未安排夜盘、时区歧义或日期越界抛出异常。
     */
    AsterDateTime startDateTime(const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

    /**
     * @brief 按交易日期或夜盘起点计算实际边界。
     *
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 未安排夜盘、时区歧义或日期越界抛出异常。
     */
    AsterDateTime endDateTime(const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

    /**
     * @brief 检查日历是否安排本时段。
     *
     * @param day 交易日。
     *
     * @return 日盘或已安排夜盘时为真。
     */
    bool isScheduled(const AsterTradingDay& day) const;

    /**
     * @brief 按左闭右开判断。
     *
     * @param point 待查时间。
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 位于该时段时为真。
     */
    bool contains(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

    /**
     * @brief 判断同一交易日内的实际区间重叠，相接不算重叠。
     *
     * @param other 另一时段。
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 两个区间均有效且有交集时为真。
     */
    bool overlaps(const AsterTradingSession& other, const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

private:
    AsterSessionType m_type; ///< 日盘或夜盘。
    AsterTime m_startTime; ///< 当地开始时刻。
    AsterTime m_endTime; ///< 当地结束时刻。
    int m_startDayOffset; ///< 相对基准日的开始偏移。
    int m_endDayOffset; ///< 相对基准日的结束偏移。
};
