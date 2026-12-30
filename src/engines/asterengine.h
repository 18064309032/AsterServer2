#pragma once

#include <string>

#include "asterobject.h"
#include "astertypedef.h"

class AsterEngineStateChangeEvent;
class AsterError;
class AsterEvent;
class AsterSystemMessageEvent;
class AsterSystemStartEvent;
class AsterSystemStopEvent;

/**
 * @brief 业务引擎基类，在所属线程管理生命周期并分发公共事件。
 * @note 事件引擎须先创建、后销毁。派生类构造和析构期间不得触发系统广播。
 */
class AsterEngine : public AsterObject
{
public:
    /**
     * @brief 以 Created 状态创建业务引擎并登记广播接收对象。
     *
     * @param type 业务引擎类型。
     * @param parent 拥有当前引擎的父对象，空指针表示独立管理。
     * @throws std::logic_error 当前线程尚未关联事件引擎。
     */
    explicit AsterEngine(Aster::EngineType type, AsterObject* parent = nullptr);

    /**
     * @brief 在所属线程解除广播登记。
     */
    ~AsterEngine() override;

public:
    /**
     * @brief 读取引擎类型。
     *
     * @return 构造时指定的业务引擎类型。
     */
    Aster::EngineType type() const noexcept;

    /**
     * @brief 读取引擎当前状态。
     *
     * @return 当前生命周期状态。
     */
    Aster::EngineState state() const noexcept;

    /**
     * @brief 判断引擎是否可用。
     *
     * @return 引擎可用时返回真。
     */
    bool isAvailable() const noexcept;

    /**
     * @brief 判断引擎是否已启动且尚未完成停止。
     *
     * @return 启动中、可用、暂不可用和停止中均返回真。
     */
    bool isRunning() const noexcept;

    /**
     * @brief 判断引擎是否已完成停止。
     *
     * @return 仅 Stopped 状态返回真。
     */
    bool isStopped() const noexcept;

protected:
    /**
     * @brief 更新引擎状态，仅在状态变化时同步广播。
     *
     * @param state 新的生命周期状态。
     * @throws std::logic_error 调用线程不符或状态转换非法。
     */
    void setState(Aster::EngineState state);

    /**
     * @brief 更新引擎状态，仅在状态变化时同步广播状态和错误信息。
     *
     * @note 开始停止后忽略迟到的可用性更新，直到重新启动。
     *
     * @param state 新的生命周期状态。
     * @param error 本次状态变化附带的错误信息。
     * @throws std::logic_error 调用线程不符或状态转换非法。
     */
    void setState(Aster::EngineState state, const AsterError& error);

    /**
     * @brief 在所属线程广播常规系统消息。
     *
     * @param message 不含敏感信息的消息内容。
     */
    void info(const std::string& message) const;

    /**
     * @brief 在所属线程广播系统警告。
     *
     * @param message 不含敏感信息的警告内容。
     */
    void warning(const std::string& message) const;

    /**
     * @brief 在所属线程广播系统错误。
     *
     * @param message 不含敏感信息的错误描述。
     */
    void error(const std::string& message) const;

public:
    /**
     * @brief 分发系统和引擎状态事件，其余事件交给对象基类。
     *
     * @param event 本次分发期间借用的事件。
     *
     * @return 公共事件分发后返回真，其余事件返回基类处理结果。
     */
    bool event(AsterEvent* event) override;

protected:
    /**
     * @brief 进入 Starting 后初始化业务资源，由派生类报告可用或暂不可用。
     *
     * @param event 启动事件。
     */
    virtual void systemStartEvent(AsterSystemStartEvent* event) = 0;

    /**
     * @brief 进入 Stopping 后清理业务资源，由派生类在完成收尾后设置 Stopped。
     *
     * @param event 停止事件。
     */
    virtual void systemStopEvent(AsterSystemStopEvent* event) = 0;

    /**
     * @brief 接收系统消息，默认不处理。
     *
     * @param event 系统消息事件。
     */
    virtual void systemMessageEvent(AsterSystemMessageEvent* event);

    /**
     * @brief 接收业务引擎状态变化通知，默认不处理。
     *
     * @param event 引擎状态变化事件。
     */
    virtual void engineStateChangeEvent(AsterEngineStateChangeEvent* event);

private:
    AsterEngine(const AsterEngine&) = delete;
    AsterEngine& operator=(const AsterEngine&) = delete;
    AsterEngine(AsterEngine&&) = delete;
    AsterEngine& operator=(AsterEngine&&) = delete;

private:
    const Aster::EngineType m_type; ///< 构造时确定的业务引擎类型。
    Aster::EngineState m_state; ///< 所属线程维护的生命周期状态。
};
