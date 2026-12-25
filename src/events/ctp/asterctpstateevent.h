#pragma once

#include <string_view>

#include "asterevent.h"

/**
 * @brief CTP 接口状态已改变。
 */
class AsterCtpStateEvent : public AsterEvent
{
public:
    enum class State
    {
        MdConnected,      ///< 行情前置已连接。
        MdDisconnected,   ///< 行情前置已断开。
        MdLoggedIn,       ///< 行情已登录。
        MdLoggedOut,      ///< 行情已登出。
        MdReady,          ///< 行情已就绪。
        TdConnected,      ///< 交易前置已连接。
        TdDisconnected,   ///< 交易前置已断开。
        TdAuthenticated,  ///< 交易认证已通过。
        TdLoggedIn,       ///< 交易已登录。
        TdLoggedOut,      ///< 交易已登出。
        TdReady           ///< 交易已就绪。
    };

public:
    /**
     * @brief 保存行情或交易接口的当前状态。
     *
     * @param state 当前 CTP 接口状态。
     */
    explicit AsterCtpStateEvent(State state);
    ~AsterCtpStateEvent() override = default;

public:
    /**
     * @brief 获取当前 CTP 接口状态。
     *
     * @return 当前 CTP 接口状态。
     */
    State state() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterCtpStateEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return 行情状态返回 "AsterMarketEngine"，交易状态返回 "AsterTradeEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "CTP 接口状态已改变"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return 行情状态返回 Market，交易状态返回 Trade。
     */
    AsterEvent::Category category() const noexcept override;

private:
    State m_state; ///< 当前 CTP 接口状态。
};
