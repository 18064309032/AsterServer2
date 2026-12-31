#pragma once

#include "asterevent.h"
#include "astertick.h"
#include "astertime.h"

/**
 * @brief 行情 API 的未校时行情广播通知，按值或共享只读快照持有载荷。
 */
class AsterMdTickEvent final : public AsterEvent
{
public:
    /**
     * @brief 复制输入，调用结束后不借用原始数据。
     *
     * @param tick 待合约映射及日历校时的行情。
     * @param updateTime 柜台原始日内更新时间。
     */
    AsterMdTickEvent(const AsterTick& tick, const AsterTime& updateTime);

public:
    /**
     * @brief 读取待合约映射及日历校时的行情。
     *
     * @return 保存的值；引用有效期至事件销毁。
     */
    const AsterTick& tick() const noexcept;

    /**
     * @brief 读取柜台原始日内更新时间。
     *
     * @return 保存的值；引用有效期至事件销毁。
     */
    const AsterTime& updateTime() const noexcept;

public:
    /**
     * @brief 复制载荷、创建时间和接受状态。
     *
     * @return 独立事件副本，由调用方释放。
     */
    AsterMdTickEvent* clone() const override;

private:
    AsterTick m_tick; ///< 待合约映射及日历校时的行情。
    AsterTime m_updateTime; ///< 柜台原始日内更新时间。
};
