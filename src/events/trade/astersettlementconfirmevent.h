#pragma once

#include <string_view>

#include "astererror.h"
#include "asterevent.h"
#include "astersettlementconfirm.h"

/**
 * @brief 结算确认。
 */
class AsterSettlementConfirmEvent : public AsterEvent
{
public:
    enum class Kind
    {
        Submit, ///< 提交结果。
        Query ///< 查询。
    };

public:
    /**
     * @brief 复制结算确认提交或查询响应。
     *
     * @param kind 结算确认类型。
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterSettlementConfirmEvent(
        Kind kind,
        const AsterSettlementConfirm* record,
        const AsterError& error,
        int requestId,
        bool isLast);
    ~AsterSettlementConfirmEvent() override = default;

public:
    /**
     * @brief 获取结算确认类型。
     *
     * @return 结算确认类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取结算确认快照。
     *
     * @return 事件持有的只读引用，仅在 hasRecord() 为真时有效。
     */
    const AsterSettlementConfirm& settlementConfirm() const noexcept;

    /**
     * @brief 获取是否包含柜台记录。
     *
     * @return 是否包含柜台记录。
     */
    bool hasRecord() const noexcept;

    /**
     * @brief 获取响应或回报错误。
     *
     * @return 由事件持有的响应或回报错误只读引用。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 获取柜台请求编号。
     *
     * @return 柜台请求编号。
     */
    int requestId() const noexcept;

    /**
     * @brief 获取是否为本次响应的末条。
     *
     * @return 是否为本次响应的末条。
     */
    bool isLast() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterSettlementConfirmEvent。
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
    Kind m_kind; ///< 结算确认类型。
    AsterSettlementConfirm m_settlementConfirm; ///< 结算确认快照。
    bool m_hasRecord; ///< 是否包含柜台记录。
    AsterError m_error; ///< 响应或回报错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 是否为本次响应的末条。
};
