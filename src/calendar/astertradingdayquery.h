#pragma once

#include <string>

#include "asterdate.h"

/**
 * @brief 按交易所、品种和日历日期范围查询每日交易安排。
 * 调用前填充查询条件，数据引擎按值接收。
 */
class AsterTradingDayQuery
{
public:
    /**
     * @brief 复制查询身份，首末日历日期默认未设置。
     *
     * @param exchangeCode 交易所编码。
     * @param productCode 品种编码。
     */
    AsterTradingDayQuery(const std::string& exchangeCode, const std::string& productCode);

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
     * @brief 读取包含的首个日历日期。
     *
     * @return 内部只读引用，有效期至查询条件被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& firstDay() const noexcept;

    /**
     * @brief 读取包含的末个日历日期。
     *
     * @return 内部只读引用，有效期至查询条件被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& lastDay() const noexcept;

    /**
     * @brief 设置包含的首个日历日期，在调用数据接口前设置。
     *
     * @param firstDay 包含的首个日历日期。
     */
    void setFirstDay(const AsterDate& firstDay);

    /**
     * @brief 设置包含的末个日历日期，在调用数据接口前设置。
     *
     * @param lastDay 包含的末个日历日期。
     */
    void setLastDay(const AsterDate& lastDay);

private:
    std::string m_exchangeCode; ///< 交易所编码
    std::string m_productCode; ///< 品种编码
    AsterDate m_firstDay; ///< 包含的首个日历日期，默认未设置
    AsterDate m_lastDay; ///< 包含的末个日历日期，默认未设置
};
