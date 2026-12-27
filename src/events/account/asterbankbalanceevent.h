#pragma once

#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 银行余额。
 */
class AsterBankBalanceEvent : public AsterEvent
{
public:
    enum class Kind
    {
        Report, ///< 余额通知。
        Error, ///< 错误。
        Response ///< 请求响应。
    };

public:
    /**
     * @brief 按值保存余额通知。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     */
    explicit AsterBankBalanceEvent(const AsterTd::NotifyQueryAccount* record);

    /**
     * @brief 按值保存错误。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     */
    AsterBankBalanceEvent(const AsterTd::ReqQueryAccount* record, const AsterError& error);

    /**
     * @brief 按值保存请求响应。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterBankBalanceEvent(
        const AsterTd::ReqQueryAccount* record,
        const AsterError& error,
        int requestId,
        bool isLast);
    ~AsterBankBalanceEvent() override = default;

public:
    /**
     * @brief 获取银行余额类型。
     *
     * @return 银行余额类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取余额通知记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::NotifyQueryAccount* notifyQueryAccount() const noexcept;

    /**
     * @brief 获取错误、请求响应记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::ReqQueryAccount* reqQueryAccount() const noexcept;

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
     * @return AsterBankBalanceEvent。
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
    Kind m_kind; ///< 银行余额类型。
    std::variant<std::monostate,
                 AsterTd::NotifyQueryAccount,
                 AsterTd::ReqQueryAccount> m_record; ///< 当前业务记录，空记录使用 monostate。
    AsterError m_error; ///< 响应或回报错误。
    bool m_hasRequestId; ///< 是否携带请求编号。
    int m_requestId; ///< 柜台请求编号，仅在 hasRequestId() 为真时有效。
    bool m_isLast; ///< 是否为响应末条，异步通知和错误回报不设置末条。
};
