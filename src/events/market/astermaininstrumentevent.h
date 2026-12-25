#pragma once

#include <string>
#include <string_view>

#include "asterdatetime.h"
#include "asterevent.h"

/**
 * @brief 主力合约已切换。
 */
class AsterMainInstrumentEvent : public AsterEvent
{
public:
    /**
     * @brief 保存主力合约已切换时的数据快照。
     *
     * @param productCode 品种编码。
     * @param previousInstrumentCode 原主力合约编码。
     * @param currentInstrumentCode 新主力合约编码。
     * @param effectiveTime 主力切换的实际生效时间。
     */
    AsterMainInstrumentEvent(const std::string& productCode,
                             const std::string& previousInstrumentCode,
                             const std::string& currentInstrumentCode,
                             const AsterDateTime& effectiveTime);
    ~AsterMainInstrumentEvent() override = default;

public:
    /**
     * @brief 获取品种编码。
     *
     * @return 事件持有的品种编码的常量引用。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 获取原主力合约编码。
     *
     * @return 事件持有的原主力合约编码的常量引用。
     */
    const std::string& previousInstrumentCode() const noexcept;

    /**
     * @brief 获取新主力合约编码。
     *
     * @return 事件持有的新主力合约编码的常量引用。
     */
    const std::string& currentInstrumentCode() const noexcept;

    /**
     * @brief 获取主力切换的实际生效时间。
     *
     * @return 事件持有的主力切换的实际生效时间的常量引用。
     */
    const AsterDateTime& effectiveTime() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterMainInstrumentEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterMarketEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "主力合约已切换"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Market。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_productCode; ///< 品种编码。
    std::string m_previousInstrumentCode; ///< 原主力合约编码。
    std::string m_currentInstrumentCode; ///< 新主力合约编码。
    AsterDateTime m_effectiveTime; ///< 主力切换的实际生效时间。
};
