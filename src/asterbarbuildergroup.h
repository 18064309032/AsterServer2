#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "asterbar.h"
#include "asterbarbuilder.h"
#include "asterinstrument.h"
#include "asterinterval.h"
#include "astertick.h"
#include "astertradingcalendar.h"
#include "astertradinghours.h"

/**
 * @brief 单合约多周期 K 线合成器。各周期独立合成，同步接收行情。
 *
 * 按同一时区的行情时间顺序输入。日内周期左闭右开，未配置时段时按自然日对齐。
 * 一日线需要交易时段。配置日历时以指定夜盘日期为准，否则仅纳入实际观测到的夜盘。
 * 多日线以日历首个交易日为分组起点，无日历时从公元元年起按自然日分组。
 * 周从周一开始，月、季、年按自然边界分组。配置日历时以覆盖范围内的交易日为准。
 * 长周期 tradingDate 为最后一笔输入所属交易日。
 * reset 保留时段和日历，clear 清除所有配置。
 * 首笔行情仅建立累计量基准，跨交易日重建基准，跳过无行情的周期。
 * 日内按时长升序，随后按日、周、月、季、年及数值排序。
 * 单项查询缺失时返回空对象，集合只包含存在的记录。查询快照由调用方持有。
 */
class AsterBarBuilderGroup
{
public:
    /**
     * @brief 创建未配置的合成器。
     */
    AsterBarBuilderGroup();

    /**
     * @brief 绑定合约，等待添加周期。
     *
     * @param instrumentCode 内部合约编码。
     */
    explicit AsterBarBuilderGroup(const std::string& instrumentCode);

    /**
     * @brief 绑定合约，等待添加周期。
     *
     * @param instrument 提供内部编码的合约。
     */
    explicit AsterBarBuilderGroup(const AsterInstrument& instrument);

    /**
     * @brief 绑定合约和周期，配置无效时保持未配置状态。
     *
     * @param instrumentCode 内部合约编码。
     * @param intervals 不重复的周期集合。
     */
    AsterBarBuilderGroup(const std::string& instrumentCode, const std::vector<AsterInterval>& intervals);

    /**
     * @brief 绑定合约和周期，配置无效时保持未配置状态。
     *
     * @param instrument 提供内部编码的合约。
     * @param intervals 不重复的周期集合。
     */
    AsterBarBuilderGroup(const AsterInstrument& instrument, const std::vector<AsterInterval>& intervals);

public:
    /**
     * @brief 读取合约编码。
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
     * @param instrument 提供内部编码的合约。
     *
     * @return 设置成功返回 true，参数无效或已接收行情时返回 false。
     */
    bool setInstrument(const AsterInstrument& instrument);

    /**
     * @brief 新增周期，从下一笔有效行情开始合成。
     *
     * @param interval 目标周期。
     *
     * @return 成功返回 true，周期无效或已存在时返回 false。
     */
    bool addInterval(const AsterInterval& interval);

    /**
     * @brief 批量新增周期，保留原周期状态。
     *
     * @param intervals 不重复的周期集合。
     *
     * @return 非空且全部新增成功时返回 true，失败时不修改配置。
     */
    bool addIntervals(const std::vector<AsterInterval>& intervals);

    /**
     * @brief 替换周期集合，保留交集状态，空集合清除全部周期。
     *
     * @param intervals 不重复的周期集合。
     *
     * @return 成功返回 true，无效或重复时返回 false 且不改变原配置。
     */
    bool setIntervals(const std::vector<AsterInterval>& intervals);

    /**
     * @brief 移除周期及对应记录，移除最后一个周期时清除基准。
     *
     * @param interval 目标周期。
     *
     * @return 找到并移除时返回 true。
     */
    bool removeInterval(const AsterInterval& interval);

    /**
     * @brief 按数值和单位判断周期是否存在。
     *
     * @param interval 目标周期。
     *
     * @return 已配置时返回 true。
     */
    bool containsInterval(const AsterInterval& interval) const noexcept;

    /**
     * @brief 获取全部周期。
     *
     * @return 按组内周期顺序排列的副本。
     */
    std::vector<AsterInterval> intervals() const;

    /**
     * @brief 统计已配置的周期。
     *
     * @return 周期数量。
     */
    std::size_t intervalCount() const noexcept;

    /**
     * @brief 清除全部周期、行情基准和 K 线，保留合约。
     */
    void clearIntervals();

    /**
     * @brief 获取指定周期的只读构建器。
     *
     * @param interval 目标周期。
     *
     * @return 组内借用指针，未配置时为空。重设配置或增删周期后需重新获取。
     */
    const AsterBarBuilder* builder(const AsterInterval& interval) const noexcept;

