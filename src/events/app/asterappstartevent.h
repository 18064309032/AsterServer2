#pragma once

#include <optional>

#include "asterevent.h"
#include "asterserverconfig.h"

/**
 * @brief 应用启动指令，生命周期对象向业务引擎广播时携带已校验的配置。
 */
class AsterAppStartEvent final : public AsterEvent
{
public:
    /**
     * @brief 创建不带配置的应用启动请求，供应用决定是否启动业务。
     */
    AsterAppStartEvent();

    /**
     * @brief 复制启动配置，创建发给业务引擎的启动指令。
     *
     * @param config 本次启动使用的服务器配置。
     */
    explicit AsterAppStartEvent(const AsterServerConfig& config);

public:
    /**
     * @brief 读取启动配置，仅用于携带配置的业务启动指令。
     *
     * @return 事件持有的只读配置引用，在事件存活期间有效。
     * @throws std::bad_optional_access 对不带配置的启动请求读取配置。
     */
    const AsterServerConfig& config() const;

public:
    /**
     * @brief 复制完整事件及可选配置，保留创建时间和接受状态。
     *
     * @return 独立的事件副本，由调用方负责释放。
     */
    AsterAppStartEvent* clone() const override;

private:
    std::optional<AsterServerConfig> m_config; ///< 业务启动配置快照，初始启动请求不携带配置。
};
