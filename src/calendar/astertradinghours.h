#pragma once

#include <vector>

#include "calendar/astertradingsession.h"

class AsterTradingHours
{
public:
    /**
     * @brief 排序并拒绝空配置或同类重叠时段，失败抛出 std::invalid_argument。
     *
     * @param sessions 按值接收并持有时段集合。
     */
    explicit AsterTradingHours(std::vector<AsterTradingSession> sessions);

public:
    /**
     * @brief 读取排序后的全部时段。
     *
     * @return 只读借用，随当前对象失效。
     */
    const std::vector<AsterTradingSession>& sessions() const;

    /**
     * @brief 统计计划时段。
     *
     * @return 时段数量。
     */
    std::size_t sessionCount() const;

    /**
     * @brief 检查品种是否配置夜盘。
     *
     * @return 有夜盘配置时为真。
     */
    bool hasNightSession() const;

    /**
     * @brief 查询指定交易日的计划时段。
     *
     * @param point 待查时间点。
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 借用当前对象内的时段，未命中为空指针。
     */
    const AsterTradingSession* sessionAt(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

    /**
     * @brief 仅检查计划时间，不代表柜台允许交易。
     *
     * @param point 待查时间点。
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 位于计划交易时段时为真。
     */
    bool contains(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

    /**
     * @brief 查询当日有效边界。
     *
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 首次开盘时间，无有效时段时抛出 std::logic_error。
     */
    AsterDateTime firstOpenTime(const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

    /**
     * @brief 查询当日有效边界。
     *
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 末次收盘时间，无有效时段时抛出 std::logic_error。
     */
    AsterDateTime lastCloseTime(const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

    /**
     * @brief 查找严格晚于给定时间的下一开盘或收盘。
     *
     * @param point 待查时间点。
     * @param day 交易日。
     * @param zone 交易所时区。
     * @param boundary 成功时写入边界，失败时保持不变。
     *
     * @return 本交易日存在后续边界时为真。
     */
    bool nextBoundary(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone, AsterDateTime& boundary) const;

    /**
     * @brief 计算实际时长并验证当日区间顺序，冲突抛出 std::invalid_argument。
     *
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 排除休市的时长。
     */
    std::chrono::microseconds tradingDuration(const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

    /**
     * @brief 累计已交易时长，实际时段重叠或倒置抛出 std::invalid_argument。
     *
     * @param point 待查时间点。
     * @param day 交易日。
     * @param zone 交易所时区。
     *
     * @return 开盘前为零，收盘后为全天时长。
     */
    std::chrono::microseconds elapsedTradingDuration(const AsterDateTime& point, const AsterTradingDay& day, const std::chrono::time_zone& zone) const;

private:
    /**
     * @brief 按业务日内时序排序。
     *
     * @param left 左时段。
     * @param right 右时段。
     *
     * @return 左时段更早时为真。
     */
    static bool startsBefore(const AsterTradingSession& left, const AsterTradingSession& right);

private:
    std::vector<AsterTradingSession> m_sessions; ///< 按夜盘、日盘及各自开始时刻排序。
};
