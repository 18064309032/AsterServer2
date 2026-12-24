#pragma once

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 行情异步错误。
 */
class AsterMdErrorEvent : public AsterEvent
{
public:
    /**
     * @brief 创建行情异步错误事件。
     *
     * @param error 错误信息。
     * @param requestId 请求编号，0 表示无关联请求。
     * @param isLast 是否为本批最后一条响应。
     */
    AsterMdErrorEvent(AsterError error, int requestId = 0, bool isLast = true);

public:
    /**
     * @brief 读取错误信息。
     *
     * @return 错误信息的只读引用，随事件对象失效。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 读取请求编号。
     *
     * @return 请求编号，0 表示无关联请求。
     */
    int requestId() const noexcept;

    /**
     * @brief 判断本批响应是否结束。
     *
     * @return 最后一条响应返回 true，包括失败响应。
     */
    bool isLast() const noexcept;

private:
    AsterError m_error; ///< 错误信息。
    int m_requestId; ///< 请求编号，0 表示无关联请求。
    bool m_isLast; ///< 是否为本批最后一条响应。
};
