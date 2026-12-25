#pragma once

#include <string>
#include <string_view>

#include "asterevent.h"

/**
 * @brief 策略状态已改变。
 */
class AsterStrategyStateEvent : public AsterEvent
{
public:
    enum class State
    {
        Stopped, ///< 已停止。
        Starting, ///< 启动中。
        AwaitingTakeover, ///< 等待接管确认。
        Running, ///< 运行中。
        Paused, ///< 已暂停。
        Recovering, ///< 恢复检查中。
        Stopping ///< 停止中。
    };

public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param strategyId 策略实例标识。
     * @param productCode 品种编码。
     * @param previousState 变化前的状态。
     * @param currentState 变化后的状态。
     */
    AsterStrategyStateEvent(const std::string& strategyId,
                            const std::string& productCode,
                            State previousState,
                            State currentState);
    ~AsterStrategyStateEvent() override = default;

public:
    /**
     * @brief 获取策略实例标识。
     *
     * @return 策略实例标识。
     */
    const std::string& strategyId() const noexcept;

    /**
     * @brief 获取品种编码。
     *
     * @return 品种编码。
     */
    const std::string& productCode() const noexcept;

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
     * @return "AsterStrategyStateEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterStrategyEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "策略状态已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Strategy。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_strategyId; ///< 策略实例标识。
    std::string m_productCode; ///< 品种编码。
    State m_previousState; ///< 变化前的状态。
    State m_currentState; ///< 变化后的状态。
};
