#pragma once

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 行情登录响应。
 */
class AsterMdLoginEvent : public AsterEvent
{
public:
    /**
     * @brief 创建行情登录响应事件。
     *
     * @param error 错误信息。
     */
    explicit AsterMdLoginEvent(AsterError error);

public:
    /**
     * @brief 读取错误信息。
     *
     * @return 错误信息的只读引用，随事件对象失效。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 判断当前响应是否成功。
     *
     * @return 没有错误时返回 true。
     */
    bool isSuccessful() const noexcept;

    /**
     * @brief 判断当前响应是否失败。
     *
     * @return 存在错误时返回 true。
     */
    bool hasError() const noexcept;

private:
    AsterError m_error; ///< 错误信息。
};
