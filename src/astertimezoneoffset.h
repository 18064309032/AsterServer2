#pragma once

#include <chrono>
#include <string>

#include "asterdatetime.h"

/**
 * @brief 指定时间点生效的时区偏移快照，偏移以秒为单位，东正西负。
 */
class AsterTimeZoneOffset
{
public:
    /**
     * @brief 构造无效快照，缩写为空，各偏移均为零。
     */
    AsterTimeZoneOffset() noexcept;

    /**
     * @brief 保存 UTC 时间点及该时刻生效的时区规则。时间或偏移越界时快照无效。
     *
     * @param atUtc 查询或切换生效时间，非 UTC 输入自动转换。
     * @param info 生效区间为 [begin, end) 的规则，复制缩写并按秒保存偏移。
     */
    AsterTimeZoneOffset(const AsterDateTime& atUtc, const std::chrono::sys_info& info);

public:
    /**
     * @brief 检查快照是否包含有效的 UTC 时间点。
     *
     * @return 有效时为真，零偏移本身不代表查询失败。
     */
    bool isValid() const noexcept;

    /**
     * @brief 获取查询或切换生效的 UTC 时间点。
     *
     * @return 引用由当前对象持有，无效快照返回无效日期时间。
     */
    const AsterDateTime& atUtc() const noexcept;

    /**
     * @brief 获取该时间点使用的时区缩写。
     *
     * @return 引用由当前对象持有，可能为空。
     */
    const std::string& abbreviation() const noexcept;

    /**
     * @brief 合并标准偏移和夏令时调整。
     *
     * @return 相对 UTC 的总偏移秒数。
     */
    int offsetFromUtc() const noexcept;

    /**
     * @brief 获取不含夏令时的偏移。
     *
     * @return 标准时间相对 UTC 的偏移秒数。
     */
    int standardTimeOffset() const noexcept;

    /**
     * @brief 获取夏令时对标准时间的调整。
     *
     * @return 有符号调整秒数，未采用夏令时时为零。
     */
    int daylightTimeOffset() const noexcept;

    /**
     * @brief 判断快照是否包含夏令时调整。
     *
     * @return 调整量非零时为真，无效快照返回假。
     */
    bool isDaylightTime() const noexcept;

private:
    AsterDateTime m_atUtc; ///< 查询或切换生效的 UTC 时间点。
    std::string m_abbreviation; ///< 时区缩写或固定偏移标识。
    int m_standardTimeOffset; ///< 标准偏移秒数。
    int m_daylightTimeOffset; ///< 夏令时调整秒数。
};
