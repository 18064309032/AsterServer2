#pragma once

#include <string>

#include "asterevent.h"

/**
 * @brief 运行消息，由订阅方决定如何记录、展示或报警。
 */
class AsterSystemMessageEvent final : public AsterEvent
{
public:
    enum class Level
    {
        Error, ///< 错误消息。
        Warning, ///< 警告消息。
        Info, ///< 常规运行信息。
        Debug ///< 调试信息。
    };

public:
    /**
     * @brief 保存消息级别并复制消息内容。
     *
     * @param level 消息级别。
     * @param message 消息内容，不包含密码、连接串或原始 SQL。
     */
    AsterSystemMessageEvent(AsterSystemMessageEvent::Level level, const std::string& message);

public:
    /**
     * @brief 获取消息级别。
     *
     * @return 消息级别。
     */
    AsterSystemMessageEvent::Level level() const noexcept;

    /**
     * @brief 获取消息内容。
     *
     * @return 内部只读引用，有效期至事件被修改或销毁。
     */
    const std::string& message() const noexcept;

public:
    /**
     * @brief 复制消息级别和消息内容。
     *
     * @return 保留创建时间和接受状态的事件副本，由调用方负责释放。
     */
    AsterSystemMessageEvent* clone() const override;

private:
    AsterSystemMessageEvent::Level m_level; ///< 消息级别
    std::string m_message; ///< 消息内容
};
