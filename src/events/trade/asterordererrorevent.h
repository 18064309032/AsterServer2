#pragma once

#include <cstdint>
#include <string>
#include <string_view>

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 委托操作失败。
 */
class AsterOrderErrorEvent : public AsterEvent
{
public:
    enum class Operation
    {
        Insert, ///< 报单。
        Cancel ///< 撤单。
    };

public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param requestId 业务请求号。
     * @param operation 失败的操作。
     * @param orderRef 委托引用。
     * @param error 错误信息。
     */
    AsterOrderErrorEvent(std::uint64_t requestId,
                         Operation operation,
                         const std::string& orderRef,
                         const AsterError& error);
    ~AsterOrderErrorEvent() override = default;

public:
    /**
     * @brief 获取业务请求号。
     *
     * @return 业务请求号。
     */
    std::uint64_t requestId() const noexcept;

    /**
     * @brief 获取失败的操作。
     *
     * @return 失败的操作。
     */
    Operation operation() const noexcept;

    /**
     * @brief 获取委托引用。
     *
     * @return 委托引用。
     */
    const std::string& orderRef() const noexcept;

    /**
     * @brief 获取错误信息。
     *
     * @return 错误信息。
     */
    const AsterError& error() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterOrderErrorEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterTradeEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "委托操作失败"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Trade。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::uint64_t m_requestId; ///< 业务请求号。
    Operation m_operation; ///< 失败的操作。
    std::string m_orderRef; ///< 委托引用。
    AsterError m_error; ///< 错误信息。
};
