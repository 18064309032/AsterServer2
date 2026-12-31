#pragma once

#include "asterevent.h"

/**
 * @brief 应用停止指令，由生命周期对象在数据库资源释放前广播给业务引擎。
 */
class AsterAppStopEvent final : public AsterEvent
{
public:
    enum class Reason
    {
        Requested, ///< 主动请求停止。
        Signal, ///< 收到停止信号。
        Failure ///< 发生故障。
    };

    /**
     * @brief 保存本次停止请求的退出码和原因，不执行停止操作。
     *
     * @param code 应用停止后返回的退出码，0 表示正常结束。
     * @param reason 本次停止的原因。
     */
    AsterAppStopEvent(int code, Reason reason);

public:
    /**
     * @brief 读取请求指定的退出码。
     *
     * @return 应用停止后应返回的退出码。
     */
    int code() const noexcept;

    /**
     * @brief 读取停止原因。
     *
     * @return 本次停止请求保存的原因。
     */
    Reason reason() const noexcept;

public:
    /**
     * @brief 复制完整事件、退出码和原因，保留创建时间和接受状态。
     *
     * @return 独立的事件副本，由调用方负责释放。
     */
    AsterAppStopEvent* clone() const override;

private:
    int m_code; ///< 本次停止请求指定的退出码。
    Reason m_reason; ///< 本次停止的原因。
};
