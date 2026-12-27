#pragma once

#include <string_view>
#include <variant>

#include "astererror.h"
#include "asterevent.h"
#include "astertdrecords.h"

/**
 * @brief 询价。
 */
class AsterForQuoteEvent : public AsterEvent
{
public:
    enum class Kind
    {
        InsertResponse, ///< 录入响应。
        Query, ///< 查询。
        InsertError, ///< 录入错误。
        Inquiry ///< 收到询价。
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
    AsterForQuoteEvent(const AsterTd::InputForQuote* record, const AsterError& error, int requestId, bool isLast);

    /**
     * @brief 按值保存查询。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     * @param requestId 柜台请求编号。
     * @param isLast 是否为响应末条。
     */
    AsterForQuoteEvent(const AsterTd::ForQuote* record, const AsterError& error, int requestId, bool isLast);

    /**
     * @brief 按值保存录入错误。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     * @param error 柜台返回的错误。
     */
    AsterForQuoteEvent(const AsterTd::InputForQuote* record, const AsterError& error);

    /**
     * @brief 按值保存收到询价。
     *
     * @param record 仅构造期间借用，nullptr 表示无记录。
     */
    explicit AsterForQuoteEvent(const AsterTd::ForQuoteRsp* record);
    ~AsterForQuoteEvent() override = default;

public:
    /**
     * @brief 获取询价类型。
     *
     * @return 询价类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取录入响应、录入错误记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::InputForQuote* inputForQuote() const noexcept;

    /**
     * @brief 获取查询记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::ForQuote* forQuote() const noexcept;

    /**
     * @brief 获取收到询价记录。
     *
     * @return 事件持有的记录指针，类型不符或无记录时返回 nullptr。
     */
    const AsterTd::ForQuoteRsp* forQuoteRsp() const noexcept;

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
     * @return AsterForQuoteEvent。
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
    Kind m_kind; ///< 询价类型。
    std::variant<std::monostate,
                 AsterTd::InputForQuote,
                 AsterTd::ForQuote,
                 AsterTd::ForQuoteRsp> m_record; ///< 当前业务记录，空记录使用 monostate。
    AsterError m_error; ///< 响应或回报错误。
    bool m_hasRequestId; ///< 是否携带请求编号。
    int m_requestId; ///< 柜台请求编号，仅在 hasRequestId() 为真时有效。
    bool m_isLast; ///< 是否为响应末条，异步通知和错误回报不设置末条。
};
