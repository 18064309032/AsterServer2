#pragma once

#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 期权自对冲。
 */
class AsterOptionSelfCloseEvent : public AsterEvent
{
public:
    enum class Kind
    {
        InsertResponse, ///< 录入响应。
        ActionResponse, ///< 操作响应。
        Query, ///< 查询。
        Realtime, ///< 实时。
        InsertError, ///< 录入错误。
        ActionError ///< 操作错误。
    };

public:
    /**
     * @brief 按值保存录入响应。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterOptionSelfCloseEvent(
        const AsterTd::InputOptionSelfClose* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存操作响应。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterOptionSelfCloseEvent(
        const AsterTd::InputOptionSelfCloseAction* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存查询。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterOptionSelfCloseEvent(
        const AsterTd::OptionSelfClose* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存实时。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     */
    explicit AsterOptionSelfCloseEvent(const AsterTd::OptionSelfClose* record);

    /**
     * @brief 按值保存录入错误。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     */
    AsterOptionSelfCloseEvent(const AsterTd::InputOptionSelfClose* record, const AsterError& error);

    /**
     * @brief 按值保存操作错误。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     */
    AsterOptionSelfCloseEvent(const AsterTd::OptionSelfCloseAction* record, const AsterError& error);
    ~AsterOptionSelfCloseEvent() override = default;

public:
    /**
     * @brief 获取期权自对冲类型。
     *
     * @return 期权自对冲类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取录入响应、录入错误记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::InputOptionSelfClose* inputOptionSelfClose() const noexcept;

    /**
     * @brief 获取操作响应记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::InputOptionSelfCloseAction* inputOptionSelfCloseAction() const noexcept;

    /**
     * @brief 获取查询、实时记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::OptionSelfClose* optionSelfClose() const noexcept;

    /**
     * @brief 获取操作错误记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::OptionSelfCloseAction* optionSelfCloseAction() const noexcept;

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
     * @brief 获取是否携带请求编号。
     *
     * @return 是否携带请求编号。
     */
    bool hasRequestId() const noexcept;

    /**
     * @brief 获取柜台请求编号，仅在 hasRequestId() 为真时有效。
     *
     * @return 柜台请求编号，仅在 hasRequestId() 为真时有效。
     */
    int requestId() const noexcept;

    /**
     * @brief 获取是否为响应末条，异步通知和错误回报不设置末条。
     *
     * @return 是否为响应末条，异步通知和错误回报不设置末条。
     */
    bool isLast() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterOptionSelfCloseEvent。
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
    Kind m_kind; ///< 期权自对冲类型。
    std::variant<std::monostate,
                 AsterTd::InputOptionSelfClose,
                 AsterTd::InputOptionSelfCloseAction,
                 AsterTd::OptionSelfClose,
                 AsterTd::OptionSelfCloseAction> m_record; ///< 当前业务记录，空记录使用 monostate。
    AsterError m_error; ///< 响应或回报错误。
    bool m_hasRequestId; ///< 是否携带请求编号。
    int m_requestId; ///< 柜台请求编号，仅在 hasRequestId() 为真时有效。
    bool m_isLast; ///< 是否为响应末条，异步通知和错误回报不设置末条。
};
