#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "asterorderactionreport.h"
#include "asterorderrequest.h"
#include "astertdrecords.h"

/**
 * @brief 委托操作失败。业务请求号和柜台请求号分别关联，不互相替代。
 */
class AsterOrderErrorEvent : public AsterEvent
{
public:
    enum class Operation
    {
        Insert, ///< 报单。
        Cancel, ///< 撤单。
        Modify, ///< 改单。
        Conditional, ///< 条件单。
        Batch, ///< 批量操作。
        Unknown ///< 柜台未提供可识别的操作标志。
    };

public:
    /**
     * @brief 保存交易引擎已关联的业务错误。
     *
     * @param requestId 业务请求号。
     * @param operation 操作类别。
     * @param orderRef 委托引用。
     * @param error 本次响应错误。
     */
    AsterOrderErrorEvent(
        std::uint64_t requestId,
        Operation operation,
        const std::string& orderRef,
        const AsterError& error);

    /**
     * @brief 保存报单异步错误，编号取自原生回显。
     *
     * @param request 报单回显。
     * @param ctpRequestId 回显中的柜台请求号。
     * @param error 本次响应错误。
     */
    AsterOrderErrorEvent(const AsterOrderRequest& request, int ctpRequestId, const AsterError& error);

    /**
     * @brief 保存撤单或改单失败的操作信息。
     *
     * @param action 操作回报。
     * @param error 本次响应错误。
     */
    AsterOrderErrorEvent(const AsterOrderActionReport& action, const AsterError& error);

    /**
     * @brief 保存柜台条件单错误及原单状态。
     *
     * @param order 条件单回报，含错误码和描述。
     */
    explicit AsterOrderErrorEvent(const AsterTd::ErrorConditionalOrder& order);

    /**
     * @brief 保存批量操作失败，按操作引用关联，不虚构单笔委托引用。
     *
     * @param batch 批量操作回显。
     * @param error 本次响应错误。
     */
    AsterOrderErrorEvent(const AsterTd::BatchOrderAction& batch, const AsterError& error);

    /**
     * @brief 保存没有回显记录的柜台异常。
     *
     * @param operation 已知操作，无法区分撤改时使用 Unknown。
     * @param error 本次响应错误。
     */
    AsterOrderErrorEvent(Operation operation, const AsterError& error);
    ~AsterOrderErrorEvent() override = default;

public:
    /**
     * @brief 获取业务请求号存在标志。
     *
     * @return 业务请求号存在标志。
     */
    bool hasBusinessRequestId() const noexcept;

    /**
     * @brief 获取业务请求号。
     *
     * @return 仅 hasBusinessRequestId() 为真时使用。
     */
    std::uint64_t requestId() const noexcept;

    /**
     * @brief 获取柜台请求号存在标志。
     *
     * @return 柜台请求号存在标志。
     */
    bool hasCtpRequestId() const noexcept;

    /**
     * @brief 获取柜台请求号。
     *
     * @return 仅 hasCtpRequestId() 为真时使用。
     */
    int ctpRequestId() const noexcept;

    /**
     * @brief 获取失败的操作。
     *
     * @return 失败的操作。
     */
    Operation operation() const noexcept;

    /**
     * @brief 获取委托引用。
     *
     * @return 事件拥有的引用，批量操作或缺少回显时为空。
     */
    const std::string& orderRef() const noexcept;

    /**
     * @brief 获取错误信息。
     *
     * @return 由事件持有的错误信息只读引用。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 获取报单请求回显。
     *
     * @return 借用事件持有的回显，缺失或操作不匹配时返回空指针。
     */
    const AsterOrderRequest* insertRequest() const noexcept;

    /**
     * @brief 获取撤改单回报。
     *
     * @return 借用事件持有的回显，缺失或操作不匹配时返回空指针。
     */
    const AsterOrderActionReport* actionReport() const noexcept;

    /**
     * @brief 获取条件单错误回报。
     *
     * @return 借用事件持有的回显，缺失或操作不匹配时返回空指针。
     */
    const AsterTd::ErrorConditionalOrder* conditionalOrder() const noexcept;

    /**
     * @brief 获取批量操作错误回报。
     *
     * @return 借用事件持有的回显，缺失或操作不匹配时返回空指针。
     */
    const AsterTd::BatchOrderAction* batchAction() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterOrderErrorEvent。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取事件来源。
     *
     * @return 实际发布接口或引擎的名称。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return 当前事件的业务含义。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return 所属业务类别。
     */
    Category category() const noexcept override;

private:
    bool m_hasBusinessRequestId; ///< 业务请求号存在标志。
    std::uint64_t m_requestId; ///< 业务请求号。
    bool m_hasCtpRequestId; ///< 柜台请求号存在标志。
    int m_ctpRequestId; ///< 柜台请求号。
    Operation m_operation; ///< 失败的操作。
    std::string m_orderRef; ///< 委托引用。
    AsterError m_error; ///< 错误信息。
    std::variant<std::monostate, AsterOrderRequest, AsterOrderActionReport,
                 AsterTd::ErrorConditionalOrder, AsterTd::BatchOrderAction> m_report; ///< 互斥的柜台回显，业务错误或缺失时为空。
};
