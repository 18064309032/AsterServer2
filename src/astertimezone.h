#pragma once

#include <chrono>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "astertypedef.h"

class AsterDateTime;
class AsterTimeZoneOffset;

/**
 * @brief 轻量时间表示或时区后端。命名时区借用标准库数据库，
 * 使用期间不得从 tzdb_list 中移除其所属版本。
 */
class AsterTimeZone
{
public:
    enum Initialization
    {
        LocalTime,
        UTC
    };

    enum NameType
    {
        DefaultName,
        LongName,
        ShortName,
        OffsetName
    };

public:
    /**
     * @brief 创建无效时区。
     */
    AsterTimeZone() noexcept;

    /**
     * @brief 创建随系统变化的本地时间表示或 UTC 表示。
     *
     * @param spec 时间表示类别。
     */
    explicit AsterTimeZone(Initialization spec) noexcept;

    /**
     * @brief 按 IANA 名称或 UTC±HH[:mm[:ss]] 构造。未知名称或数据库不可用时无效。
     *
     * @param ianaId 区分大小写的时区标识。
     */
    explicit AsterTimeZone(std::string_view ianaId);

    /**
     * @brief 创建固定偏移的后端时区，越界时无效。
     *
     * @param offsetSeconds 相对 UTC 的偏移秒数，东正西负。
     */
    explicit AsterTimeZone(int offsetSeconds) noexcept;

public:
    /**
     * @brief 检查是否已选择时间表示或有效后端。
     *
     * @return 轻量本地表示无需立即解析系统时区。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断是否为轻量 UTC 或固定偏移表示。
     *
     * @return 后端时区即使偏移恒定也返回假。
     */
    bool isUtcOrFixedOffset() const noexcept;

    /**
     * @brief 读取时间表示类别。
     *
     * @return 无效对象也返回 TimeZone，应先检查有效性。
     */
    Aster::TimeSpec timeSpec() const noexcept;

    /**
     * @brief 读取轻量固定偏移秒数。
     *
     * @return 仅 OffsetFromUTC 返回所设偏移，其他类型返回 0。
     */
    int fixedSecondsAheadOfUtc() const noexcept;

    /**
     * @brief 获取时区标识，别名按标准库解析结果规范化。
     *
     * @return IANA 名称或 UTC 偏移标识，无法确定时为空。
     */
    std::string id() const;

    /**
     * @brief 将轻量表示转换为后端时区，本地时间在此刻取快照。
     *
     * @return 后端时区，解析失败时无效。
     */
    AsterTimeZone asBackendZone() const;

    /**
     * @brief 按绝对时间查询时区缩写。
     *
     * @param atDateTime 查询时间点，使用其绝对时间。
     *
     * @return 时区缩写，不可用时返回空串。
     */
    std::string abbreviation(const AsterDateTime& atDateTime) const;

    /**
     * @brief 显示指定时间点的名称。未接入本地化，长名称使用时区标识。
     *
     * @param atDateTime 查询时间点，使用其绝对时间。
     * @param nameType 名称展示形式。
     *
     * @return 默认或短名称使用缩写，偏移名称使用 UTC 标识，查询失败返回空串。
     */
    std::string displayName(const AsterDateTime& atDateTime, NameType nameType = DefaultName) const;

    /**
     * @brief 按绝对时间查询相对 UTC 的总偏移秒数。
     *
     * @param atDateTime 查询时间点，使用其绝对时间。
     *
     * @return 相对 UTC 的总偏移秒数，不可用时返回0。
     */
    int offsetFromUtc(const AsterDateTime& atDateTime) const;

    /**
     * @brief 按绝对时间查询不含夏令时的标准偏移秒数。
     *
     * @param atDateTime 查询时间点，使用其绝对时间。
     *
     * @return 不含夏令时的标准偏移秒数，不可用时返回0。
     */
    int standardTimeOffset(const AsterDateTime& atDateTime) const;

    /**
     * @brief 按绝对时间查询夏令时调整秒数。
     *
     * @param atDateTime 查询时间点，使用其绝对时间。
     *
     * @return 夏令时调整秒数，不可用时返回0。
     */
    int daylightTimeOffset(const AsterDateTime& atDateTime) const;

    /**
     * @brief 在支持的 UTC 年份内检查是否曾经或将会采用夏令时。
     *
     * @return 存在非零夏令时调整时为真，数据库不可用时为假。
     */
    bool hasDaylightTime() const;

    /**
     * @brief 判断指定时间点是否采用夏令时。
     *
     * @param atDateTime 查询时间点，使用其绝对时间。
     *
     * @return 调整量非零时为真，查询失败时为假。
     */
    bool isDaylightTime(const AsterDateTime& atDateTime) const;

    /**
     * @brief 检查 UTC 年份 0001 至 9999 内是否存在时区切换。
     *
     * @return 数据库存在切换记录时为真。
     */
    bool hasTransitions() const;

