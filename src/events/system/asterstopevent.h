#pragma once

#include "asterevent.h"

class AsterStopEvent final : public AsterEvent
{
public:
    enum class Reason
    {
        Requested,
        Signal,
        Failure
    };

public:
    /**
     * @brief 所有异步收尾完成后进行同步通知。
     *
     * @param reason 停止原因。
     */
    explicit AsterStopEvent(AsterStopEvent::Reason reason);

public:
    /**
     * @brief 读取停止原因。
     *
     * @return 触发停机的原因。
     */
    AsterStopEvent::Reason reason() const;

private:
    AsterStopEvent::Reason m_reason; ///< 退出原因。
};
