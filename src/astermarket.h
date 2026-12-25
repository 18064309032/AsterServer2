#pragma once

#include <cstddef>
#include <initializer_list>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "asterbar.h"
#include "asterexchange.h"
#include "asterinstrument.h"
#include "asterproduct.h"
#include "astertick.h"
#include "astertradingcalendar.h"

/**
 * @brief 按编码管理当前市场的基础资料和最新行情。每类资料的编码在市场内唯一，区分大小写。
 *
 * 批量查询按输入键首次出现的顺序返回，跳过重复键及缺失项；空集合返回空结果。
 * 行情查询返回独立快照。同一市场实例的读写由调用方在同一线程串行完成。
 * 查询指针由市场持有，扩容和原位更新不改变对象地址。删除对应对象、清空、
 * 赋值或销毁市场后不得继续使用。
 */
class AsterMarket
{
public:
    enum class State
    {
        Closed,   ///< 闭市。
        Auction,  ///< 集合竞价。
        Open,     ///< 开市。
        Break     ///< 休市。
    };

public:
    /**
     * @brief 创建空市场。
     */
    AsterMarket();

public:
    /**
     * @brief 复制并注册交易所。
     *
     * @param exchange 交易所资料。
     *
     * @return 资料有效、关联正确且编码未占用时返回真。
     */
    bool addExchange(const AsterExchange& exchange);

    /**
     * @brief 按现有编码更新交易所。
     *
     * @param exchange 交易所资料。
     *
     * @return 成功返回真，资料无效、对象不存在或冲突时返回假。
     */
    bool updateExchange(const AsterExchange& exchange);

    /**
     * @brief 删除交易所及日历，已关联品种时拒绝删除。
     *
     * @param code 对象编码，合约使用标准编码。
     *
     * @return 成功删除返回真。
     */
    bool removeExchange(const std::string& code);

    /**
     * @brief 按编码查找交易所。
     *
     * @param code 对象编码，合约使用标准编码。
     *
     * @return 只读指针，未找到返回 nullptr。
     */
    const AsterExchange* exchange(const std::string& code) const;

    /**
     * @brief 枚举全部交易所。
     *
     * @return 无序只读指针列表，无匹配时为空。
     */
    std::vector<const AsterExchange*> exchanges() const;

    /**
     * @brief 按各自编码批量查询交易所。
     *
     * @param codes 标准编码集合。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterExchange*> exchanges(const std::vector<std::string>& codes) const;

    /**
     * @brief 检查交易所编码。
     *
     * @param code 对象编码，合约使用标准编码。
     *
     * @return 存在时返回真。
     */
    bool containsExchange(const std::string& code) const;

    /**
     * @brief 统计全部交易所。
     *
     * @return 交易所总数。
     */
    std::size_t exchangeCount() const noexcept;

    /**
     * @brief 复制并注册品种。
     *
     * @param product 品种资料。
     *
     * @return 资料有效、关联正确且编码未占用时返回真。
     */
    bool addProduct(const AsterProduct& product);

    /**
     * @brief 按现有编码更新品种，禁止更换交易所或破坏已有合约关联。
     *
     * @param product 品种资料。
     *
     * @return 成功返回真，资料无效、对象不存在或冲突时返回假。
     */
    bool updateProduct(const AsterProduct& product);

    /**
     * @brief 删除品种，已关联合约时拒绝删除。
     *
     * @param code 对象编码，合约使用标准编码。
     *
     * @return 成功删除返回真。
     */
    bool removeProduct(const std::string& code);

    /**
     * @brief 按编码查找品种。
     *
     * @param code 对象编码，合约使用标准编码。
     *
     * @return 只读指针，未找到返回 nullptr。
     */
    const AsterProduct* product(const std::string& code) const;

    /**
     * @brief 枚举全部品种。
     *
     * @return 无序只读指针列表，无匹配时为空。
     */
    std::vector<const AsterProduct*> products() const;

    /**
     * @brief 按各自编码批量查询品种。
     *
     * @param codes 标准编码集合。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterProduct*> products(const std::vector<std::string>& codes) const;

    /**
     * @brief 按初始化列表中的编码查询品种。
     *
     * @param codes 标准编码集合。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterProduct*> products(std::initializer_list<std::string> codes) const;

    /**
     * @brief 查询交易所下的品种。
     *
     * @param exchange 交易所资料。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterProduct*> products(const AsterExchange& exchange) const;

    /**
     * @brief 枚举指定分组的品种。
     *
     * @param exchangeCode 交易所编码。
     *
     * @return 无序只读指针列表，无匹配时为空。
     */
    std::vector<const AsterProduct*> products(const std::string& exchangeCode) const;

