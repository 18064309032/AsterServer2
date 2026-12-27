#pragma once

#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 银期账户。
 */
class AsterBankAccountEvent : public AsterEvent
{
public:
    enum class Kind
    {
        Registration, ///< 登记查询。
        Open, ///< 开户。
        Cancel, ///< 销户。
        Change ///< 变更。
    };

public:
    /**
     * @brief 按值保存登记查询。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterBankAccountEvent(
        const AsterTd::Accountregister* record,
        const AsterError& error,
        int requestId,
        bool isLast);

    /**
     * @brief 按值保存开户。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     */
    explicit AsterBankAccountEvent(const AsterTd::OpenAccount* record);

    /**
     * @brief 按值保存销户。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     */
    explicit AsterBankAccountEvent(const AsterTd::CancelAccount* record);

    /**
     * @brief 按值保存变更。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     */
    explicit AsterBankAccountEvent(const AsterTd::ChangeAccount* record);
    ~AsterBankAccountEvent() override = default;

public:
    /**
     * @brief 获取银期账户类型。
     *
     * @return 银期账户类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取登记查询记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::Accountregister* registration() const noexcept;

    /**
     * @brief 获取开户记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::OpenAccount* openAccount() const noexcept;

    /**
     * @brief 获取销户记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::CancelAccount* cancelAccount() const noexcept;

    /**
     * @brief 获取变更记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::ChangeAccount* changeAccount() const noexcept;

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
     * @return AsterBankAccountEvent。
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
    Kind m_kind; ///< 银期账户类型。
    std::variant<std::monostate,
                 AsterTd::Accountregister,
                 AsterTd::OpenAccount,
                 AsterTd::CancelAccount,
                 AsterTd::ChangeAccount> m_record; ///< 当前业务记录，空记录使用 monostate。
    AsterError m_error; ///< 响应或回报错误。
    bool m_hasRequestId; ///< 是否携带请求编号。
    int m_requestId; ///< 柜台请求编号，仅在 hasRequestId() 为真时有效。
    bool m_isLast; ///< 是否为响应末条，异步通知和错误回报不设置末条。
};
