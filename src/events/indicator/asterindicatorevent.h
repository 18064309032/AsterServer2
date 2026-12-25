#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <string_view>

#include "asterdatetime.h"
#include "asterevent.h"
#include "asterinterval.h"

/**
 * @brief 指标已更新。
 */
class AsterIndicatorEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param indicatorId 指标标识。
     * @param instrumentCode 标准合约编码。
     * @param interval 计算周期。
     * @param inputSequence 输入行情业务序号。
     * @param inputTime 输入行情时间。
     * @param values 按输出名称索引的指标值。
     */
    AsterIndicatorEvent(const std::string& indicatorId,
                        const std::string& instrumentCode,
                        const AsterInterval& interval,
                        std::uint64_t inputSequence,
                        const AsterDateTime& inputTime,
                        const std::map<std::string, double>& values);
    ~AsterIndicatorEvent() override = default;

public:
    /**
     * @brief 获取指标标识。
     *
     * @return 指标标识。
     */
    const std::string& indicatorId() const noexcept;

    /**
     * @brief 获取标准合约编码。
     *
     * @return 标准合约编码。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 获取计算周期。
     *
     * @return 计算周期。
     */
    const AsterInterval& interval() const noexcept;

    /**
     * @brief 获取输入行情业务序号。
     *
     * @return 输入行情业务序号。
     */
    std::uint64_t inputSequence() const noexcept;

    /**
     * @brief 获取输入行情时间。
     *
     * @return 输入行情时间。
     */
    const AsterDateTime& inputTime() const noexcept;

    /**
     * @brief 获取按输出名称索引的指标值。
     *
     * @return 按输出名称索引的指标值。
     */
    const std::map<std::string, double>& values() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterIndicatorEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterIndicatorEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "指标已更新"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Indicator。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_indicatorId; ///< 指标标识。
    std::string m_instrumentCode; ///< 标准合约编码。
    AsterInterval m_interval; ///< 计算周期。
    std::uint64_t m_inputSequence; ///< 输入行情业务序号。
    AsterDateTime m_inputTime; ///< 输入行情时间。
    std::map<std::string, double> m_values; ///< 按输出名称索引的指标值。
};