    /**
     * @brief 检查品种编码。
     *
     * @param code 对象编码，合约使用标准编码。
     *
     * @return 存在时返回真。
     */
    bool containsProduct(const std::string& code) const;

    /**
     * @brief 统计全部品种。
     *
     * @return 品种总数。
     */
    std::size_t productCount() const noexcept;

    /**
     * @brief 统计指定分组的品种。
     *
     * @param exchangeCode 交易所编码。
     *
     * @return 匹配数量，无匹配时为零。
     */
    std::size_t productCount(const std::string& exchangeCode) const;

    /**
     * @brief 复制并注册合约。
     *
     * @param instrument 普通期货合约资料。
     *
     * @return 资料有效、关联正确且编码未占用时返回真。
     */
    bool addInstrument(const AsterInstrument& instrument);

    /**
     * @brief 按现有编码更新合约，同步替换原生编码索引。
     *
     * @param instrument 普通期货合约资料。
     *
     * @return 成功返回真，资料无效、对象不存在或冲突时返回假。
     */
    bool updateInstrument(const AsterInstrument& instrument);

    /**
     * @brief 删除合约、对应行情及原生编码索引。
     *
     * @param code 对象编码，合约使用标准编码。
     *
     * @return 成功删除返回真。
     */
    bool removeInstrument(const std::string& code);

    /**
     * @brief 按编码查找合约。
     *
     * @param code 对象编码，合约使用标准编码。
     *
     * @return 只读指针，未找到返回 nullptr。
     */
    const AsterInstrument* instrument(const std::string& code) const;

    /**
     * @brief 枚举全部合约。
     *
     * @return 无序只读指针列表，无匹配时为空。
     */
    std::vector<const AsterInstrument*> instruments() const;

    /**
     * @brief 按各自编码批量查询合约。
     *
     * @param codes 标准编码集合。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterInstrument*> instruments(const std::vector<std::string>& codes) const;

    /**
     * @brief 按初始化列表中的编码查询合约。
     *
     * @param codes 标准编码集合。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterInstrument*> instruments(std::initializer_list<std::string> codes) const;

    /**
     * @brief 查询品种下的合约。
     *
     * @param product 品种资料。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterInstrument*> instruments(const AsterProduct& product) const;

    /**
     * @brief 枚举指定分组的合约。
     *
     * @param productCode 品种编码。
     *
     * @return 无序只读指针列表，无匹配时为空。
     */
    std::vector<const AsterInstrument*> instruments(const std::string& productCode) const;

    /**
     * @brief 检查合约编码。
     *
     * @param code 对象编码，合约使用标准编码。
     *
     * @return 存在时返回真。
     */
    bool containsInstrument(const std::string& code) const;

    /**
     * @brief 统计全部合约。
     *
     * @return 合约总数。
     */
    std::size_t instrumentCount() const noexcept;

    /**
     * @brief 统计指定分组的合约。
     *
     * @param productCode 品种编码。
     *
     * @return 匹配数量，无匹配时为零。
     */
    std::size_t instrumentCount(const std::string& productCode) const;

    /**
     * @brief 按当前市场唯一的原生编码查找合约。
     *
     * @param nativeCode 原生合约编码。
     *
     * @return 市场持有的只读指针，未找到返回 nullptr。
     */
    const AsterInstrument* instrumentByNativeCode(const std::string& nativeCode) const;

    /**
     * @brief 按原生合约编码批量查询合约。
     *
     * @param nativeCodes 原生合约编码集合。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterInstrument*> instrumentsByNativeCodes(const std::vector<std::string>& nativeCodes) const;

    /**
     * @brief 按品种的交易所编码查找交易所。
     *
     * @param product 品种资料。
     *
     * @return 市场持有的只读指针，未找到返回 nullptr。
     */
    const AsterExchange* exchange(const AsterProduct& product) const;

    /**
     * @brief 按合约的品种编码查找品种。
     *
     * @param instrument 普通期货合约资料。
     *
     * @return 市场持有的只读指针，未找到返回 nullptr。
     */
    const AsterProduct* product(const AsterInstrument& instrument) const;

    /**
     * @brief 经品种查找合约所属交易所。
     *
     * @param instrument 普通期货合约资料。
     *
     * @return 市场持有的只读指针，未找到返回 nullptr。
     */
    const AsterExchange* exchange(const AsterInstrument& instrument) const;

    /**
     * @brief 复制并设置或替换指定交易所的日历。
     *
     * @param exchangeCode 交易所编码。
     * @param calendar 交易日历。
     *
     * @return 交易所存在且日历有效时返回真。
     */
    bool setTradingCalendar(const std::string& exchangeCode, const AsterTradingCalendar& calendar);

    /**
     * @brief 查询交易所日历。
     *
     * @param exchangeCode 交易所编码。
     *
     * @return 市场持有的只读指针，未找到返回 nullptr。
     */
    const AsterTradingCalendar* tradingCalendar(const std::string& exchangeCode) const;

