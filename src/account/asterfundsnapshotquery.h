#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include "asterdatetime.h"

/**
 * @brief 按账户和币种分页查询资金快照的查询条件。
 * 调用前填充查询条件，数据引擎按值接收。
 */
class AsterFundSnapshotQuery
{
public:
    /**
     * @brief 复制查询身份，日期时间范围未设置，分页偏移及上限为 0；上限 0 不表示无限制。
     *
     * @param accountId 本地账户主键。
     * @param currency 币种编码，空表示不筛选币种。
     */
    AsterFundSnapshotQuery(std::int64_t accountId, const std::string& currency);

public:
    /**
     * @brief 读取本地账户主键。
     *
     * @return 保存的参数值。
     */
    std::int64_t accountId() const noexcept;

    /**
     * @brief 读取币种编码，空表示不筛选币种。
     *
     * @return 内部只读引用，有效期至查询条件被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 读取包含的查询完成时间下界。
     *
     * @return 内部只读引用，有效期至查询条件被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& beginTime() const noexcept;

    /**
     * @brief 读取不包含的查询完成时间上界。
     *
     * @return 内部只读引用，有效期至查询条件被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& endTime() const noexcept;

    /**
     * @brief 读取查询偏移，按约定稳定顺序分页。
     *
     * @return 保存的参数值。
     */
    std::size_t offset() const noexcept;

    /**
     * @brief 读取最大返回条数，须大于零，由处理入口校验。
     *
     * @return 保存的参数值。
     */
    std::size_t limit() const noexcept;

    /**
     * @brief 设置包含的查询完成时间下界，在调用数据接口前设置。
     *
     * @param beginTime 包含的查询完成时间下界。
     */
    void setBeginTime(const AsterDateTime& beginTime);

    /**
     * @brief 设置不包含的查询完成时间上界，在调用数据接口前设置。
     *
     * @param endTime 不包含的查询完成时间上界。
     */
    void setEndTime(const AsterDateTime& endTime);

    /**
     * @brief 设置查询偏移，按约定稳定顺序分页，在调用数据接口前设置。
     *
     * @param offset 查询偏移，按约定稳定顺序分页。
     */
    void setOffset(std::size_t offset) noexcept;

    /**
     * @brief 设置最大返回条数，须大于零，由处理入口校验，在调用数据接口前设置。
     *
     * @param limit 最大返回条数，须大于零，由处理入口校验，0 表示未设置，处理入口必须拒绝。
     */
    void setLimit(std::size_t limit) noexcept;

private:
    std::int64_t m_accountId; ///< 本地账户主键
    std::string m_currency; ///< 币种编码，空表示不筛选币种
    AsterDateTime m_beginTime; ///< 包含的查询完成时间下界，默认未设置
    AsterDateTime m_endTime; ///< 不包含的查询完成时间上界，默认未设置
    std::size_t m_offset; ///< 查询偏移，按约定稳定顺序分页，默认 0
    std::size_t m_limit; ///< 最大返回条数，须大于零，由处理入口校验，默认 0
};
