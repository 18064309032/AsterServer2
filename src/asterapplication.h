#pragma once

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "asterobject.h"

class AsterDataEngine;
class AsterEventEngine;
class AsterMarketEngine;

/**
 * @brief 应用程序根对象，持有启动参数和事件引擎，运行前加载配置文件，业务配置由生命周期对象解析。
 */
class AsterApplication : public AsterObject
{
public:
    /**
     * @brief 在主线程复制启动参数并创建事件、行情和数据引擎，配置延后至 exec() 加载。
     *
     * @param argc 启动参数数量。
     * @param argv 启动参数数组。
     */
    AsterApplication(int argc, char** argv);

    /**
     * @brief 主循环返回且外部投递停止后，在创建线程销毁应用程序。
     */
    ~AsterApplication() override;

public:
    /**
     * @brief 首次运行前加载配置文件，业务配置由生命周期对象在底层初始化后校验；启动异常向外传播。
     *
     * @return 事件引擎返回的退出码。
     */
    int exec();

    /**
     * @brief 请求应用程序正常退出。
     */
    void quit();

    /**
     * @brief 可跨线程请求事件引擎退出，不发送业务停止指令；调用方须提前完成业务清理。
     * 尚未启动或已请求循环退出时不接收新请求。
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

public:
    /**
     * @brief 从当前进程获取可执行文件路径，供应用和生命周期对象共用路径基准。
     *
     * @return 可执行文件的绝对路径。
     * @throws std::system_error 路径读取失败或被截断。
     */
    static std::filesystem::path executablePath();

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
    std::unique_ptr<AsterMarketEngine> m_marketEngine; ///< 先于数据引擎接收启动配置，在事件引擎之前销毁。
    std::unique_ptr<AsterDataEngine> m_dataEngine; ///< 在事件引擎之前销毁并解除广播登记。
};
