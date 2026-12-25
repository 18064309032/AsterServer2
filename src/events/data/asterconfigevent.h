#pragma once

#include <string>
#include <string_view>

#include "asterevent.h"

/**
 * @brief 配置已生效。
 */
class AsterConfigEvent : public AsterEvent
{
public:
    /**
     * @brief 保存事件发生时的数据快照。
     *
     * @param key 配置项标识。
     * @param value 生效的非敏感配置内容。
     */
    AsterConfigEvent(const std::string& key, const std::string& value);
    ~AsterConfigEvent() override = default;

public:
    /**
     * @brief 获取配置项标识。
     *
     * @return 配置项标识。
     */
    const std::string& key() const noexcept;

    /**
     * @brief 获取生效的非敏感配置内容。
     *
     * @return 生效的非敏感配置内容。
     */
    const std::string& value() const noexcept;

public:
    /**
     * @brief 获取事件名称。
     *
     * @return "AsterConfigEvent"。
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
     * @return "配置已生效"。
     */
    std::string_view description() const noexcept override;

    /**
     * @brief 获取事件类别。
     *
     * @return AsterEvent::Category::Data。
     */
    AsterEvent::Category category() const noexcept override;

private:
    std::string m_key; ///< 配置项标识。
    std::string m_value; ///< 生效的非敏感配置内容。
};
