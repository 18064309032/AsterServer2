#pragma once

#include <drogon/plugins/Plugin.h>
#include <json/value.h>

/**
 * @brief 由 Drogon 管理的应用启停通知入口，编译进程序，不持有应用、配置或事件引擎。
 * 事件引擎须先创建，并存活至 Drogon 完成关闭；所有通知在所属线程同步广播。
 */
class AsterAppLifecycle final : public drogon::Plugin<AsterAppLifecycle>
{
public:
    /**
     * @brief 供 Drogon 按类名默认创建，不加载配置或启动业务。
     */
    AsterAppLifecycle();

public:
    /**
     * @brief 数据库客户端等资源创建后读取 customConfig，校验业务配置并同步广播 AppStart。
     *
     * @param config Drogon 提供的生命周期对象配置；业务配置通过事件引擎 customConfig() 读取。
     */
    void initAndStart(const Json::Value& config) override;

    /**
     * @brief Drogon 关闭过程中、数据库客户端释放前同步广播 AppStop，沿用循环退出码，不等待异步业务清理。
     */
    void shutdown() override;
};