    /**
     * @brief 按周期顺序访问全部构建器。
     *
     * @return 由组持有的只读容器引用，配置变更后需重新获取元素引用。
     */
    const std::vector<AsterBarBuilder>& builders() const noexcept;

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
     * @brief 获取下一次更新使用的累计基准。
     *
     * @return 最近接受的行情副本，无基准时为空。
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
     * @brief 检查累计基准。
     *
     * @return 已有基准时返回 true。
     */
    bool hasPreviousTick() const noexcept;

    /**
     * @brief 同步推进所有周期，单个周期的本次结果通过对应构建器的 status() 查询。
     *
     * @param tick 包含有效最新价的行情快照。
     *
     * @return 拒绝或忽略时保留合成进度，成功时按 Completed、Started、Updated 的顺序取最高优先级。
     */
    AsterBarBuilder::Status update(const AsterTick& tick);

    /**
     * @brief 汇总已完成且按时间递增的较小周期 K 线，reset 前不可切换来源周期或混用 Tick。
     *
     * @param bar 完整落在目标周期中的源 K 线。
     *
     * @return 无效、重叠或跨界时返回 Rejected，重复输入返回 Ignored，产生完成线时返回 Completed。
     */
    AsterBarBuilder::Status update(const AsterBar& bar);

    /**
     * @brief 查询指定周期正在形成的 K 线。
     *
     * @param interval 目标周期。
     *
     * @return 独立快照，无记录时为空。
     */
    AsterBar currentBar(const AsterInterval& interval) const;

    /**
     * @brief 查询正在形成的 K 线。
     *
     * @return 按周期排列的快照集合。
     */
    std::vector<AsterBar> currentBars() const;

    /**
     * @brief 批量查询正在形成的 K 线。
     *
     * @param intervals 目标周期，空集合表示不查询任何周期。
     *
     * @return 按首次出现顺序返回独立快照，跳过重复、未配置及无对应记录的周期。
     */
    std::vector<AsterBar> currentBars(const std::vector<AsterInterval>& intervals) const;

    /**
     * @brief 判断指定周期是否有正在形成的 K 线。
     *
     * @param interval 目标周期。
     *
     * @return 存在时返回 true。
     */
    bool hasCurrentBar(const AsterInterval& interval) const noexcept;

    /**
     * @brief 判断是否有正在形成的 K 线。
     *
     * @return 至少存在一根时返回 true。
     */
    bool hasCurrentBars() const noexcept;

    /**
     * @brief 统计正在形成的 K 线。
     *
     * @return 匹配的周期数量。
     */
    std::size_t currentBarCount() const noexcept;

    /**
     * @brief 查询指定周期本次 update 或 finish 刚完成的 K 线。
     *
     * @param interval 目标周期。
     *
     * @return 独立快照，无记录时为空。
     */
    AsterBar completedBar(const AsterInterval& interval) const;

    /**
     * @brief 查询本次 update 或 finish 刚完成的 K 线。
     *
     * @return 按周期排列的快照集合。
     */
    std::vector<AsterBar> completedBars() const;

    /**
     * @brief 批量查询本次 update 或 finish 刚完成的 K 线。
     *
     * @param intervals 目标周期，空集合表示不查询任何周期。
     *
     * @return 按首次出现顺序返回独立快照，跳过重复、未配置及无对应记录的周期。
     */
    std::vector<AsterBar> completedBars(const std::vector<AsterInterval>& intervals) const;

    /**
     * @brief 判断指定周期是否有本次 update 或 finish 刚完成的 K 线。
     *
     * @param interval 目标周期。
     *
     * @return 存在时返回 true。
     */
    bool hasCompletedBar(const AsterInterval& interval) const noexcept;

    /**
     * @brief 判断是否有本次 update 或 finish 刚完成的 K 线。
     *
     * @return 至少存在一根时返回 true。
     */
    bool hasCompletedBars() const noexcept;

    /**
     * @brief 统计本次 update 或 finish 刚完成的 K 线。
     *
     * @return 匹配的周期数量。
     */
    std::size_t completedBarCount() const noexcept;

    /**
     * @brief 查询指定周期最近一次完成的 K 线。
     *
     * @param interval 目标周期。
     *
     * @return 独立快照，无记录时为空。
     */
    AsterBar lastBar(const AsterInterval& interval) const;

    /**
     * @brief 查询各周期最近一次完成的 K 线。
     *
     * @return 按周期排列的快照集合。
     */
    std::vector<AsterBar> lastBars() const;

    /**
     * @brief 批量查询最近一次完成的 K 线。
     *
     * @param intervals 目标周期，空集合表示不查询任何周期。
     *
     * @return 按首次出现顺序返回独立快照，跳过重复、未配置及无对应记录的周期。
     */
    std::vector<AsterBar> lastBars(const std::vector<AsterInterval>& intervals) const;

