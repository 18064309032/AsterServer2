#pragma once

#include <string>

#include "asterdate.h"

/**
 * @brief 按品种及生效交易日范围查询映射的查询条件。只查询此范围内的切换记录，不能直接当作首日有效映射；拼接流程须另取范围前最近记录
 * 调用前填充查询条件，数据引擎按值接收。
 */
class AsterMainContractMappingQuery
{
public:
    /**
     * @brief 复制查询身份，首末生效交易日默认未设置。
     *
     * @param exchangeCode 交易所编码。
     * @param productCode 品种编码。
     */
    AsterMainContractMappingQuery(const std::string& exchangeCode, const std::string& productCode);

public:
    /**
     * @brief 读取交易所编码。
     *
     * @return 内部只读引用，有效期至查询条件被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取品种编码。
     *
     * @return 内部只读引用，有效期至查询条件被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 读取包含的首个生效交易日。
     *
     * @return 内部只读引用，有效期至查询条件被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& firstDay() const noexcept;

    /**
     * @brief 读取包含的末个生效交易日。
     *
     * @return 内部只读引用，有效期至查询条件被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& lastDay() const noexcept;

    /**
     * @brief 设置包含的首个生效交易日，在调用数据接口前设置。
     *
     * @param firstDay 包含的首个生效交易日。
     */
    void setFirstDay(const AsterDate& firstDay);

    /**
     * @brief 设置包含的末个生效交易日，在调用数据接口前设置。
     *
     * @param lastDay 包含的末个生效交易日。
     */
    void setLastDay(const AsterDate& lastDay);

private:
    std::string m_exchangeCode; ///< 交易所编码
    std::string m_productCode; ///< 品种编码
    AsterDate m_firstDay; ///< 包含的首个生效交易日，默认未设置
    AsterDate m_lastDay; ///< 包含的末个生效交易日，默认未设置
};
