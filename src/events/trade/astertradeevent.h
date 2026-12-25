#pragma once

#include <string_view>

#include "asterevent.h"
#include "astertrade.h"

/**
 * @brief 收到成交回报。
 */
class AsterTradeEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param trade 成交快照。
     */
    explicit AsterTradeEvent(const AsterTrade& trade);
    ~AsterTradeEvent() override = default;

public:
    /**
     * @brief 获取成交快照。
     *
     * @return 成交快照。
     */
    const AsterTrade& trade() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterTradeEvent"。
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
     * @return "收到成交回报"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Trade。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterTrade m_trade; ///< 成交快照。
};
