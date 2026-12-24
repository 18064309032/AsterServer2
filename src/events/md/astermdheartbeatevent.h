#pragma once

#include "asterevent.h"

/**
 * @brief 行情心跳警告。
 */
class AsterMdHeartbeatEvent : public AsterEvent
{
public:
    /**
     * @brief 创建行情心跳警告事件。
     *
     * @param seconds 距上次收到数据的秒数。
     */
    explicit AsterMdHeartbeatEvent(int seconds) noexcept;

public:
    /**
     * @brief 读取距上次收到数据的秒数。
     *
     * @return 距上次收到数据的秒数。
     */
    int seconds() const noexcept;

private:
    int m_seconds; ///< 距上次收到数据的秒数。
};
