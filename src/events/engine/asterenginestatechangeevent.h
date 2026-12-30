#pragma once

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 引擎状态变化通知，记录发生变化的引擎、新状态及相关错误。
 */
class AsterEngineStateChangeEvent final : public AsterEvent
{
public:
    /**
     * @brief 创建不带错误的状态通知，适用于正常启动或停止。
     *
     * @param engineType 发生状态变化的引擎类型。
     * @param state 变化后的引擎状态。
     */
    AsterEngineStateChangeEvent(Aster::EngineType engineType, Aster::EngineState state);

    /**
     * @brief 创建状态通知并复制错误信息。
     *
     * @param engineType 发生状态变化的引擎类型。
     * @param state 变化后的引擎状态。
     * @param error 引擎报告的错误。
     */
    AsterEngineStateChangeEvent(Aster::EngineType engineType, Aster::EngineState state, const AsterError& error);

public:
    /**
     * @brief 读取发生状态变化的引擎类型。
     *
     * @return 引擎类型。
     */
    Aster::EngineType engineType() const noexcept;

    /**
     * @brief 读取引擎变化后的状态。
     *
     * @return 通知中记录的新状态。
     */
    Aster::EngineState state() const noexcept;

    /**
     * @brief 读取状态变化附带的错误。正常停止时引擎不可用，但错误码为零。
     *
     * @return 事件持有的错误信息，在事件存活期间有效。
     */
    const AsterError& error() const noexcept;

public:
    /**
     * @brief 复制事件及其完整的引擎状态和错误信息。
     *
     * @return 独立的事件副本，由调用方负责释放。
     */
    AsterEngineStateChangeEvent* clone() const override;

private:
    Aster::EngineType m_engineType; ///< 发生状态变化的引擎类型。
    Aster::EngineState m_state; ///< 变化后的引擎状态。
    AsterError m_error; ///< 状态变化附带的错误信息。
};
