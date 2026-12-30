#pragma once

#include <string>

#include "asterevent.h"

/**
 * @brief 运行消息，由订阅方决定如何记录、展示或报警。
 */
class AsterMessageEvent final : public AsterEvent
{
public:
    enum class Level
    {
        Error,
        Warning,
        Info,
        Debug
    };

public:
    /**
     * @brief 保存消息级别并复制消息内容。
     *
     * @param level 消息级别。
     * @param message 消息内容，不包含密码、连接串或原始 SQL。
     */
    AsterMessageEvent(AsterMessageEvent::Level level, const std::string& message);

public:
    /**
     * @brief 获取消息级别。
     *
     * @return 消息级别。
     */
    AsterMessageEvent::Level level() const noexcept;

    /**
     * @brief 获取消息内容。
     *
     * @return 内部只读引用，有效期至事件被修改或销毁。
     */
    const std::string& message() const noexcept;

private:
    AsterMessageEvent::Level m_level; ///< 消息级别
    std::string m_message; ///< 消息内容
};
