#pragma once

#include <string>

#include "astererror.h"
#include "asterevent.h"

enum class AsterSubscriptionType
{
    MarketData,
    ForQuote
};

enum class AsterSubscriptionAction
{
    Subscribe,
    Unsubscribe
};

/**
 * @brief 行情 API 的订阅回报广播通知，按值或共享只读快照持有载荷。
 */
class AsterMdSubscriptionEvent final : public AsterEvent
{
public:
    /**
     * @brief 复制输入，调用结束后不借用原始数据。
     *
     * @param subscriptionType 行情或询价。
     * @param action 订阅或退订。
     * @param nativeCode 原生合约编码。
     * @param hasRecord 是否存在合约记录。
     * @param error 响应错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为最后响应。
     */
    AsterMdSubscriptionEvent(AsterSubscriptionType subscriptionType, AsterSubscriptionAction action, const std::string& nativeCode, bool hasRecord, const AsterError& error, int requestId, bool isLast);

public:
    /**
     * @brief 读取行情或询价。
     *
     * @return 保存的参数值。
     */
    AsterSubscriptionType subscriptionType() const noexcept;

    /**
     * @brief 读取订阅或退订。
     *
     * @return 保存的参数值。
     */
    AsterSubscriptionAction action() const noexcept;

    /**
     * @brief 读取原生合约编码。
     *
     * @return 保存的值；引用有效期至事件销毁。
     */
    const std::string& nativeCode() const noexcept;

    /**
     * @brief 读取是否存在合约记录。
     *
     * @return 保存的参数值。
     */
    bool hasRecord() const noexcept;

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
    AsterMdSubscriptionEvent* clone() const override;

private:
    AsterSubscriptionType m_subscriptionType; ///< 行情或询价。
    AsterSubscriptionAction m_action; ///< 订阅或退订。
    std::string m_nativeCode; ///< 原生合约编码。
    bool m_hasRecord; ///< 是否存在合约记录。
    AsterError m_error; ///< 响应错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 是否为最后响应。
};
