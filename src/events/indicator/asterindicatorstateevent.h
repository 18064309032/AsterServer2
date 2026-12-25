#pragma once

#include <string>
#include <string_view>

#include "asterevent.h"
#include "asterinterval.h"

/**
 * @brief 指标状态已改变。
 */
class AsterIndicatorStateEvent : public AsterEvent
{
public:
    enum class State
    {
        WarmingUp, ///< 预热中。
        InsufficientData, ///< 历史数据不足。
        Ready ///< 已就绪。
    };

public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param indicatorId 指标标识。
     * @param instrumentCode 标准合约编码。
     * @param interval 计算周期。
     * @param previousState 变化前的状态。
     * @param currentState 变化后的状态。
     */
    AsterIndicatorStateEvent(const std::string& indicatorId,
                             const std::string& instrumentCode,
                             const AsterInterval& interval,
                             State previousState,
                             State currentState);
    ~AsterIndicatorStateEvent() override = default;

public:
    /**
     * @brief 获取指标标识。
     *
     * @return 指标标识。
     */
    const std::string& indicatorId() const noexcept;

    /**
     * @brief 获取标准合约编码。
     *
     * @return 标准合约编码。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 获取计算周期。
     *
     * @return 计算周期。
     */
    const AsterInterval& interval() const noexcept;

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
     * @return "AsterIndicatorStateEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterIndicatorEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "指标状态已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Indicator。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_indicatorId; ///< 指标标识。
    std::string m_instrumentCode; ///< 标准合约编码。
    AsterInterval m_interval; ///< 计算周期。
    State m_previousState; ///< 变化前的状态。
    State m_currentState; ///< 变化后的状态。
};
