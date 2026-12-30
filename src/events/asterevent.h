#pragma once

#include "asterdatetime.h"
#include "astertypedef.h"

class AsterEvent
{
public:
    /**
     * @brief 创建指定类型的事件并记录创建时间，初始状态为已接受。
     *
     * @param type 本次事件的类型。
     */
    explicit AsterEvent(Aster::EventType type);

    /**
     * @brief 销毁事件，自有载荷随事件释放。
     */
    virtual ~AsterEvent();

public:
    /**
     * @brief 读取事件类型。
     *
     * @return 构造时指定的事件类型。
     */
    Aster::EventType type() const noexcept;

    /**
     * @brief 读取当前接受状态。
     *
     * @return 事件已被接受时返回真。
     */
    bool isAccepted() const noexcept;

    /**
     * @brief 将事件标记为已接受。
     */
    void accept() noexcept;

    /**
     * @brief 将事件标记为已忽略。
     */
    void ignore() noexcept;

    /**
     * @brief 获取创建时间。
     *
     * @return 事件创建时间的只读引用，在事件存活期间有效。
     */
    const AsterDateTime& createdAt() const noexcept;

public:
    /**
     * @brief 更新事件接受状态。
     *
     * @param accepted 真表示接受，假表示忽略。
     */
    virtual void setAccepted(bool accepted) noexcept;

    /**
     * @brief 复制事件，保留类型、接受状态和创建时间。派生类须重写此函数以保留具体类型和负载。
     *
     * @return 新建的事件副本，由调用方负责释放。
     */
    virtual AsterEvent* clone() const;

private:
    Aster::EventType m_type; ///< 构造时指定的事件类型。
    bool m_accepted; ///< 当前接受状态。
    AsterDateTime m_createdAt; ///< 本地创建时间。
};
