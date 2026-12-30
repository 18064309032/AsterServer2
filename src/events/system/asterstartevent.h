#pragma once

#include <memory>

#include <drogon/orm/DbClient.h>

#include "asterevent.h"

class AsterStartEvent final : public AsterEvent
{
public:
    /**
     * @brief 携带启动方提供的数据库客户端，各业务能力仍需分别确认。
     *
     * @param database 共享持有的数据库客户端，空指针表示启动方尚未提供客户端。
     */
    explicit AsterStartEvent(const std::shared_ptr<drogon::orm::DbClient>& database);

public:
    /**
     * @brief 获取本次运行代次。
     *
     * @return 本次唯一启动事件的编号。
     */
    std::uint64_t generation() const;

    /**
     * @brief 获取启动方提供的数据库客户端，不创建或查找连接。
     *
     * @return 客户端共享指针副本；可能为空，非空也不代表连接或资料已就绪。
     */
    std::shared_ptr<drogon::orm::DbClient> database() const noexcept;

private:
    std::shared_ptr<drogon::orm::DbClient> m_database; ///< 启动事件共享持有的数据库客户端
};
