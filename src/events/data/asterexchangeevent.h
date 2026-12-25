#pragma once

#include <string_view>

#include "asterevent.h"
#include "asterexchange.h"

/**
 * @brief 交易所资料已更新。
 */
class AsterExchangeEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param exchange 交易所资料。
     */
    explicit AsterExchangeEvent(const AsterExchange& exchange);
    ~AsterExchangeEvent() override = default;

public:
    /**
     * @brief 获取交易所资料。
     *
     * @return 交易所资料。
     */
    const AsterExchange& exchange() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterExchangeEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterDataEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "交易所资料已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Data。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterExchange m_exchange; ///< 交易所资料。
};
