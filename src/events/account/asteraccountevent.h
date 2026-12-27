#pragma once

#include <string_view>

#include "asteraccount.h"
#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 资金账户的业务更新和柜台查询结果。先按 kind() 分流，查询末条允许没有记录。
 */
class AsterAccountEvent : public AsterEvent
{
public:
    enum class Kind
    {
        Update, ///< 业务状态更新。
        Query ///< 柜台查询。
    };

    enum class Scope
    {
        Investor, ///< 投资者。
        SecAgent ///< 二级代理。
    };

public:
    /**
     * @brief 保存资金账户状态更新快照。
     *
     * @param account 资金账户快照。
     */
    explicit AsterAccountEvent(const AsterAccount& account);

    /**
     * @brief 保存一条查询响应，空指针只表示没有记录，仍保留错误和末条标志。
     *
     * @param scope 账户范围。
     * @param record 仅在构造期间借用，非空时复制记录。
     * @param error 本次响应错误。
     * @param requestId 当前会话的柜台请求编号。
     * @param isLast 是否为本次响应末条。
     */
    AsterAccountEvent(
        Scope scope,
        const AsterAccount* record,
        const AsterError& error,
        int requestId,
        bool isLast);
    ~AsterAccountEvent() override = default;

public:
    /**
     * @brief 获取数据来源类型。
     *
     * @return 数据来源类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取账户范围。
     *
     * @return 账户范围。
     */
    Scope scope() const noexcept;

    /**
     * @brief 获取资金账户快照。
     *
     * @return 由事件持有的资金账户快照只读引用。
     */
    const AsterAccount& account() const noexcept;

    /**
     * @brief 获取记录存在标志。
     *
     * @return 柜台提供记录时为真，即使记录字段全为零。
     */
    bool hasRecord() const noexcept;

    /**
     * @brief 获取响应错误。
     *
     * @return 由事件持有的响应错误只读引用。
     */
    const AsterError& error() const noexcept;

    /**
     * @brief 获取柜台请求编号。
     *
     * @return 柜台请求编号。
     */
    int requestId() const noexcept;

    /**
     * @brief 获取末条标志。
     *
     * @return 仅查询响应使用，空记录也可能是末条。
     */
    bool isLast() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterAccountEvent。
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
    Kind m_kind; ///< 数据来源类型。
    Scope m_scope; ///< 账户范围。
    AsterAccount m_account; ///< 资金账户快照。
    bool m_hasRecord; ///< 记录存在标志。
    AsterError m_error; ///< 响应错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 末条标志。
};
