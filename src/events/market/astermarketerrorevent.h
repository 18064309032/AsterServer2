#pragma once

#include <string_view>

#include "astererror.h"
#include "asterevent.h"

/**
 * @brief 行情发生错误。
 */
class AsterMarketErrorEvent : public AsterEvent
{
public:
    /**
     * @brief 保存行情发生错误时的数据快照。
     *
     * @param error 行情错误信息。
     */
    explicit AsterMarketErrorEvent(const AsterError& error);
    ~AsterMarketErrorEvent() override = default;

public:
    /**
     * @brief 获取行情错误信息。
     *
     * @return 事件持有的行情错误信息的常量引用。
     */
    const AsterError& error() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterMarketErrorEvent"。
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
     * @return "行情发生错误"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Market。
     */
    AsterEvent::Category category() const noexcept override;

private:
    AsterError m_error; ///< 行情错误信息。
};
