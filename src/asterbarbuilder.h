#pragma once

#include <string>

#include "asterbar.h"
#include "asterinstrument.h"
#include "asterinterval.h"
#include "astertick.h"
#include "astertradingcalendar.h"
#include "astertradinghours.h"

/**
 * @brief 单合约日内及交易日 K 线合成器。
 *
 * 按同一时区的行情时间顺序输入。日内周期左闭右开，未配置时段时按自然日对齐。
 * 一日线需要交易时段。配置日历时以指定夜盘日期为准，否则仅纳入实际观测到的夜盘。
 * 多日线以日历首个交易日为分组起点，无日历时从公元元年起按自然日分组。
 * 周从周一开始，月、季、年按自然边界分组。配置日历时以覆盖范围内的交易日为准。
 * 长周期 tradingDate 为最后一笔输入所属交易日。
 * reset 保留时段和日历，clear 清除所有配置。
 * 首笔快照建立累计基准。跨周期不补空线，跨交易日重新建立基准。
 */
class AsterBarBuilder
{
    friend class AsterBarBuilderGroup; // 组内试算未提交时，统一更新各周期的操作结果。

public:
    enum class Status
    {
        Rejected,  ///< 输入无效或不符合合成条件。
        Ignored,   ///< 快照未发生与合成相关的变化。
        Started,   ///< 新 K 线开始形成。
        Updated,   ///< 当前 K 线已更新。
        Completed  ///< 上一根 K 线完成，同时开始下一根。
    };

public:
    /**
     * @brief 创建等待配置周期的合成器。
     */
    AsterBarBuilder();

    /**
     * @brief 按周期创建，首笔有效行情自动绑定合约。
     *
     * @param interval 不超过 24 小时的日内周期或日历周期。
     */
    explicit AsterBarBuilder(const AsterInterval& interval);

    /**
     * @brief 创建指定合约的合成器，参数无效时保持未配置状态。
     *
     * @param instrumentCode 内部合约编码。
     * @param interval 不超过 24 小时的日内周期或日历周期。
     */
    AsterBarBuilder(const std::string& instrumentCode, const AsterInterval& interval);

    /**
     * @brief 创建指定合约的合成器，参数无效时保持未配置状态。
     *
     * @param instrument 取其内部编码的合约。
     * @param interval 不超过 24 小时的日内周期或日历周期。
     */
    AsterBarBuilder(const AsterInstrument& instrument, const AsterInterval& interval);

public:
    /**
     * @brief 读取绑定的合约编码。
     *
     * @return 对象持有的引用，未绑定时为空，重新配置后需重新获取。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 绑定不含空白和控制字符的合约编码。
     *
     * @param instrumentCode 内部合约编码。
     *
     * @return 设置成功返回 true，参数无效或已接收行情时返回 false。
     */
    bool setInstrumentCode(const std::string& instrumentCode);

    /**
     * @brief 按合约绑定编码。
     *
     * @param instrument 取其内部编码的合约。
     *
     * @return 设置成功返回 true，参数无效或已接收行情时返回 false。
     */
    bool setInstrument(const AsterInstrument& instrument);

    /**
     * @brief 读取合成周期。
     *
     * @return 周期副本。
     */
    AsterInterval interval() const noexcept;

    /**
     * @brief 设置合成周期。
     *
     * @param interval 不超过 24 小时的日内周期或日历周期。
     *
     * @return 设置成功返回 true，参数无效或已接收行情时返回 false。
     */
    bool setInterval(const AsterInterval& interval);

    /**
     * @brief 读取日盘与夜盘时段。
     *
     * @return 对象持有的只读配置，未设置时为空。
     */
    const AsterTradingHours& tradingHours() const noexcept;

    /**
     * @brief 复制时段配置。日内线从各时段起点对齐，在该段结束时截断。
     *
     * @param hours 有效交易时段。
     *
     * @return 成功返回 true，配置无效或已接收行情时返回 false。
     */
    bool setTradingHours(const AsterTradingHours& hours);

