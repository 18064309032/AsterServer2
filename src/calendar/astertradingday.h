#pragma once

#include <string>

#include "asterdate.h"
#include "asterdatetime.h"

/**
 * @brief 某品种某日期的完整交易安排，对应 calendars 表，包含明确的休市日。
 */
class AsterTradingDay
{
public:
    /**
     * @brief 创建无效日历记录，编码和日期为空，交易日标志为 false，时间节点未设置。
     */
    AsterTradingDay();

    /**
     * @brief 复制日历身份及交易日标志，全部时间节点初始未设置。
     *
     * @param exchangeCode 所属交易所编码，入口负责校验。
     * @param productCode 自定义品种编码，入口负责校验归属。
     * @param calendarDate 安排日期；为交易日时，是全部时段的业务归属日。
     * @param tradingDay 是否为业务交易日，false 明确表示休市，不表示资料未知。
     */
    AsterTradingDay(const std::string& exchangeCode, const std::string& productCode, const AsterDate& calendarDate, bool tradingDay);

public:
    /**
     * @brief 检查身份是否完整，不校验节点，明确休市日也可以有效。
     *
     * @return 两个编码非空且日期有效时为 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 读取所属交易所编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义品种编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 读取本条安排对应的日期。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& calendarDate() const noexcept;

    /**
     * @brief 读取该日期是否为业务交易日。
     *
     * @return 保存的日历标志，不代表自然日全天无交易或盘中实际状态。
     */
    bool isTradingDay() const noexcept;

    /**
     * @brief 读取夜盘集合竞价开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& nightAuctionStart() const noexcept;

    /**
     * @brief 读取夜盘集合竞价撮合开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& nightAuctionMatch() const noexcept;

    /**
     * @brief 读取夜盘连续交易开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& nightOpen() const noexcept;

    /**
     * @brief 读取夜盘收盘时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& nightClose() const noexcept;

    /**
     * @brief 读取日盘集合竞价开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& dayAuctionStart() const noexcept;

    /**
     * @brief 读取日盘集合竞价撮合开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& dayAuctionMatch() const noexcept;

    /**
     * @brief 读取日盘连续交易开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& morningOpen() const noexcept;

    /**
     * @brief 读取上午小节休息开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& morningBreakStart() const noexcept;

    /**
     * @brief 读取上午恢复交易时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& morningBreakEnd() const noexcept;

    /**
     * @brief 读取午间休市开始时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& lunchStart() const noexcept;

    /**
     * @brief 读取下午恢复交易时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& afternoonOpen() const noexcept;

    /**
     * @brief 读取日盘收盘时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& dayClose() const noexcept;

    /**
     * @brief 保存交易日标志，不自动清空已有时间节点。
     *
     * @param tradingDay 是否为业务交易日；休市时所有节点须由入口校验为空。
     */
    void setTradingDay(bool tradingDay) noexcept;

    /**
     * @brief 复制夜盘集合竞价开始时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setNightAuctionStart(const AsterDateTime& time);

    /**
     * @brief 复制夜盘集合竞价撮合开始时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setNightAuctionMatch(const AsterDateTime& time);

    /**
     * @brief 复制夜盘连续交易开始时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setNightOpen(const AsterDateTime& time);

    /**
     * @brief 复制夜盘收盘时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setNightClose(const AsterDateTime& time);

    /**
     * @brief 复制日盘集合竞价开始时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setDayAuctionStart(const AsterDateTime& time);

    /**
     * @brief 复制日盘集合竞价撮合开始时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setDayAuctionMatch(const AsterDateTime& time);

    /**
     * @brief 复制日盘连续交易开始时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setMorningOpen(const AsterDateTime& time);

    /**
     * @brief 复制上午小节休息开始时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setMorningBreakStart(const AsterDateTime& time);

    /**
     * @brief 复制上午恢复交易时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setMorningBreakEnd(const AsterDateTime& time);

    /**
     * @brief 复制午间休市开始时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setLunchStart(const AsterDateTime& time);

    /**
     * @brief 复制下午恢复交易时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setAfternoonOpen(const AsterDateTime& time);

    /**
     * @brief 复制日盘收盘时间，不推算实际日期或补替缺失节点。
     *
     * @param time 实际时间点，未设置状态对应数据库 NULL；成对、顺序及日期归属由入口校验。
     */
    void setDayClose(const AsterDateTime& time);

private:
    std::string m_exchangeCode; ///< 所属交易所编码
    std::string m_productCode; ///< 自定义品种编码
    AsterDate m_calendarDate; ///< 本条安排对应的日期
    bool m_tradingDay; ///< 该日期是否为业务交易日
    AsterDateTime m_nightAuctionStart; ///< 夜盘集合竞价开始时间，默认未设置
    AsterDateTime m_nightAuctionMatch; ///< 夜盘集合竞价撮合开始时间，默认未设置
    AsterDateTime m_nightOpen; ///< 夜盘连续交易开始时间，默认未设置
    AsterDateTime m_nightClose; ///< 夜盘收盘时间，默认未设置
    AsterDateTime m_dayAuctionStart; ///< 日盘集合竞价开始时间，默认未设置
    AsterDateTime m_dayAuctionMatch; ///< 日盘集合竞价撮合开始时间，默认未设置
    AsterDateTime m_morningOpen; ///< 日盘连续交易开始时间，默认未设置
    AsterDateTime m_morningBreakStart; ///< 上午小节休息开始时间，默认未设置
    AsterDateTime m_morningBreakEnd; ///< 上午恢复交易时间，默认未设置
    AsterDateTime m_lunchStart; ///< 午间休市开始时间，默认未设置
    AsterDateTime m_afternoonOpen; ///< 下午恢复交易时间，默认未设置
    AsterDateTime m_dayClose; ///< 日盘收盘时间，默认未设置
};
