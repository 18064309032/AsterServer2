#pragma once

#include "asterdate.h"

class AsterTradingDay
{
public:
    /**
     * @brief 创建不安排夜盘的交易日。
     *
     * @param date 交易日期。
     */
    explicit AsterTradingDay(AsterDate date);
    /**
     * @brief 夜盘开始日必须早于交易日，否则抛出 std::invalid_argument。
     *
     * @param date 交易日期。
     * @param nightDate 夜盘开始日期。
     */
    AsterTradingDay(AsterDate date, AsterDate nightDate);

public:
    /**
     * @brief 读取交易日期。
     *
     * @return 交易日期。
     */
    AsterDate date() const;

    /**
     * @brief 读取夜盘起点，未安排夜盘时抛出 std::logic_error。
     *
     * @return 夜盘开始的自然日期。
     */
    AsterDate nightDate() const;

    /**
     * @brief 仅判断日历安排，不代表品种开市。
     *
     * @return 安排夜盘时为真。
     */
    bool hasNightSession() const;

private:
    AsterDate m_date; ///< 交易日期。
    int m_nightLeadDays; ///< 夜盘起点早于交易日的自然日数，零表示不安排夜盘。
};