    /**
     * @brief 读取交易日和对应夜盘日期。
     *
     * @return 对象持有的只读日历，未设置时为空。
     */
    const AsterTradingCalendar& tradingCalendar() const noexcept;

    /**
     * @brief 复制交易日历，拒绝日历未收录的交易日及不匹配的夜盘日期。
     *
     * @param calendar 有效交易日历。
     *
     * @return 成功返回 true，日历无效或已接收行情时返回 false。
     */
    bool setTradingCalendar(const AsterTradingCalendar& calendar);

    /**
     * @brief 获取下一次更新的累计基准。
     *
     * @return 最近接收的行情快照，无基准时返回空对象。
     */
    AsterTick previousTick() const;

    /**
     * @brief 在首笔输入前设置累计基准，不生成 K 线。
     *
     * @param tick 包含有效最新价的行情快照。
     *
     * @return 设置成功返回 true，参数无效或已接收行情时返回 false。
     */
    bool setPreviousTick(const AsterTick& tick);

    /**
     * @brief 判断是否已建立累计基准。
     *
     * @return 已建立时返回 true。
     */
    bool hasPreviousTick() const noexcept;

    /**
     * @brief 拒绝乱序及同日累计回退，已封闭时段内的新行情仅推进累计基准。
     *
     * @param tick 包含有效最新价的行情快照。
     *
     * @return 跨周期时返回 Completed，同时创建新线；重复或已封闭时段的快照返回 Ignored。
     */
    Status update(const AsterTick& tick);

    /**
     * @brief 汇总已完成且按时间递增的较小周期 K 线，reset 前不可切换来源周期或混用 Tick。
     *
     * @param bar 完整落在目标周期中的源 K 线。
     *
     * @return 无效、重叠或跨界时返回 Rejected，重复输入返回 Ignored，产生完成线时返回 Completed。
     */
    Status update(const AsterBar& bar);

    /**
     * @brief 立即完成当前 K 线，禁止重新打开该周期。
     *
     * @return 仅本次产生完成线时返回 true。
     */
    bool finish();

    /**
     * @brief 到达结束边界后完成当前 K 线。
     *
     * @param dateTime 用于判断的时刻。
     *
     * @return 仅本次产生完成线时返回 true。
     */
    bool finish(const AsterDateTime& dateTime);

    /**
     * @brief 查询本周期最近一次更新或结束的结果，初始化及重置后为 Ignored。
     *
     * @return Completed 表示刚完成一根线，是否同时开启新线由 hasCurrentBar() 判断。
     */
    Status status() const noexcept;

    /**
     * @brief 获取正在形成的 K 线。
     *
     * @return 独立快照，不存在时返回空对象。
     */
    AsterBar currentBar() const;

    /**
     * @brief 获取本次 update 或 finish 刚完成的 K 线。
     *
     * @return 独立快照，不存在时返回空对象。
     */
    AsterBar completedBar() const;

    /**
     * @brief 获取最近完成的 K 线，下一次更新不会清除该记录。
     *
     * @return 最近一根完成线的副本，无记录时为空。
     */
    AsterBar lastBar() const;

    /**
     * @brief 将 Completed 清为 Ignored，保留其他状态、最近完成线与合成进度。
     */
    void clearCompletedBar() noexcept;

    /**
     * @brief 获取最近接收的行情交易日。
     *
     * @return 未接收时返回无效日期。
     */
    AsterDate tradingDate() const;

    /**
     * @brief 获取当前 K 线的开始时间。
     *
     * @return 无当前线时返回无效时刻。
     */
    AsterDateTime startTime() const;

    /**
     * @brief 获取当前 K 线的结束时间（不含）。
     *
     * @return 无当前线时返回无效时刻。
     */
    AsterDateTime endTime() const;

    /**
     * @brief 检查合成周期，日线还需配置交易时段。
     *
     * @return 满足条件时返回 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断是否尚未接收行情或设置基准。
     *
     * @return 满足条件时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 判断是否存在正在形成的 K 线。
     *
     * @return 满足条件时返回 true。
     */
    bool hasCurrentBar() const noexcept;

