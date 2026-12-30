#pragma once

#include <string>

/**
 * @brief 一次操作的错误信息。编号为 0 表示成功，保留原始编号和消息。
 */
class AsterError
{
public:
    /**
     * @brief 构造无错误状态。
     */
    AsterError() noexcept;

    /**
     * @brief 按原始编号和说明构造，不根据消息推断成败。
     *
     * @param code 错误编号，负值也表示失败。
     * @param message 已转换的错误说明。
     */
    AsterError(int code, const std::string& message);

public:
    /**
     * @brief 读取错误编号。
     *
     * @return 错误编号。
     */
    int code() const noexcept;

    /**
     * @brief 读取错误说明。
     *
     * @return 错误说明的只读引用，对象销毁后失效。
     */
    const std::string& message() const noexcept;

    /**
     * @brief 检查本次操作是否失败。
     *
     * @return 编号非零时返回真。
     */
    bool isError() const noexcept;

    /**
     * @brief 检查本次操作是否成功。
     *
     * @return 编号为零时返回真。
     */
    bool isSuccess() const noexcept;

    /**
     * @brief 重置为成功并移除旧消息。
     */
    void clear() noexcept;

private:
    int m_code; ///< 错误编号。
    std::string m_message; ///< 错误说明。
};
