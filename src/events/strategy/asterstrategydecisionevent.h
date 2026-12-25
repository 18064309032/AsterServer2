#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <string_view>

#include "asterdatetime.h"
#include "asterevent.h"
#include "astertick.h"
#include "astertypedef.h"

/**
 * @brief 策略已产生交易决策。
 */
class AsterStrategyDecisionEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param strategyId 策略实例标识。
     * @param productCode 品种编码。
     * @param decisionTime 决策时间。
     * @param inputSequence 输入行情业务序号。
     * @param tick 决策时的行情快照。
     * @param direction 交易方向。
     * @param offsetFlag 开平标志。
     * @param price 决策价格。
     * @param volume 决策数量。
     * @param indicators 决策使用的指标值。
     * @param reason 决策原因。
     */
    AsterStrategyDecisionEvent(const std::string& strategyId,
                               const std::string& productCode,
                               const AsterDateTime& decisionTime,
                               std::uint64_t inputSequence,
                               const AsterTick& tick,
                               Aster::Direction direction,
                               Aster::OffsetFlag offsetFlag,
                               double price,
                               int volume,
                               const std::map<std::string, double>& indicators,
                               const std::string& reason);
    ~AsterStrategyDecisionEvent() override = default;

public:
    /**
     * @brief 获取策略实例标识。
     *
     * @return 策略实例标识。
     */
    const std::string& strategyId() const noexcept;

    /**
     * @brief 获取品种编码。
     *
     * @return 品种编码。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 获取决策时间。
     *
     * @return 决策时间。
     */
    const AsterDateTime& decisionTime() const noexcept;

    /**
     * @brief 获取输入行情业务序号。
     *
     * @return 输入行情业务序号。
     */
    std::uint64_t inputSequence() const noexcept;

    /**
     * @brief 获取决策时的行情快照。
     *
     * @return 决策时的行情快照。
     */
    const AsterTick& tick() const noexcept;

    /**
     * @brief 获取交易方向。
     *
     * @return 交易方向。
     */
    Aster::Direction direction() const noexcept;

    /**
     * @brief 获取开平标志。
     *
     * @return 开平标志。
     */
    Aster::OffsetFlag offsetFlag() const noexcept;

    /**
     * @brief 获取决策价格。
     *
     * @return 决策价格。
     */
    double price() const noexcept;

    /**
     * @brief 获取决策数量。
     *
     * @return 决策数量。
     */
    int volume() const noexcept;

    /**
     * @brief 获取决策使用的指标值。
     *
     * @return 决策使用的指标值。
     */
    const std::map<std::string, double>& indicators() const noexcept;

    /**
     * @brief 获取决策原因。
     *
     * @return 决策原因。
     */
    const std::string& reason() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterStrategyDecisionEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterStrategyEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "策略已产生交易决策"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Strategy。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_strategyId; ///< 策略实例标识。
    std::string m_productCode; ///< 品种编码。
    AsterDateTime m_decisionTime; ///< 决策时间。
    std::uint64_t m_inputSequence; ///< 输入行情业务序号。
    AsterTick m_tick; ///< 决策时的行情快照。
    Aster::Direction m_direction; ///< 交易方向。
    Aster::OffsetFlag m_offsetFlag; ///< 开平标志。
    double m_price; ///< 决策价格。
    int m_volume; ///< 决策数量。
    std::map<std::string, double> m_indicators; ///< 决策使用的指标值。
    std::string m_reason; ///< 决策原因。
};