    /**
     * @brief 判断指定周期是否有最近一次完成的 K 线。
     *
     * @param interval 目标周期。
     *
     * @return 存在时返回 true。
     */
    bool hasLastBar(const AsterInterval& interval) const noexcept;

    /**
     * @brief 判断是否有各周期最近一次完成的 K 线。
     *
     * @return 至少存在一根时返回 true。
     */
    bool hasLastBars() const noexcept;

    /**
     * @brief 统计各周期最近一次完成的 K 线。
     *
     * @return 匹配的周期数量。
     */
    std::size_t lastBarCount() const noexcept;

    /**
     * @brief 获取最近接收的行情交易日。
     *
     * @return 未接收时返回无效日期。
     */
    AsterDate tradingDate() const;

    /**
     * @brief 获取当前 K 线的开始时间。
     *
     * @param interval 目标周期。
     *
     * @return 无当前线时返回无效时刻。
     */
    AsterDateTime startTime(const AsterInterval& interval) const;

    /**
     * @brief 获取当前 K 线的结束时间（不含）。
     *
     * @param interval 目标周期。
     *
     * @return 无当前线时返回无效时刻。
     */
    AsterDateTime endTime(const AsterInterval& interval) const;

    /**
     * @brief 判断时刻是否落在该周期当前 K 线内。
     *
     * @param interval 目标周期。
     * @param dateTime 用于判断的时刻。
     *
     * @return 位于当前线内且处于交易时段时返回 true。
     */
    bool contains(const AsterInterval& interval, const AsterDateTime& dateTime) const;

    /**
     * @brief 刷新本次完成集合，强制结束全部周期。
     *
     * @return 仅本次产生完成线时返回 true。
     */
    bool finish();

    /**
     * @brief 刷新本次完成集合，强制结束指定周期。
     *
     * @param interval 目标周期。
     *
     * @return 仅本次产生完成线时返回 true。
     */
    bool finish(const AsterInterval& interval);

    /**
     * @brief 刷新本次完成集合，按指定时刻结束到期的全部周期。
     *
     * @param dateTime 用于判断的时刻。
     *
     * @return 仅本次产生完成线时返回 true。
     */
    bool finish(const AsterDateTime& dateTime);

    /**
     * @brief 刷新本次完成集合，按指定时刻结束到期的指定周期。
     *
     * @param interval 目标周期。
     * @param dateTime 用于判断的时刻。
     *
     * @return 仅本次产生完成线时返回 true。
     */
    bool finish(const AsterInterval& interval, const AsterDateTime& dateTime);

    /**
     * @brief 检查合成配置。
     *
     * @return 已绑定合约且全部周期就绪时返回 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查合成进度。
     *
     * @return 尚未接收行情或设置基准时返回 true。
     */
    bool isEmpty() const noexcept;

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
     * @brief 协调各周期更新，跨界或汇总源 K 线时先验证整组结果。
     *
     * @tparam Input 行情或已完成的源 K 线类型。
     * @param input 本次输入。
     *
     * @return 组内优先级最高的合成结果，任一周期拒绝时不提交。
     */
    template<typename Input>
    AsterBarBuilder::Status dispatch(const Input& input);

    /**
     * @brief 整组拒绝输入时清除各周期的旧结果，保留已有合成进度。
     *
     * @return 固定返回 Rejected。
     */
    AsterBarBuilder::Status rejectUpdate() noexcept;

    /**
     * @brief 统一结束目标周期，未参与的周期标为 Ignored。
     *
     * @param target 指定周期，空指针表示全部周期。
     * @param deadline 到期判断时刻，空指针表示强制完成。
     *
     * @return 至少完成一根时返回 true。
     */
    bool finishBars(const AsterInterval* target, const AsterDateTime* deadline);

    /**
     * @brief 按调用方指定的周期顺序提取构建器快照。
     *
     * @param intervals 请求的周期集合。
     * @param query 单周期构建器的只读查询函数。
     *
     * @return 每个匹配周期至多一根非空 K 线。
     */
    std::vector<AsterBar> selectBars(const std::vector<AsterInterval>& intervals,
                                     AsterBar (AsterBarBuilder::*query)() const) const;

private:
    std::string m_instrumentCode;             ///< 统一绑定的合约编码。
    AsterTradingHours m_tradingHours;       ///< 日盘与夜盘时段。
    AsterTradingCalendar m_tradingCalendar; ///< 交易日与夜盘日期映射。

    AsterBar m_previousBar; ///< 周期增删后仍用于阻止源 K 线重复输入及模式混用。
    std::vector<AsterBarBuilder> m_builders; ///< 日内按时长、日历按单位和数值排序的构建器。
};
