#pragma once

#include <chrono>
#include <string>
#include <vector>

#include "asterdate.h"
#include "asterdatetime.h"
#include "astertradingday.h"
#include "astertradingsession.h"

/**
 * @brief 某品种某一天的连续交易区间快照，不包含集合竞价，不代表实际报单许可。
 */
class AsterTradingHours
{
public:
    /**
     * @brief 复制身份并生成实际区间，不借用 day；无效、缺失边界或重叠抛出 std::invalid_argument。
     *
     * @param day 已由资料入口校验身份、竞价节点和交易所当地日期归属的完整安排。
     * 休市日必须无任何时间节点；交易日须能生成至少一个连续交易区间。
     */
    explicit AsterTradingHours(const AsterTradingDay& day);

public:
    /**
     * @brief 读取所属交易所编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义品种编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 读取每日安排日期。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const AsterDate& calendarDate() const noexcept;

    /**
     * @brief 读取业务交易日标志。
     *
     * @return 明确的交易或休市标志，不表示自然日全天状态。
     */
    bool isTradingDay() const noexcept;

    /**
     * @brief 读取按实际开始时间升序排列的连续交易区间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁。
     */
    const std::vector<AsterTradingSession>& sessions() const noexcept;

    /**
     * @brief 读取连续区间数量。
     *
     * @return 休市日为零。
     */
    std::size_t sessionCount() const noexcept;

    /**
     * @brief 检查当日是否存在夜盘连续交易区间。
     *
     * @return 存在夜盘区间时为 true。
     */
    bool hasNightSession() const noexcept;

    /**
     * @brief 按左闭右开查找区间，point 未设置时抛出 std::invalid_argument。
     *
     * @param point 待查实际时间。
     *
     * @return 未命中为空指针；命中时借用内部区间，有效期至对象被赋值或销毁。
     */
    const AsterTradingSession* sessionAt(const AsterDateTime& point) const;

    /**
     * @brief 判断是否处于连续交易时间，point 未设置时抛出 std::invalid_argument。
     *
     * @param point 待查实际时间。
     *
     * @return 命中连续交易区间时为 true。
     */
    bool contains(const AsterDateTime& point) const;

    /**
     * @brief 读取首次连续交易开盘时间。
     *
     * @return 休市日返回未设置时间。
     */
    AsterDateTime firstOpenTime() const;

    /**
     * @brief 读取最后一次连续交易收盘时间。
     *
     * @return 休市日返回未设置时间。
     */
    AsterDateTime lastCloseTime() const;

    /**
     * @brief 查找严格晚于 point 的下一开闭边界，point 未设置时抛出 std::invalid_argument。
     *
     * @param point 待查实际时间。
     * @param boundary 成功时写入边界，失败或输入无效时保持不变。
     *
     * @return 找到时为 true，否则为 false。
     */
    bool nextBoundary(const AsterDateTime& point, AsterDateTime& boundary) const;

    /**
     * @brief 累计全部连续交易区间的实际时长，不包括休息和竞价。
     *
     * @return 全天交易时长，休市日为零。
     */
    std::chrono::microseconds tradingDuration() const;

    /**
     * @brief 累计至 point 的交易时长，point 未设置时抛出 std::invalid_argument。
     *
     * @param point 待查实际时间。
     *
     * @return 开盘前为零、休息时暂停累计、收盘后为全天时长；休市日为零。
     */
    std::chrono::microseconds elapsedTradingDuration(const AsterDateTime& point) const;

private:
    std::string m_exchangeCode; ///< 所属交易所编码
    std::string m_productCode;  ///< 自定义品种编码
    AsterDate m_calendarDate;   ///< 每日安排对应日期
    bool m_tradingDay;         ///< 是否为业务交易日
    std::vector<AsterTradingSession> m_sessions; ///< 按实际开始时间升序排列的连续交易区间
};
