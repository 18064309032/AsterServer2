#pragma once

#include <string_view>

#include "asterevent.h"

/**
 * @brief 交易前置心跳告警。
 */
class AsterHeartbeatWarningEvent : public AsterEvent
{
public:
    /**
     * @brief 记录心跳间隔，不推断连接已断开。
     *
     * @param elapsedSeconds 距上次收到数据的秒数。
     */
    explicit AsterHeartbeatWarningEvent(int elapsedSeconds);
    ~AsterHeartbeatWarningEvent() override = default;

public:
    /**
     * @brief 获取距上次收到数据的秒数。
     *
     * @return 距上次收到数据的秒数。
     */
    int elapsedSeconds() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return AsterHeartbeatWarningEvent。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取事件来源。
     *
     * @return 实际发布接口或引擎的名称。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return 当前事件的业务含义。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return 所属业务类别。
     */
    Category category() const noexcept override;

private:
    int m_elapsedSeconds; ///< 距上次收到数据的秒数。
};
