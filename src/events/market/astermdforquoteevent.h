#pragma once

#include "asterevent.h"
#include "asterforquote.h"

/**
 * @brief 行情 API 的询价通知广播通知，按值或共享只读快照持有载荷。
 */
class AsterMdForQuoteEvent final : public AsterEvent
{
public:
    /**
     * @brief 复制输入，调用结束后不借用原始数据。
     *
     * @param notice 柜台询价通知。
     */
    AsterMdForQuoteEvent(const AsterForQuote& notice);

public:
    /**
     * @brief 读取柜台询价通知。
     *
     * @return 保存的值；引用有效期至事件销毁。
     */
    const AsterForQuote& notice() const noexcept;

public:
    /**
     * @brief 复制载荷、创建时间和接受状态。
     *
     * @return 独立事件副本，由调用方释放。
     */
    AsterMdForQuoteEvent* clone() const override;

private:
    AsterForQuote m_notice; ///< 柜台询价通知。
};
