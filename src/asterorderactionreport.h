#pragma once

#include <string>

#include "asterdate.h"
#include "asterorderaction.h"
#include "astertime.h"

/**
 * @brief 撤单或改单操作回报，按值保存操作回显，柜台错误由回调另行传递。
 */
class AsterOrderActionReport
{
public:
    enum class Status
    {
        Unknown,   ///< 未知。
        Submitted, ///< 已提交。
        Accepted,  ///< 已接受。
        Rejected   ///< 已拒绝。
    };

public:
    /**
     * @brief 创建空对象。
     */
    AsterOrderActionReport();

public:
    /**
     * @brief 获取操作回显。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const AsterOrderAction& action() const noexcept;

    /**
     * @brief 复制操作回显。
     *
     * @param action 操作回显。
     */
    void setAction(const AsterOrderAction& action);

    /**
     * @brief 获取柜台请求编号。
     *
     * @return 柜台请求编号。
     */
    int requestId() const noexcept;

    /**
     * @brief 设置柜台请求编号。
     *
     * @param requestId 柜台请求编号。
     */
    void setRequestId(int requestId) noexcept;

    /**
     * @brief 获取本地报单编号。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& orderLocalId() const noexcept;

    /**
     * @brief 复制本地报单编号。
     *
     * @param orderLocalId 本地报单编号。
     */
    void setOrderLocalId(const std::string& orderLocalId);

    /**
     * @brief 获取本地操作编号。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& actionLocalId() const noexcept;

    /**
     * @brief 复制本地操作编号。
     *
     * @param actionLocalId 本地操作编号。
     */
    void setActionLocalId(const std::string& actionLocalId);

    /**
     * @brief 获取操作日期。
     *
     * @return 操作日期。
     */
    AsterDate actionDate() const noexcept;

    /**
     * @brief 设置操作日期。
     *
     * @param actionDate 操作日期。
     */
    void setActionDate(AsterDate actionDate) noexcept;

    /**
     * @brief 获取操作时间。
     *
     * @return 操作时间。
     */
    AsterTime actionTime() const noexcept;

    /**
     * @brief 设置操作时间。
     *
     * @param actionTime 操作时间。
     */
    void setActionTime(AsterTime actionTime) noexcept;

    /**
     * @brief 获取操作状态。
     *
     * @return 操作状态。
     */
    Status status() const noexcept;

    /**
     * @brief 设置操作状态。
     *
     * @param status 操作状态。
     */
    void setStatus(Status status) noexcept;

    /**
     * @brief 获取操作状态说明。
     *
     * @return 对象持有的只读引用，随对象销毁而失效。
     */
    const std::string& statusMessage() const noexcept;

    /**
     * @brief 复制操作状态说明。
     *
     * @param statusMessage 操作状态说明。
     */
    void setStatusMessage(const std::string& statusMessage);

    /**
     * @brief 检查回报字段的完整性。
     *
     * @return 状态已知、日期时间成对且能关联请求或原单时为真，拒绝回报无需满足重新提交条件。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查是否仍为默认状态。
     *
     * @return 所有字段均为默认值时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 将全部字段恢复为默认值。
     */
    void clear();

private:
    AsterOrderAction m_action; ///< 操作回显。
    int m_requestId; ///< 柜台请求编号。
    std::string m_orderLocalId; ///< 本地报单编号。
    std::string m_actionLocalId; ///< 本地操作编号。
    AsterDate m_actionDate; ///< 操作日期。
    AsterTime m_actionTime; ///< 操作时间。
    Status m_status; ///< 操作状态。
    std::string m_statusMessage; ///< 操作状态说明。
};
