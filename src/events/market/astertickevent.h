#pragma once

#include <string>
#include <string_view>

#include "astererror.h"
#include "asterevent.h"
#include "astertick.h"

/**
 * @brief 行情的实时通知和柜台查询结果。先按 kind() 分流，查询末条允许没有记录。
 */
class AsterTickEvent : public AsterEvent
{
public:
    enum class Kind
    {
        Realtime, ///< 实时通知。
        Query ///< 柜台查询。
    };

public:
    /**
     * @brief 保存实时行情快照。
     *
     * @param tick 行情快照。
     */
    explicit AsterTickEvent(const AsterTick& tick);

    /**
     * @brief 保存一条查询响应，空指针只表示没有记录，仍保留错误和末条标志。
     *
     * @param record 构造时复制行情快照，空指针表示没有记录。
     * @param exchangeCode 柜台返回的交易所编码。
     * @param error 本次响应错误。
     * @param requestId 当前会话的柜台请求编号。
     * @param isLast 是否为本次响应末条。
     */
    AsterTickEvent(
        const AsterTick* record,
        const std::string& exchangeCode,
        const AsterError& error,
        int requestId,
        bool isLast);
    ~AsterTickEvent() override = default;

public:
    /**
     * @brief 获取数据来源类型。
     *
     * @return 数据来源类型。
     */
    Kind kind() const noexcept;

    /**
     * @brief 获取行情快照。
     *
     * @return 由事件持有，查询路径保留原生合约编码，不表示实时行情。
     */
    const AsterTick& tick() const noexcept;

    /**
     * @brief 获取查询记录中的交易所编码。
     *
     * @return 由事件持有的查询记录中的交易所编码只读引用。
     */
    const std::string& exchangeCode() const noexcept;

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
     * @return AsterTickEvent。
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
    AsterTick m_tick; ///< 行情快照。
    std::string m_exchangeCode; ///< 查询记录中的交易所编码。
    bool m_hasRecord; ///< 记录存在标志。
    AsterError m_error; ///< 响应错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 末条标志。
};
