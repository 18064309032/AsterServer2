#pragma once

#include <string_view>

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 风控发生错误。
 */
class AsterRiskErrorEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param error 错误信息。
     */
    explicit AsterRiskErrorEvent(const AsterError& error);
    ~AsterRiskErrorEvent() override = default;

public:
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
     * @return "AsterRiskErrorEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterRiskEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "风控发生错误"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Risk。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterError m_error; ///< 错误信息。
};
