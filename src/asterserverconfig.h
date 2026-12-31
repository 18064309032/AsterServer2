#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

#include <json/value.h>

/**
 * @brief 服务器启动配置快照。账户、前置地址和登录凭据由各自的业务入口提供。
 */
class AsterServerConfig
{
public:
    enum class Environment
    {
        Server, ///< 服务进程
        Test    ///< 隔离测试进程
    };

    enum class TopicMode
    {
        Restart, ///< 从交易日开始接收
        Resume,  ///< 从已记录的位置恢复
        Quick,   ///< 从当前时点接收
        None     ///< 不订阅
    };

public:
    /**
     * @brief 初始化默认字段，供加载配置后赋值；默认对象不代表配置已经加载或校验。
     */
    AsterServerConfig();

    /**
     * @brief 校验并复制启动参数，不保留 JSON 引用。字段缺失、类型或取值错误时抛出 std::invalid_argument。
     *
     * @param custom Drogon 配置中的 custom_config 对象。
     * @param baseDirectory 解析相对流目录使用的绝对路径，构造期间不创建目录。
     */
    AsterServerConfig(const Json::Value& custom, const std::filesystem::path& baseDirectory);

public:
    /**
     * @brief 读取程序运行环境。
     *
     * @return 程序运行环境，与账户的柜台环境分开。
     */
    AsterServerConfig::Environment environment() const noexcept;

    /**
     * @brief 读取选用账户的本地主键。
     *
     * @return 选用账户的本地主键，0 表示未选账户。
     */
    std::int64_t activeAccountId() const noexcept;

    /**
     * @brief 读取行情流文件绝对目录。
     *
     * @return 行情流文件绝对目录。引用有效期至配置对象被赋值或销毁。
     */
    const std::filesystem::path& mdFlowPath() const noexcept;

    /**
     * @brief 读取行情是否使用 UDP。
     *
     * @return 行情是否使用 UDP。
     */
    bool mdUseUdp() const noexcept;

    /**
     * @brief 读取行情是否使用组播。
     *
     * @return 行情是否使用组播。
     */
    bool mdMulticast() const noexcept;

    /**
     * @brief 读取交易流文件绝对目录。
     *
     * @return 交易流文件绝对目录。引用有效期至配置对象被赋值或销毁。
     */
    const std::filesystem::path& tdFlowPath() const noexcept;

    /**
     * @brief 读取交易私有流恢复模式。
     *
     * @return 交易私有流恢复模式。
     */
    AsterServerConfig::TopicMode tdPrivateTopic() const noexcept;

    /**
     * @brief 读取交易公共流恢复模式。
     *
     * @return 交易公共流恢复模式。
     */
    AsterServerConfig::TopicMode tdPublicTopic() const noexcept;

    /**
     * @brief 读取接口端产品信息。
     *
     * @return 接口端产品信息，允许为空。引用有效期至配置对象被赋值或销毁。
     */
    const std::string& interfaceProductInfo() const noexcept;

    /**
     * @brief 读取协议信息。
     *
     * @return 协议信息，允许为空。引用有效期至配置对象被赋值或销毁。
     */
    const std::string& protocolInfo() const noexcept;

    /**
     * @brief 读取登录备注。
     *
     * @return 登录备注，允许为空。引用有效期至配置对象被赋值或销毁。
     */
    const std::string& loginRemark() const noexcept;

private:
    /**
     * @brief 按完整字段路径报告缺失或类型不符，拒绝 JSON 隐式转换。
     *
     * @param parent 已确认的父对象。
     * @param key 字段名。
     * @param type 要求的 JSON 类型。
     * @param section 父节点的配置路径。
     *
     * @return 父对象持有的字段引用，类型不符时抛出 std::invalid_argument。
     */
    static const Json::Value& requireField(const Json::Value& parent, const char* key, Json::ValueType type, const char* section);

    /**
     * @brief 解析 UTF-8 流目录，拒绝空路径和依赖当前驱动器的路径。
     *
     * @param section 行情或交易配置。
     * @param name 配置分组的完整路径。
     * @param baseDirectory 相对路径基准。
     *
     * @return 规范化的绝对路径，路径配置无效时抛出 std::invalid_argument。
     */
    static std::filesystem::path readFlowPath(const Json::Value& section, const char* name, const std::filesystem::path& baseDirectory);

    /**
     * @brief 解析交易流恢复模式，未知值抛出 std::invalid_argument。
     *
     * @param trade 交易配置。
     * @param key 私有流或公共流字段名。
     *
     * @return 对应的业务枚举。
     */
    static AsterServerConfig::TopicMode readTopic(const Json::Value& trade, const char* key);

private:
    Environment m_environment; ///< 程序运行环境，与账户的柜台环境分开
    std::int64_t m_activeAccountId; ///< 选用账户的本地主键，0 表示未选账户
    std::filesystem::path m_mdFlowPath; ///< 行情流文件绝对目录
    bool m_mdUseUdp; ///< 行情是否使用 UDP
    bool m_mdMulticast; ///< 行情是否使用组播
    std::filesystem::path m_tdFlowPath; ///< 交易流文件绝对目录
    TopicMode m_tdPrivateTopic; ///< 交易私有流恢复模式
    TopicMode m_tdPublicTopic; ///< 交易公共流恢复模式
    std::string m_interfaceProductInfo; ///< 接口端产品信息，允许为空
    std::string m_protocolInfo; ///< 协议信息，允许为空
    std::string m_loginRemark; ///< 登录备注，允许为空
};
