#pragma once

#include "asterdate.h"

/**
 * @brief 单个交易日及其可选的夜盘开始日期。
 */
class AsterTradingDay
{
public:
    /**
     * @brief 创建无效交易日。
     */
    AsterTradingDay() noexcept;

    /**
     * @brief 创建无夜盘的交易日，日期无效时对象无效。
     *
     * @param date 交易日期。
     */
    explicit AsterTradingDay(const AsterDate& date) noexcept;

    /**
     * @brief 夜盘开始日必须早于交易日。空夜盘日期表示没有夜盘，其他非法组合产生无效对象。
     *
     * @param date 交易日期。
     * @param nightDate 夜盘开始的自然日期。
     */
    AsterTradingDay(const AsterDate& date, const AsterDate& nightDate) noexcept;

public:
    /**
     * @brief 判断交易日记录是否可用。
     *
     * @return 构造时已接受该交易日期及夜盘安排时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 读取业务归属日期。
     *
     * @return 交易日期或无效日期。
     */
    AsterDate date() const noexcept;

    /**
     * @brief 读取夜盘开始所在的自然日期。
     *
     * @return 未安排夜盘时返回无效日期。
     */
    AsterDate nightDate() const noexcept;

    /**
     * @brief 判断日历是否安排夜盘。
     *
     * @return 记录中指定了有效夜盘开始日期时为真。
     */
    bool hasNightSession() const noexcept;

    /**
     * @brief 比较业务日期及夜盘日期。
     *
     * @param other 另一个对象。
     *
     * @return 两项均相同时为真。
     */
    bool operator==(const AsterTradingDay& other) const noexcept;

private:
    AsterDate m_date; ///< 交易日期。
    AsterDate m_nightDate; ///< 夜盘开始日期，无效表示无夜盘。
};
