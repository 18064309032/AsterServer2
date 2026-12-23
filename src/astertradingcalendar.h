#pragma once

#include <vector>

#include "astertradingday.h"

/**
 * @brief 闭区间内的完整交易日历。未列出的日期在覆盖范围内视为休市，范围外状态未知。
 */
class AsterTradingCalendar
{
public:
    /**
     * @brief 创建无覆盖范围的无效日历。
     */
    AsterTradingCalendar() noexcept;

    /**
     * @brief 复制并升序排列记录。日期越界、重复交易日、重复夜盘归属或无效记录均使整个日历无效。
     *
     * @param startDate 覆盖起点，含当日。
     * @param endDate 覆盖终点，含当日。
     * @param tradingDays 覆盖范围内全部交易日的记录，允许乱序。
     */
    AsterTradingCalendar(const AsterDate& startDate, const AsterDate& endDate, const std::vector<AsterTradingDay>& tradingDays);

public:
    /**
     * @brief 检查覆盖范围是否有效。
     *
     * @return 完整覆盖一段全休市日期的日历也有效。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查是否没有交易日记录。
     *
     * @return 没有交易日时为真，用 isValid() 区分全休市和无效日历。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 读取包含在覆盖范围内的起点。
     *
     * @return 覆盖边界，无效日历返回无效日期。
     */
    AsterDate startDate() const noexcept;

    /**
     * @brief 读取包含在覆盖范围内的终点。
     *
     * @return 覆盖边界，无效日历返回无效日期。
     */
    AsterDate endDate() const noexcept;

    /**
     * @brief 检查自然日期是否在已知范围内，包含休市日期。
     *
     * @param date 待查询的自然日期。
     *
     * @return 日期在闭区间内时为真。
     */
    bool contains(const AsterDate& date) const noexcept;

    /**
     * @brief 按记录判断是否为交易日。
     *
     * @param date 待查询的自然日期。
     *
     * @return 仅已登记的交易日返回真。
     */
    bool isTradingDay(const AsterDate& date) const noexcept;

    /**
     * @brief 检查已知范围内是否休市。
     *
     * @param date 待查询的自然日期。
     *
     * @return 仅已覆盖且未登记为交易日的日期返回真。
     */
    bool isClosedDay(const AsterDate& date) const noexcept;

    /**
     * @brief 查询交易日是否安排夜盘，不判断具体品种。
     *
     * @param tradingDay 交易日期。
     *
     * @return 存在对应的夜盘开始日时为真。
     */
    bool hasNightSession(const AsterDate& tradingDay) const noexcept;

    /**
     * @brief 按业务日期精确查找记录。
     *
     * @param date 待查询的自然日期。
     *
     * @return 休市或超出覆盖范围时返回无效记录。
     */
    AsterTradingDay tradingDay(const AsterDate& date) const noexcept;

    /**
     * @brief 查询指定交易日对应的夜盘开始日期。
     *
     * @param tradingDay 交易日期。
     *
     * @return 没有记录或无夜盘时返回无效日期。
     */
    AsterDate nightDate(const AsterDate& tradingDay) const noexcept;

    /**
     * @brief 按夜盘开始日反查交易日，允许首个夜盘早于覆盖起点。
     *
     * @param nightDate 夜盘开始的自然日期。
     *
     * @return 没有明确对应关系时返回无效日期。
     */
    AsterDate tradingDayForNight(const AsterDate& nightDate) const noexcept;

    /**
     * @brief 查找严格早于指定日期的最近交易日。
     *
     * @param date 待查询的自然日期。
     *
     * @return 起点或结果超出覆盖范围时返回无效日期。
     */
    AsterDate previousTradingDay(const AsterDate& date) const noexcept;

    /**
     * @brief 查找严格晚于指定日期的最近交易日。
     *
     * @param date 待查询的自然日期。
     *
     * @return 起点或结果超出覆盖范围时返回无效日期。
     */
    AsterDate nextTradingDay(const AsterDate& date) const noexcept;

    /**
     * @brief 正负步数均不计起点，休市日也可以作为起点。零步保持原日期。
     *
     * @param date 待查询的自然日期。
     * @param days 有符号交易日数。
     *
     * @return 起点或结果超出覆盖范围时返回无效日期。
     */
    AsterDate addTradingDays(const AsterDate& date, int days) const noexcept;

    /**
     * @brief 正向统计 (from, to]，反向交换端点后取负值。
     *
     * @param from 起始自然日。
     * @param to 结束自然日。
     *
     * @return 任一端点未覆盖时返回零，需要区分未知时先调用 contains()。
     */
    int tradingDaysTo(const AsterDate& from, const AsterDate& to) const noexcept;

    /**
     * @brief 读取全部交易日。
     *
     * @return 按交易日期升序排列的只读引用，使用期间对象必须存活且未被重新赋值。
     */
    const std::vector<AsterTradingDay>& tradingDays() const noexcept;

    /**
     * @brief 复制闭区间内的交易日，不截取部分覆盖的请求。
     *
     * @param from 起始自然日。
     * @param to 结束自然日。
     *
     * @return 区间反向、覆盖不足或区间内没有交易日时返回空列表。
     */
    std::vector<AsterTradingDay> tradingDays(const AsterDate& from, const AsterDate& to) const;

    /**
     * @brief 比较覆盖范围及完整交易日记录。
     *
     * @param other 另一个对象。
     *
     * @return 边界与各日夜盘安排全部相同时为真。
     */
    bool operator==(const AsterTradingCalendar& other) const noexcept;

private:
    AsterDate m_startDate; ///< 覆盖起点。
    AsterDate m_endDate; ///< 覆盖终点。
    std::vector<AsterTradingDay> m_tradingDays; ///< 按日期升序排列的交易日。
};
