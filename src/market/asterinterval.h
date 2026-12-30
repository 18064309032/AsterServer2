#pragma once

#include <string>

/**
 * @brief K 线周期定义。窗口边界由交易日历和 K 线合成逻辑确定。
 */
class AsterInterval
{
public:
    enum class Unit
    {
        Second,
        Minute,
        Hour,
        Day,
        Week,
        Month,
        Quarter,
        Year
    };

public:
    /**
     * @brief 保存完整周期定义，字符串复制到对象内。入口须完成参数校验。
     *
     * @param code 非空周期编码，区分大小写。
     * @param name 非空周期显示名称。
     * @param unit 有效周期单位。
     * @param multiplier 大于零的单位倍数。
     */
    AsterInterval(const std::string& code, const std::string& name, AsterInterval::Unit unit, int multiplier);

public:
    /**
     * @brief 读取周期编码。
     *
     * @return 对象持有的编码引用，有效期至对象被修改或销毁。
     */
    const std::string& code() const noexcept;

    /**
     * @brief 读取周期显示名称。
     *
     * @return 对象持有的名称引用，有效期至对象被修改或销毁。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 读取周期单位，不表示固定秒数。
     *
     * @return 构造时保存的周期单位。
     */
    AsterInterval::Unit unit() const noexcept;

    /**
     * @brief 读取周期单位倍数。
     *
     * @return 构造时保存的单位倍数。
     */
    int multiplier() const noexcept;

private:
    std::string m_code; ///< 周期编码，区分大小写
    std::string m_name; ///< 周期显示名称
    AsterInterval::Unit m_unit; ///< 周期单位
    int m_multiplier;  ///< 周期单位倍数
};
