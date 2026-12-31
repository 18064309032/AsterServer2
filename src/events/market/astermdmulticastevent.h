#pragma once

#include <memory>

#include "astererror.h"
#include "asterevent.h"
#include "astermulticastinstrument.h"

/**
 * @brief 行情 API 的组播查询回报广播通知，按值或共享只读快照持有载荷。
 */
class AsterMdMulticastEvent final : public AsterEvent
{
public:
    /**
     * @brief 复制回报字段，共享持有只读记录；不借用 SDK 原始记录。
     *
     * @param record 组播记录，空末条允许为空。
     * @param error 响应错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为最后响应。
     */
    AsterMdMulticastEvent(const std::shared_ptr<const AsterMulticastInstrument>& record, const AsterError& error, int requestId, bool isLast);

public:
    /**
     * @brief 读取组播记录，空末条允许为空。
     *
     * @return 保存的值；引用有效期至事件销毁。
     */
    const std::shared_ptr<const AsterMulticastInstrument>& record() const noexcept;

    /**
     * @brief 读取响应错误。
     *
     * @return 保存的值；引用有效期至事件销毁。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 读取柜台请求编号。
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
    AsterMdMulticastEvent* clone() const override;

private:
    std::shared_ptr<const AsterMulticastInstrument> m_record; ///< 组播记录，空末条允许为空。
    AsterError m_error; ///< 响应错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 是否为最后响应。
};
