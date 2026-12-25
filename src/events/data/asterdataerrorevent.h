#pragma once

#include <string_view>

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 数据引擎发生错误。
 */
class AsterDataErrorEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param error 错误信息。
     */
    explicit AsterDataErrorEvent(const AsterError& error);
    ~AsterDataErrorEvent() override = default;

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
     * @return "AsterDataErrorEvent"。
     */
    std::string_view name() const noexcept override;

    /**
     * @brief 获取发布引擎名称。
     *
     * @return "AsterDataEngine"。
     */
    std::string_view source() const noexcept override;

    /**
     * @brief 获取事件说明。
     *
     * @return "数据引擎发生错误"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Data。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterError m_error; ///< 错误信息。
};
