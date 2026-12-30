#pragma once

#include <string>
#include <vector>

#include "asterdate.h"
#include "asterdatetime.h"
#include "astertradingday.h"
#include "astertradinghours.h"

/**
 * @brief 单一交易所、单一品种的每日安排快照；缺记录表示未知，不推定休市。
 */
class AsterTradingCalendar
{
public:
    /**
     * @brief 复制并排序记录，拒绝无效身份、日期、重复日期和非法每日区间，失败抛出 std::invalid_argument。
     *
     * @param exchangeCode 非空交易所编码。
     * @param productCode 非空品种编码。
     * @param days 包含明确休市日的记录，允许空集合和日期缺口；入口负责节点及当地日期校验。
     */
    AsterTradingCalendar(const std::string& exchangeCode, const std::string& productCode, const std::vector<AsterTradingDay>& days);

public:
    /**
     * @brief 读取交易所编码。
     *
     * @return 内部引用，有效期至对象被赋值或销毁。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取品种编码。
     *
     * @return 内部引用，有效期至对象被赋值或销毁。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 读取全部每日安排，包括明确休市日。
     *
     * @return 按日期升序排列的内部集合引用，有效期至对象被赋值或销毁。
     */
    const std::vector<AsterTradingDay>& days() const noexcept;

    /**
     * @brief 查询指定日期，无效日期抛出 std::invalid_argument。
     *
     * @param date 安排日期。
     *
     * @return 内部记录引用；缺记录返回内部无效对象，均有效至日历被赋值或销毁。
     */
    const AsterTradingDay& day(const AsterDate& date) const;

    /**
     * @brief 查询明确交易日标志，缺记录抛出 std::out_of_range，无效日期抛出 std::invalid_argument。
     *
     * @param date 安排日期。
     *
     * @return 交易日为 true，明确休市日为 false。
     */
    bool isTradingDay(const AsterDate& date) const;

    /**
     * @brief 生成指定日期连续区间，缺记录抛出 std::out_of_range，无效日期抛出 std::invalid_argument。
     *
     * @param date 安排日期。
     *
     * @return 按值返回每日区间，休市日为空集合。
     */
    AsterTradingHours tradingHours(const AsterDate& date) const;

    /**
     * @brief 查询严格早于日期的交易日，不跳过未知日期；内部缺记录抛出 std::out_of_range，无效日期抛出 std::invalid_argument。
     *
     * @param date 查询起点日期。
     *
     * @return 内部记录引用；已知日期范围内无后续结果或集合为空时返回内部无效对象，均有效至日历被赋值或销毁。
     */
    const AsterTradingDay& previousTradingDay(const AsterDate& date) const;

    /**
     * @brief 查询严格晚于日期的交易日，不跳过未知日期；内部缺记录抛出 std::out_of_range，无效日期抛出 std::invalid_argument。
     *
     * @param date 查询起点日期。
     *
     * @return 内部记录引用；已知日期范围内无后续结果或集合为空时返回内部无效对象，均有效至日历被赋值或销毁。
     */
    const AsterTradingDay& nextTradingDay(const AsterDate& date) const;

    /**
     * @brief 偏移交易日；起点无效或休市抛出 std::invalid_argument，必要记录缺失或目标超过已知范围抛出 std::out_of_range。
     *
     * @param date 已知交易日。
     * @param count 有符号交易日数量，零返回起点。
     *
     * @return 内部目标记录引用，有效期至日历被赋值或销毁。
     */
    const AsterTradingDay& addTradingDays(const AsterDate& date, int count) const;

    /**
     * @brief 计算交易日差，端点须为已知交易日；无效日期或休市端点抛出 std::invalid_argument，缺记录抛出 std::out_of_range。
     *
     * @param first 起始交易日。
     * @param last 目标交易日。
     *
     * @return 有符号交易日差，不将休市日计入。
     */
    int tradingDaysTo(const AsterDate& first, const AsterDate& last) const;

    /**
     * @brief 按连续交易实际区间匹配归属，未设置时间或多重命中抛出 std::invalid_argument。
     *
     * @param point 实际时间点。
     *
     * @return 内部命中记录或内部无效对象引用，有效期至日历被赋值或销毁；未命中不证明休市，竞价不参与匹配。
     */
    const AsterTradingDay& resolveTradingDay(const AsterDateTime& point) const;

private:
    std::string m_exchangeCode; ///< 所属交易所编码
    std::string m_productCode;  ///< 自定义品种编码
    std::vector<AsterTradingDay> m_days; ///< 按日期升序排列，包含明确休市日
    AsterTradingDay m_invalidDay; ///< 查询无结果时返回的内部无效对象
};
