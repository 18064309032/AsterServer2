#pragma once

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 行情 API 的错误通知广播通知，按值或共享只读快照持有载荷。
 */
class AsterMdErrorEvent final : public AsterEvent
{
public:
    /**
     * @brief 复制输入，调用结束后不借用原始数据。
     *
     * @param error 接入或转换错误。
     * @param requestId 柜台请求编号，独立通知为零。
     * @param isLast 是否为最后响应。
     */
    AsterMdErrorEvent(const AsterError& error, int requestId, bool isLast);

public:
    /**
     * @brief 读取接入或转换错误。
     *
     * @return 保存的值；引用有效期至事件销毁。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 读取柜台请求编号，独立通知为零。
     *
     * @return 保存的参数值。
     */
    int requestId() const noexcept;

    /**
     * @brief 读取是否为最后响应。
     *
     * @return 保存的参数值。
     */
    bool isLast() const noexcept;

public:
    /**
     * @brief 复制载荷、创建时间和接受状态。
     *
     * @return 独立事件副本，由调用方释放。
     */
    AsterMdErrorEvent* clone() const override;

private:
    AsterError m_error; ///< 接入或转换错误。
    int m_requestId; ///< 柜台请求编号，独立通知为零。
    bool m_isLast; ///< 是否为最后响应。
};
