#pragma once

#include <atomic>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "asterobject.h"
#include "asterserverconfig.h"
#include "astersystemstopevent.h"

class AsterDataEngine;
class AsterEngineStateChangeEvent;
class AsterEvent;
class AsterEventEngine;

/**
 * @brief 应用程序根对象，持有启动参数、服务配置和事件引擎。
 */
class AsterApplication : public AsterObject
{
public:
    /**
     * @brief 在主线程复制启动参数，加载配置并创建事件引擎。
     *
     * @param argc 启动参数数量。
     * @param argv 启动参数数组。
     */
    AsterApplication(int argc, char** argv);

    /**
     * @brief 主循环返回且外部投递停止后，在创建线程销毁应用程序。
     */
    ~AsterApplication() override;

private:
    /**
     * @brief 主循环开始运行后接管退出信号并安排系统启动通知。
     */
    void onLoopStarted();

    /**
     * @brief 事件引擎进入运行状态后广播系统启动事件。
     */
    void onSystemStart();

    /**
     * @brief 在主循环广播停止事件，等待所有业务引擎停止。
     *
     * @param code 首次有效请求的退出码。
     * @param reason 停止原因。
     */
    void onSystemStop(int code, AsterSystemStopEvent::Reason reason);

    /**
     * @brief 等待退出期间，收到停止完成通知后检查所有业务引擎。
     *
     * @param event 业务引擎状态变化事件。
     */
    void engineStateChangeEvent(AsterEngineStateChangeEvent* event);

public:
    /**
     * @brief 进入应用程序主循环。
     *
     * @return 事件引擎返回的退出码。
     */
    int exec();

    /**
     * @brief 请求应用程序正常退出。
     */
    void quit();

    /**
     * @brief 可跨线程请求退出，所有业务引擎停止后使用首次有效请求的退出码。
     *
     * @param code 返回给 exec() 调用者的退出码。
     */
    void exit(int code = 0);

    /**
     * @brief 查询主循环是否已经启动且尚未返回。
     *
     * @return 运行中或正在停止时返回真。
     */
    bool isRunning() const noexcept;

    /**
     * @brief 读取启动参数。
     *
     * @return 按原始顺序保存的参数列表。
     */
    const std::vector<std::string>& arguments() const noexcept;

    /**
     * @brief 读取应用程序名称。
     *
     * @return 应用程序名称，默认为不含扩展名的可执行文件名。
     */
    const std::string& applicationName() const noexcept;

    /**
     * @brief 设置应用程序名称。
     *
     * @param name 新名称。
     */
    void setApplicationName(const std::string& name);

    /**
     * @brief 读取应用程序版本。
     *
     * @return 版本字符串，未设置时为空。
     */
    const std::string& applicationVersion() const noexcept;

    /**
     * @brief 设置应用程序版本。
     *
     * @param version 版本字符串。
     */
    void setApplicationVersion(const std::string& version);

    /**
     * @brief 读取当前可执行文件路径。
     *
     * @return 可执行文件的绝对路径。
     */
    const std::filesystem::path& applicationFilePath() const noexcept;

    /**
     * @brief 读取应用程序所在目录。
     *
     * @return 可执行文件所在目录的绝对路径。
     */
    const std::filesystem::path& applicationDirPath() const noexcept;

    /**
     * @brief 读取启动时校验的服务配置。
     *
     * @return 应用程序持有的只读配置。
     */
    const AsterServerConfig& config() const noexcept;

private:
    /**
     * @brief 将首次有效退出请求交给主循环处理。
     *
     * @param code 退出码。
     * @param reason 停止原因。
     */
    void requestExit(int code, AsterSystemStopEvent::Reason reason);

    /**
     * @brief 检查应用程序持有的所有业务引擎是否完成停止。
     *
     * @return 所有业务引擎均处于 Stopped 状态时返回真。
     */
    bool allEnginesStopped() const noexcept;

    /**
     * @brief 加载当前目标的 Drogon 配置，校验运行环境后创建引擎。
     *
     * @return 独立持有的服务配置快照。
     */
    AsterServerConfig initialize();

private:
    /**
     * @brief 从当前进程获取可执行文件路径。
     *
     * @return 可执行文件的绝对路径。
     * @throws std::system_error 路径读取失败或被截断。
     */
    static std::filesystem::path executablePath();

public:
    /**
     * @brief 处理业务引擎状态变化，其余事件交给对象基类分发。
     *
     * @param event 当前调用期间借用的事件。
     *
     * @return 状态变化事件返回真，其余事件返回基类的处理结果。
     */
    bool event(AsterEvent* event) override;

private:
    AsterApplication(const AsterApplication&) = delete;
    AsterApplication& operator=(const AsterApplication&) = delete;
    AsterApplication(AsterApplication&&) = delete;
    AsterApplication& operator=(AsterApplication&&) = delete;

private:
    std::vector<std::string> m_arguments; ///< 启动参数副本。
    std::filesystem::path m_applicationFilePath; ///< 当前可执行文件路径。
    std::filesystem::path m_applicationDirPath; ///< 当前可执行文件所在目录。
    std::string m_applicationName; ///< 应用程序名称。
    std::string m_applicationVersion; ///< 应用程序版本。
    std::unique_ptr<AsterEventEngine> m_eventEngine; ///< 应用程序独占的事件引擎。
    std::unique_ptr<AsterDataEngine> m_dataEngine; ///< 在事件引擎之前销毁并解除广播登记。
    AsterServerConfig m_config; ///< 启动时加载的服务配置。
    std::atomic_bool m_exitRequested; ///< 跨线程保留第一次有效退出请求。
    int m_exitCode; ///< 首次有效请求指定的退出码。
    bool m_waitingForEngines; ///< 停止广播结束后，主线程是否仍在等待业务引擎停止。
};