    /**
     * @brief 判断本次操作是否有完成线。
     *
     * @return 满足条件时返回 true。
     */
    bool hasCompletedBar() const noexcept;

    /**
     * @brief 判断是否已有完成记录。
     *
     * @return 存在最近完成线时返回 true。
     */
    bool hasLastBar() const noexcept;

    /**
     * @brief 判断时刻是否落在当前 K 线内。
     *
     * @param dateTime 用于判断的时刻。
     *
     * @return 位于当前线内且处于交易时段时返回 true。
     */
    bool contains(const AsterDateTime& dateTime) const;

    /**
     * @brief 清除行情基准及 K 线，保留周期和合约绑定。
     */
    void reset();

    /**
     * @brief 清除所有配置与合成状态。
     */
    void clear();

private:
    /**
     * @brief 检查周期、合约和最新价。
     *
     * @param tick 包含有效最新价的行情快照。
     *
     * @return 行情可参与合成时返回 true。
     */
    bool accepts(const AsterTick& tick) const;

    /**
     * @brief 计算日历周期覆盖的首末日期。
     *
     * @param interval 日历周期。
     * @param date 所属交易日。
     * @param first 输出首日。
     * @param last 输出末日。
     *
     * @return 能定位有效周期时返回 true。
     */
    bool periodDates(const AsterInterval& interval, const AsterDate& date, AsterDate& first, AsterDate& last) const;

    /**
     * @brief 计算输入时刻所在的目标周期。
     *
     * @param interval 目标周期。
     * @param time 输入时刻。
     * @param date 交易日。
     * @param start 输出起点。
     * @param end 输出不含的终点。
     *
     * @return 输入属于有效周期时返回 true。
     */
    bool periodBounds(const AsterInterval& interval, const AsterDateTime& time, const AsterDate& date,
                      AsterDateTime& start, AsterDateTime& end) const;

    /**
     * @brief 累加价格、增量成交和期末字段。
     *
     * @param input 已换算为增量的行情或源 K 线。
     * @param start 目标起点。
     * @param end 目标终点。
     *
     * @return 本次合成结果，拒绝时保留原有进度。
     */
    Status aggregate(const AsterBar& input, const AsterDateTime& start, const AsterDateTime& end);

    /**
     * @brief 校验行情时刻的交易日归属，获取该时段或交易日的起止边界。
     *
     * @param interval 用于区分日内时段与完整交易日的周期。
     * @param time 行情实际时刻。
     * @param date 交易日。
     * @param start 输出起点。
     * @param end 输出不含的终点。
     *
     * @return 时刻落在有效交易时段内时返回 true。
     */
    bool tradingBounds(const AsterInterval& interval, const AsterDateTime& time, const AsterDate& date,
                       AsterDateTime& start, AsterDateTime& end) const;

    /**
     * @brief 比较参与合成的快照字段，忽略接收时间与盘口。
     *
     * @param tick 包含有效最新价的行情快照。
     *
     * @return 与上一笔相同时返回 true。
     */
    bool isDuplicate(const AsterTick& tick) const;

private:
    /**
     * @brief 比较允许缺失的数值。
     *
     * @param left 上一笔数值。
     * @param right 本次数值。
     *
     * @return 数值相等或均缺失时返回 true。
     */
    static bool sameAmount(double left, double right);

private:
    std::string m_instrumentCode; ///< 绑定的内部合约编码。
    AsterInterval m_interval;     ///< 目标合成周期。

    AsterTradingHours m_tradingHours;       ///< 日盘与夜盘时段。
    AsterTradingCalendar m_tradingCalendar; ///< 交易日与夜盘日期映射。

    AsterTick m_previousTick;     ///< 累计成交量、成交额和顺序校验基准。
    AsterBar m_previousBar;       ///< 上次接受的源 K 线，用于模式、顺序和重复校验。
    AsterBar m_currentBar;        ///< 正在形成的 K 线。
    AsterBar m_lastBar;           ///< 最近完成的 K 线。
    Status m_status;    ///< 本周期最近一次合成操作的结果。
};
