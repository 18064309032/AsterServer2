#pragma once

#include "asterevent.h"
#include "asterserverconfig.h"

/**
 * @brief 系统启动通知，提供本次运行的服务器配置。
 */
class AsterSystemStartEvent final : public AsterEvent
{
public:
    /**
     * @brief 保存本次启动的配置快照。
     *
     * @param config 本次启动使用的服务器配置。
     */
    explicit AsterSystemStartEvent(const AsterServerConfig& config);

public:
    /**
     * @brief 获取本次启动的服务器配置。
     *
     * @return 配置快照的只读引用，在事件存活期间有效。
     */
    const AsterServerConfig& config() const noexcept;

public:
    /**
     * @brief 复制启动事件及其配置快照。
     *
     * @return 保留创建时间和接受状态的事件副本，由调用方负责释放。
     */
    AsterSystemStartEvent* clone() const override;

private:
    AsterServerConfig m_config; ///< 本次启动的服务器配置快照
};
