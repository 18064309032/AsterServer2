#pragma once

#include <string>

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 行情 API 的登出回报广播通知，按值或共享只读快照持有载荷。
 */
class AsterMdLogoutEvent final : public AsterEvent
{
public:
    /**
     * @brief 复制输入，调用结束后不借用原始数据。
     *
     * @param brokerCode 经纪公司代码。
     * @param userId 登录账号。
     * @param hasRecord 是否存在身份记录。
     * @param error 响应错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为最后响应。
     */
    AsterMdLogoutEvent(const std::string& brokerCode, const std::string& userId, bool hasRecord, const AsterError& error, int requestId, bool isLast);

public:
    /**
     * @brief 读取经纪公司代码。
     *
     * @return 保存的值；引用有效期至事件销毁。
     */
    const std::string& brokerCode() const noexcept;

    /**
     * @brief 读取登录账号。
     *
     * @return 保存的值；引用有效期至事件销毁。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 读取是否存在身份记录。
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
    AsterMdLogoutEvent* clone() const override;

private:
    std::string m_brokerCode; ///< 经纪公司代码。
    std::string m_userId; ///< 登录账号。
    bool m_hasRecord; ///< 是否存在身份记录。
    AsterError m_error; ///< 响应错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 是否为最后响应。
};
