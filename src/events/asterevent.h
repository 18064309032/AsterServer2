#pragma once

#include <atomic>
#include <chrono>
#include <cstdint>

#include "asterdatetime.h"
#include "astertypedef.h"

/**
 * @brief 事件值对象的公共基类，由具体事件管理生命周期。
 */
class AsterEvent
{
protected:
    /**
     * @brief 为新事件分配进程内编号并记录创建时间。
     *
     * @param type 具体的业务事件类型。
     */
    explicit AsterEvent(Aster::EventType type) noexcept;

    /**
     * @brief 通过具体事件类型销毁对象。
     */
    ~AsterEvent() = default;

    /**
     * @brief 复制事件身份及创建时间。
     *
     * @param other 原事件。
     */
    AsterEvent(const AsterEvent& other) = default;

    /**
     * @brief 移动时保留事件身份及创建时间。
     *
     * @param other 原事件。
     */
    AsterEvent(AsterEvent&& other) noexcept = default;

    /**
     * @brief 复制原事件的身份及创建时间。
     *
     * @param other 原事件。
     *
     * @return 当前事件。
     */
    AsterEvent& operator=(const AsterEvent& other) = default;

    /**
     * @brief 移动原事件的身份及创建时间。
     *
     * @param other 原事件。
     *
     * @return 当前事件。
     */
    AsterEvent& operator=(AsterEvent&& other) noexcept = default;

public:
    /**
     * @brief 区分共用负载的业务事件。
     *
     * @return 构造时指定的事件类型。
     */
    Aster::EventType type() const noexcept;

    /**
     * @brief 读取进程内事件编号。
     *
     * @return 从 1 开始分配的编号，副本与原事件相同。
     */
    std::uint64_t id() const noexcept;

    /**
     * @brief 读取系统时钟记录的创建时间。
     *
     * @return 自 Unix 纪元起的微秒数。
     */
    std::int64_t timestamp() const noexcept;

    /**
     * @brief 将创建时间转换为本地时间。
     *
     * @return 毫秒精度的创建日期时间。
     */
    AsterDateTime dateTime() const;

    /**
     * @brief 使用单调时钟计算事件创建后的时长。
     *
     * @return 已经过的整毫秒数。
     */
    std::int64_t elapsed() const noexcept;

    /**
     * @brief 使用单调时钟计算事件创建后的时长。
     *
     * @return 已经过的整微秒数。
     */
    std::int64_t elapsedMicroseconds() const noexcept;

    /**
     * @brief 判断事件从创建起是否达到超时时长。
     *
     * @param timeout 超时时长，非正值表示立即过期。
     *
     * @return 达到或超过指定时长返回 true。
     */
    bool hasExpired(std::chrono::milliseconds timeout) const noexcept;

    /**
     * @brief 用单调时钟计算两次创建的时间差。
     *
     * @param other 目标事件。
     *
     * @return 目标减当前的毫秒数，不足一毫秒的部分向零截断。
     */
    std::int64_t msecsTo(const AsterEvent& other) const noexcept;

    /**
     * @brief 用单调时钟计算两次创建的时间差。
     *
     * @param other 目标事件。
     *
     * @return 目标减当前的微秒数，不足一微秒的部分向零截断。
     */
    std::int64_t usecsTo(const AsterEvent& other) const noexcept;

    /**
     * @brief 只按编号比较事件身份。
     *
     * @param other 待比较事件。
     *
     * @return 编号相同返回 true。
     */
    bool operator==(const AsterEvent& other) const noexcept;

private:
    static std::atomic<std::uint64_t> s_nextId; ///< 跨线程分配的下一个事件编号。

    Aster::EventType m_type; ///< 业务事件类型。
    std::uint64_t m_id; ///< 事件编号。
    std::int64_t m_timestamp; ///< 创建时的 Unix 微秒时间戳。
    std::chrono::steady_clock::time_point m_createdAt; ///< 计算时长使用的单调时钟起点。
};
