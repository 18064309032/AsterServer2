#pragma once

#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 预埋委托。
 */
class AsterParkedOrderEvent : public AsterEvent
{
public:
    enum class Operation
    {
        Insert, ///< 录入。
        Query, ///< 查询。
        Remove ///< 删除。
    };

    enum class Target
    {
        Order, ///< 预埋报单。
        Action ///< 预埋撤单。
    };

    enum class Mode
    {
        Insert, ///< 录入。
        Query ///< 查询。
    };

public:
    /**
     * @brief 复制预埋记录，操作仅限录入或查询。
     *
     * @param mode 录入或查询。
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterParkedOrderEvent(
        Mode mode,
        const AsterTd::ParkedOrder* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 复制预埋记录，操作仅限录入或查询。
     *
     * @param mode 录入或查询。
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterParkedOrderEvent(
        Mode mode,
        const AsterTd::ParkedOrderAction* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存删预埋单。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterParkedOrderEvent(
        const AsterTd::RemoveParkedOrder* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存删预埋撤单。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterParkedOrderEvent(
        const AsterTd::RemoveParkedOrderAction* record,
        const AsterError& error,
        int requestId,
        bool isLast);
    ~AsterParkedOrderEvent() override = default;

public:
    /**
     * @brief 获取预埋操作。
     *
     * @return 预埋操作。
     */
    Operation operation() const noexcept;

    /**
     * @brief 获取预埋对象。
     *
     * @return 预埋对象。
     */
    Target target() const noexcept;

    /**
     * @brief 获取预埋单录入、查预埋单记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::ParkedOrder* parkedOrder() const noexcept;

    /**
     * @brief 获取预埋撤单录入、查预埋撤单记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::ParkedOrderAction* parkedOrderAction() const noexcept;

    /**
     * @brief 获取删预埋单记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::RemoveParkedOrder* removeParkedOrder() const noexcept;

    /**
     * @brief 获取删预埋撤单记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::RemoveParkedOrderAction* removeParkedOrderAction() const noexcept;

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
     * @return AsterParkedOrderEvent。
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
    Operation m_operation; ///< 预埋操作。
    Target m_target; ///< 预埋对象。
    std::variant<std::monostate,
                 AsterTd::ParkedOrder,
                 AsterTd::ParkedOrderAction,
                 AsterTd::RemoveParkedOrder,
                 AsterTd::RemoveParkedOrderAction> m_record; ///< 当前业务记录，空记录使用 monostate。
    AsterError m_error; ///< 响应或回报错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 是否为本次响应的末条。
};
