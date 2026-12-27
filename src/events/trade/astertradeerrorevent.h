#pragma once

#include <string_view>

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 交易引擎业务异常或交易接口通用错误响应。
 */
class AsterTradeErrorEvent : public AsterEvent
{
public:
    enum class Kind
    {
        Business, ///< 交易业务异常。
        Response ///< 柜台通用错误响应。
    };

public:
    /**
     * @brief 保存交易引擎异常。
     *
     * @param error 本次响应错误。
     */
    explicit AsterTradeErrorEvent(const AsterError& error);

    /**
     * @brief 保存柜台通用错误响应。
     *
     * @param error 本次响应错误。
     * @param requestId 当前会话的柜台请求编号。
     * @param isLast 是否为本次响应末条。
     */
    AsterTradeErrorEvent(const AsterError& error, int requestId, bool isLast);
    ~AsterTradeErrorEvent() override = default;

public:
    /**
     * @brief 获取错误来源类型。
     *
     * @return 错误来源类型。
     */
    Kind kind() const noexcept;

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
     * @return AsterTradeErrorEvent。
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
    Kind m_kind; ///< 错误来源类型。
    AsterError m_error; ///< 响应错误。
    int m_requestId; ///< 柜台请求编号。
    bool m_isLast; ///< 末条标志。
};