    /**
     * @brief 查询交易所的日历。
     *
     * @param exchange 交易所资料。
     *
     * @return 市场持有的只读指针，无日历时为空。
     */
    const AsterTradingCalendar* tradingCalendar(const AsterExchange& exchange) const;

    /**
     * @brief 按交易所编码批量查询日历。
     *
     * @param exchangeCodes 交易所编码集合。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterTradingCalendar*> tradingCalendars(const std::vector<std::string>& exchangeCodes) const;

    /**
     * @brief 查询所有已配置的交易日历。
     *
     * @return 市场持有的只读指针集合，删除对应资料后失效。
     */
    std::vector<const AsterTradingCalendar*> tradingCalendars() const;

    /**
     * @brief 统计已配置日历的交易所。
     *
     * @return 已配置的交易日历数量。
     */
    std::size_t tradingCalendarCount() const;

    /**
     * @brief 检查交易所是否配置日历。
     *
     * @param exchangeCode 交易所编码。
     *
     * @return 已配置时返回真。
     */
    bool containsTradingCalendar(const std::string& exchangeCode) const;

    /**
     * @brief 查询指定品种的市场状态。
     *
     * @param productCode 品种编码。
     * @param dateTime 查询时间。
     *
     * @return 当前状态，缺少资料或时间无效时返回闭市。
     */
    State state(const std::string& productCode, const AsterDateTime& dateTime) const;

    /**
     * @brief 查询指定品种的市场状态。
     *
     * @param product 品种资料。
     * @param dateTime 查询时间。
     *
     * @return 当前状态，缺少资料或时间无效时返回闭市。
     */
    State state(const AsterProduct& product, const AsterDateTime& dateTime) const;

    /**
     * @brief 查询指定品种下一次状态变化时间。
     *
     * @param productCode 品种编码。
     * @param dateTime 查询时间。
     *
     * @return 严格晚于查询时间的变化时间，无后续变化或资料不足时返回无效时间。
     */
    AsterDateTime nextStateTime(const std::string& productCode, const AsterDateTime& dateTime) const;

    /**
     * @brief 查询指定品种下一次状态变化时间。
     *
     * @param product 品种资料。
     * @param dateTime 查询时间。
     *
     * @return 严格晚于查询时间的变化时间，无后续变化或资料不足时返回无效时间。
     */
    AsterDateTime nextStateTime(const AsterProduct& product, const AsterDateTime& dateTime) const;

    /**
     * @brief 查询全部品种中最早的下一次状态变化时间。
     *
     * @param dateTime 查询时间。
     *
     * @return 严格晚于查询时间的最早变化时间及全部对应品种编码，无后续变化时返回无效时间和空列表。
     */
    std::pair<AsterDateTime, std::vector<std::string>> nextStateChange(const AsterDateTime& dateTime) const;

    /**
     * @brief 按标准合约编码保存最新行情，发生时间相同时以后到的快照为准。
     *
     * @param tick 待复制的行情快照。
     *
     * @return 成功返回真，快照无效、合约未注册或发生时间早于已存行情时返回假。
     */
    bool updateTick(const AsterTick& tick);

    /**
     * @brief 查询最新行情，后续更新或删除不影响已取得的副本。
     *
     * @param instrumentCode 标准合约编码。
     *
     * @return 独立的快照副本，无行情时返回 空 AsterTick。
     */
    AsterTick tick(const std::string& instrumentCode) const;

    /**
     * @brief 查询合约的最新行情。
     *
     * @param instrument 合约资料。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    AsterTick tick(const AsterInstrument& instrument) const;

    /**
     * @brief 按合约编码批量查询最新行情。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterTick> ticks(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 查询全部合约的最新行情。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterTick> ticks() const;

    /**
     * @brief 检查合约是否已有行情。
     *
     * @param instrumentCode 标准合约编码。
     *
     * @return 已保存行情时返回真。
     */
    bool containsTick(const std::string& instrumentCode) const;

    /**
     * @brief 统计已有行情的合约。
     *
     * @return 当前保存的快照数量。
     */
    std::size_t tickCount() const;

    /**
     * @brief 移除全部 Tick 快照，保留 K 线和基础资料。
     */
    void clearTicks();

    /**
     * @brief 按标准合约编码和周期保存最新 K 线，按开始时间判断新旧。
     * 同一根已完成的 K 线可修正，但不可回退到未完成状态。
     *
     * @param bar 待复制的 K 线。
     *
     * @return 写入成功时为真。无效数据、未知合约、过期更新和状态回退返回假。
     */
    bool updateBar(const AsterBar& bar);

