#pragma once

#include "asteraccount.h"
#include "asterevent.h"

/**
 * @brief 当前选用账户变化通知，首次确定账户时也可发送，不表示柜台已登录或交易就绪。
 */
class AsterAccountChangedEvent final : public AsterEvent
{
public:
    /**
     * @brief 复制当前选用的账户资料，不借用原账户对象。
     *
     * @param account 已由业务流程确定的当前账户，不包含交易密码、资金密码或 AuthCode。
     */
    explicit AsterAccountChangedEvent(const AsterAccount& account);

public:
    /**
     * @brief 读取本次通知保存的账户快照。
     *
     * @return 事件持有的只读账户引用，在事件存活期间有效。
     */
    const AsterAccount& account() const noexcept;

public:
    /**
     * @brief 复制完整事件，保留账户快照、事件类型、创建时间和接受状态。
     *
     * @return 独立的事件副本，由调用方负责释放。
     */
    AsterAccountChangedEvent* clone() const override;

private:
    AsterAccount m_account; ///< 当前选用账户的资料快照。
};
