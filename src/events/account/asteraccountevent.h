#pragma once

#include <string_view>

#include "asteraccount.h"
#include "asterevent.h"

/**
 * @brief 账户资金已更新。
 */
class AsterAccountEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param account 账户资金快照。
     */
    explicit AsterAccountEvent(const AsterAccount& account);
    ~AsterAccountEvent() override = default;

public:
    /**
     * @brief 获取账户资金快照。
     *
     * @return 账户资金快照。
     */
    const AsterAccount& account() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterAccountEvent"。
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
     * @return "账户资金已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Account。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterAccount m_account; ///< 账户资金快照。
};