    /**
     * @brief 查询指定合约及周期的最新 K 线，保留周期原始单位。
     *
     * @param instrumentCode 标准合约编码。
     * @param interval K 线周期。
     *
     * @return 独立副本，未找到时返回空 K 线。
     */
    AsterBar bar(const std::string& instrumentCode, const AsterInterval& interval) const;

    /**
     * @brief 查询合约指定周期的最新 K 线。
     *
     * @param instrument 合约资料。
     * @param interval 目标周期。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    AsterBar bar(const AsterInstrument& instrument, const AsterInterval& interval) const;

    /**
     * @brief 按周期顺序查询同一合约的最新 K 线。
     *
     * @param instrumentCode 标准合约编码。
     * @param intervals 目标周期集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterBar> bars(const std::string& instrumentCode, const std::vector<AsterInterval>& intervals) const;

    /**
     * @brief 按周期批量查询合约最新 K 线。
     *
     * @param instrument 合约资料。
     * @param intervals 目标周期集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterBar> bars(const AsterInstrument& instrument, const std::vector<AsterInterval>& intervals) const;

    /**
     * @brief 查询一个合约的全部周期最新 K 线。
     *
     * @param instrumentCode 标准合约编码。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterBar> bars(const std::string& instrumentCode) const;

    /**
     * @brief 查询合约的全部周期最新 K 线。
     *
     * @param instrument 合约资料。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterBar> bars(const AsterInstrument& instrument) const;

    /**
     * @brief 按合约顺序查询同一周期最新 K 线。
     *
     * @param instrumentCodes 标准合约编码集合。
     * @param interval 目标周期。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterBar> bars(const std::vector<std::string>& instrumentCodes, const AsterInterval& interval) const;

    /**
     * @brief 按初始化列表中的合约编码查询同周期 K 线。
     *
     * @param instrumentCodes 标准合约编码集合。
     * @param interval 目标周期。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterBar> bars(std::initializer_list<std::string> instrumentCodes, const AsterInterval& interval) const;

    /**
     * @brief 查询所有合约的指定周期最新 K 线。
     *
     * @param interval 目标周期。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterBar> bars(const AsterInterval& interval) const;

    /**
     * @brief 查询所有合约各周期最新 K 线，不包含历史序列。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterBar> bars() const;

    /**
     * @brief 检查指定合约及周期是否已有 K 线。
     *
     * @param instrumentCode 标准合约编码。
     * @param interval K 线周期。
     *
     * @return 已保存该周期的 K 线时返回真。
     */
    bool containsBar(const std::string& instrumentCode, const AsterInterval& interval) const;

    /**
     * @brief 统计全部合约各周期最新 K 线。
     *
     * @return 已保存的合约与周期组合数量。
     */
    std::size_t barCount() const;

    /**
     * @brief 统计合约已保存的 K 线周期。
     *
     * @param instrumentCode 标准合约编码。
     *
     * @return 周期数量。
     */
    std::size_t barCount(const std::string& instrumentCode) const;

    /**
     * @brief 清空所有合约的全部周期 K 线，保留 Tick 快照和基础资料。
     */
    void clearBars();

    /**
     * @brief 判断市场是否为空。
     *
     * @return 没有交易所及其附属资料时返回真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除全部资料和索引，所有已返回的指针失效。
     */
    void clear() noexcept;

private:
    /**
     * @brief 按交易所时区遍历实际交易时段。
     *
     * @param product 品种资料。
     * @param dateTime 查询时间。
     *
     * @return 当前状态及下一次状态变化时间。
     */
    std::pair<State, AsterDateTime> stateAndNextTime(const AsterProduct& product, const AsterDateTime& dateTime) const;

    /**
     * @brief 按编码顺序查找记录。
     *
     * @tparam T 市场记录类型。
     * @param records 编码索引。
     * @param codes 请求编码。
     *
     * @return 匹配记录的借用指针，跳过重复编码。
     */
    template<typename T>
    static std::vector<const T*> selectRecords(const std::unordered_map<std::string, T>& records,
                                               const std::vector<std::string>& codes);

private:
    std::unordered_map<std::string, AsterExchange> m_exchanges; ///< 交易所资料
    std::unordered_map<std::string, AsterProduct> m_products; ///< 品种资料
    std::unordered_map<std::string, AsterInstrument> m_instruments; ///< 普通期货合约资料
    std::unordered_map<std::string, std::string> m_nativeCodes; ///< 原生编码到标准编码
    std::unordered_map<std::string, AsterTradingCalendar> m_tradingCalendars; ///< 各交易所日历

    std::unordered_map<std::string, AsterTick> m_ticks; ///< 按标准合约编码保存的最新快照
    std::unordered_map<std::string, std::unordered_map<AsterInterval, AsterBar>> m_bars; ///< 各合约分周期最新 K 线
};
