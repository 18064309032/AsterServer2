#pragma once

#include <string_view>

#include "asterevent.h"

/**
 * @brief 数据引擎状态已改变。
 */
class AsterDataStateEvent : public AsterEvent
{
public:
    enum class State
    {
        Disconnected, ///< 未连接。
        Connecting, ///< 连接中。
        Loading, ///< 加载基础资料。
        Ready ///< 已就绪。
    };

public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param previousState 变化前的状态。
     * @param currentState 变化后的状态。
     */
    AsterDataStateEvent(State previousState, State currentState);
    ~AsterDataStateEvent() override = default;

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
     * @return "AsterDataStateEvent"。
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
     * @return "数据引擎状态已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Data。
     */
    AsterEvent::Category category() const noexcept override;

private:
    State m_previousState; ///< 变化前的状态。
    State m_currentState; ///< 变化后的状态。
};
