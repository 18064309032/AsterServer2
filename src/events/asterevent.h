#pragma once

#include <cstdint>

#include "asterdatetime.h"

class AsterEvent
{
public:
    /**
     * @brief 销毁事件，自有载荷随事件释放。
     */
    virtual ~AsterEvent() = default;

public:
    /**
     * @brief 读取进程内事件编号，复制事件保留原编号。
     *
     * @return 事件编号，不作为业务序号。
     */
    std::uint64_t id() const;

    /**
     * @brief 获取创建时间。
     *
     * @return 系统时钟时间点。
     */
    AsterDateTime createdAt() const;

protected:
    /**
     * @brief 派生事件在创建时取得编号和时间。
     */
    AsterEvent();

private:
    std::uint64_t m_id; ///< 事件实例编号。
    AsterDateTime m_createdAt; ///< 本地创建时间。
};
