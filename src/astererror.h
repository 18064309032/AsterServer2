#pragma once

#include <string>

/**
 * @brief 保存一次操作的错误码及 UTF-8 描述，错误码为零表示成功。
 */
class AsterError
{
public:
    /**
     * @brief 构造无错误对象。
     */
    AsterError() noexcept;

    /**
     * @brief 保存错误信息，成功时忽略描述。
     *
     * @param code 原始错误码，非零表示失败。
     * @param message UTF-8 错误描述，允许为空。
     */
    AsterError(int code, const std::string& message);

public:
    /**
     * @brief 获取操作结果的原始编码。
     *
     * @return 成功返回零，失败保留原始符号与数值。
     */
    int code() const noexcept;

    /**
     * @brief 获取错误描述。
     *
     * @return 对象持有的 UTF-8 字符串引用，成功或未提供描述时内容为空。
     */
    const std::string& message() const noexcept;

    /**
     * @brief 判断操作是否失败。
     *
     * @return 错误码非零时返回 true。
     */
    bool hasError() const noexcept;

    /**
     * @brief 将错误码归零并清空描述。
     */
    void clear() noexcept;

    /**
     * @brief 将错误格式化为“[错误码] 描述”。
     *
     * @return 成功时返回空字符串，缺少描述时只返回带方括号的错误码。
     */
    std::string toString() const;

    /**
     * @brief 在条件表达式中判断是否发生错误。
     *
     * @return 与 hasError() 一致。
     */
    explicit operator bool() const noexcept;

    /**
     * @brief 仅比较错误码，忽略描述。
     *
     * @param other 待比较的操作结果。
     *
     * @return 错误码相同时返回 true。
     */
    bool operator==(const AsterError& other) const noexcept;

private:
    int m_code; ///< 原始错误码。
    std::string m_message; ///< UTF-8 错误描述。
};
