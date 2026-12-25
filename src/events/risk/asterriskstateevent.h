#pragma once

#include <string_view>

#include "asterevent.h"

/**
 * @brief 风控状态已改变。
 */
class AsterRiskStateEvent : public AsterEvent
{
public:
    enum class State
    {
        Initializing, ///< 初始化中。
        Loading, ///< 加载规则。
        Recovering, ///< 恢复限制中。
        Ready ///< 已就绪。
    };

public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param previousState 变化前的状态。
     * @param currentState 变化后的状态。
     */
    AsterRiskStateEvent(State previousState, State currentState);
    ~AsterRiskStateEvent() override = default;

public:
    /**
     * @brief 获取变化前的状态。
     *
     * @return 变化前的状态。
     */
    State previousState() const noexcept;

    /**
     * @brief 获取变化后的状态。
     *
     * @return 变化后的状态。
     */
    State currentState() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterRiskStateEvent"。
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
     * @return "风控状态已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Risk。
     */
    AsterEvent::Category category() const noexcept override;

private:
    State m_previousState; ///< 变化前的状态。
    State m_currentState; ///< 变化后的状态。
};
