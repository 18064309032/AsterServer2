#pragma once

#include <string>
#include <string_view>

#include "asterevent.h"

/**
 * @brief 风控限制已改变。
 */
class AsterRiskLimitEvent : public AsterEvent
{
public:
    enum class Action
    {
        Alert, ///< 告警。
        Reject, ///< 拒绝请求。
        BlockOpen, ///< 禁止开仓。
        CancelOpen, ///< 撤销开仓委托。
        PauseStrategy, ///< 暂停策略。
        StopStrategy ///< 停止策略。
    };

public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param ruleId 风控规则标识。
     * @param accountId 账户标识。
     * @param productCode 品种编码，空表示账户范围。
     * @param action 规则处置动作。
     * @param active 限制是否生效。
     * @param reason 触发或解除原因。
     */
    AsterRiskLimitEvent(const std::string& ruleId,
                        const std::string& accountId,
                        const std::string& productCode,
                        Action action,
                        bool active,
                        const std::string& reason);
    ~AsterRiskLimitEvent() override = default;

public:
    /**
     * @brief 获取风控规则标识。
     *
     * @return 风控规则标识。
     */
    const std::string& ruleId() const noexcept;

    /**
     * @brief 获取账户标识。
     *
     * @return 账户标识。
     */
    const std::string& accountId() const noexcept;

    /**
     * @brief 获取品种编码，空表示账户范围。
     *
     * @return 品种编码，空表示账户范围。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 获取规则处置动作。
     *
     * @return 规则处置动作。
     */
    Action action() const noexcept;

    /**
     * @brief 获取限制是否生效。
     *
     * @return 限制是否生效。
     */
    bool active() const noexcept;

    /**
     * @brief 获取触发或解除原因。
     *
     * @return 触发或解除原因。
     */
    const std::string& reason() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterRiskLimitEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterRiskEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "风控限制已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Risk。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_ruleId; ///< 风控规则标识。
    std::string m_accountId; ///< 账户标识。
    std::string m_productCode; ///< 品种编码，空表示账户范围。
    Action m_action; ///< 规则处置动作。
    bool m_active; ///< 限制是否生效。
    std::string m_reason; ///< 触发或解除原因。
};
