#pragma once

#include <memory>

#include "asteraccount.h"
#include "asterevent.h"
#include "asterserverconfig.h"

/**
 * @brief 系统启动通知，提供本次运行的账户和配置。
 */
class AsterSystemStartEvent final : public AsterEvent
{
public:
    /**
     * @brief 保存本次启动的配置快照，共享启动方提供的只读账户。
     *
     * @param account 当前账户，未选择或尚未加载时为空。
     * @param config 本次启动使用的服务器配置。
     */
    AsterSystemStartEvent(const std::shared_ptr<const AsterAccount>& account, const AsterServerConfig& config);

public:
    /**
     * @brief 获取启动方提供的当前账户。
     *
     * @return 只读账户的共享指针，未提供时为空。
     */
    std::shared_ptr<const AsterAccount> account() const noexcept;

    /**
     * @brief 获取本次启动的服务器配置。
     *
     * @return 配置快照的只读引用，在事件存活期间有效。
     */
    const AsterServerConfig& config() const noexcept;

public:
    /**
     * @brief 复制配置快照并共享原事件的账户。
     *
     * @return 保留创建时间和接受状态的事件副本，由调用方负责释放。
     */
    AsterSystemStartEvent* clone() const override;

private:
    std::shared_ptr<const AsterAccount> m_account; ///< 启动方提供的只读账户
    AsterServerConfig m_config; ///< 本次启动的服务器配置快照
};