    /**
     * @brief 按同一时间点查询本时区，保留输入毫秒精度。
     *
     * @param forDateTime 查询时间点。
     *
     * @return 偏移快照，查询失败时 返回无效快照。
     */
    AsterTimeZoneOffset offsetData(const AsterDateTime& forDateTime) const;

    /**
     * @brief 查找严格晚于指定时间的最近一次切换。
     *
     * @param afterDateTime 不含在结果中的下界。
     *
     * @return 切换后生效的偏移，未找到时 返回无效快照。
     */
    AsterTimeZoneOffset nextTransition(const AsterDateTime& afterDateTime) const;

    /**
     * @brief 查找严格早于指定时间的最近一次切换。
     *
     * @param beforeDateTime 不含在结果中的上界。
     *
     * @return 切换后生效的偏移，未找到时 返回无效快照。
     */
    AsterTimeZoneOffset previousTransition(const AsterDateTime& beforeDateTime) const;

    /**
     * @brief 按时间升序枚举闭区间内的切换，整个查询使用同一时区快照。
     *
     * @param fromDateTime 包含在结果中的起点。
     * @param toDateTime 包含在结果中的终点。
     *
     * @return 切换后生效的偏移列表，区间无效或查询失败时为空。
     */
    std::vector<AsterTimeZoneOffset> transitions(const AsterDateTime& fromDateTime, const AsterDateTime& toDateTime) const;

    /**
     * @brief 交换两个对象的全部状态。
     *
     * @param other 另一个时区对象。
     */
    void swap(AsterTimeZone& other) noexcept;

    /**
     * @brief 比较表示类型及后端身份，不按某个时刻的偏移比较。
     *
     * @param other 另一个时区对象。
     *
     * @return 同类且标识相同或均无效时为真。
     */
    bool operator==(const AsterTimeZone& other) const noexcept;

public:
    /**
     * @brief 获取 UTC 后端时区。
     *
     * @return 固定零偏移后端，区别于轻量 UTC 表示。
     */
    static AsterTimeZone utc() noexcept;

    /**
     * @brief 读取系统此刻配置的时区。
     *
     * @return 时区快照，读取失败时无效，不回退到 UTC。
     */
    static AsterTimeZone systemTimeZone();

    /**
     * @brief 查询系统时区标识。
     *
     * @return 系统时区名称，查询失败时为空。
     */
    static std::string systemTimeZoneId();

    /**
     * @brief 创建轻量固定偏移表示。
     *
     * @param offset 相对 UTC 的有符号偏移，东正西负，单位为秒。
     *
     * @return 零偏移为 UTC，超出范围时无效。
     */
    static AsterTimeZone fromSecondsAheadOfUtc(int offset) noexcept;

    /**
     * @brief 按标准库时长创建轻量时间表示。
     *
     * @param offset 相对 UTC 的有符号偏移，东正西负，单位为秒。
     *
     * @return 零偏移为 UTC，超出范围时无效。
     */
    static AsterTimeZone fromDurationAheadOfUtc(std::chrono::seconds offset) noexcept;

    /**
     * @brief 按名称从当前数据库重新解析，不保存调用者传入的指针。
     *
     * @param timeZone 调用期间有效的标准库时区指针，可为空。
     *
     * @return 空指针或名称不可用时无效。
     */
    static AsterTimeZone fromStdTimeZonePtr(const std::chrono::time_zone* timeZone);

    /**
     * @brief 检查时间表示类别。
     *
     * @param spec 时间表示类别。
     *
     * @return 仅 UTC 和 OffsetFromUTC 为真。
     */
    static bool isUtcOrFixedOffset(Aster::TimeSpec spec) noexcept;

    /**
     * @brief 检查命名时区或 UTC 偏移标识是否可解析。
     *
     * @param ianaId 区分大小写的时区标识。
     *
     * @return 标识可用时为真。
     */
    static bool isTimeZoneIdAvailable(std::string_view ianaId);

    /**
     * @brief 枚举当前数据库中的时区及别名，并包含 UTC。
     *
     * @return 排序去重后的标识列表，数据库读取失败时为空。
     */
    static std::vector<std::string> availableTimeZoneIds();

public:
    static constexpr int MinUtcOffsetSecs = -16 * 3600; ///< 固定偏移下限（秒）。
    static constexpr int MaxUtcOffsetSecs = 16 * 3600; ///< 固定偏移上限（秒）。

private:
    /**
     * @brief 解析已经确认以 UTC+ 或 UTC- 开始的偏移标识。
     *
     * @param ianaId 区分大小写的时区标识。
     *
     * @return 有符号偏移秒数，非法时返回 m_invalidOffset。
     */
    static int parseOffset(std::string_view ianaId) noexcept;

private:
    static constexpr int m_invalidOffset = MinUtcOffsetSecs - 1; ///< 无效或未使用固定偏移。

    Aster::TimeSpec m_timeSpec; ///< 时间表示类型。
    std::int32_t m_offsetSeconds; ///< 固定偏移秒数，命名时区不使用此值。
    const std::chrono::time_zone* m_timeZone; ///< 借用标准库时区对象，仅命名时区非空。
};
