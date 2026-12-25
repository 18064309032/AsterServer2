#pragma once

#include <string>
#include <string_view>

#include "astererror.h"
#include "asterevent.h"
#include "asterinterval.h"

/**
 * @brief 指标发生错误。
 */
class AsterIndicatorErrorEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param indicatorId 指标标识。
     * @param instrumentCode 标准合约编码。
     * @param interval 计算周期。
     * @param error 错误信息。
     */
    AsterIndicatorErrorEvent(const std::string& indicatorId,
                             const std::string& instrumentCode,
                             const AsterInterval& interval,
                             const AsterError& error);
    ~AsterIndicatorErrorEvent() override = default;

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
     * @brief 获取错误信息。
     *
     * @return 错误信息。
     */
    const AsterError& error() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterIndicatorErrorEvent"。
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
     * @return "指标发生错误"。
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
    AsterError m_error; ///< 错误信息。
};
