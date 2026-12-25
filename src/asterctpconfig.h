#pragma once

#include <json/value.h>

#include <optional>
#include <string>
#include <vector>

#include "asterctpaddress.h"
#include "astererror.h"
#include "asterfensuserinfo.h"

/**
 * @brief 管理行情与交易共用的 CTP 接入参数，由具体配置完成协议和业务校验。
 */
class AsterCtpConfig
{
public:
    /**
     * @brief 按首次添加顺序读取前置。
     *
     * @return 当前对象持有的地址集合。
     */
    const std::vector<AsterCtpAddress>& addresses() const noexcept;

    /**
     * @brief 追加前置，已存在的相同地址仅保留首次记录。
     *
     * @param address 前置地址。
     */
    void addAddress(const AsterCtpAddress& address);

    /**
     * @brief 替换所有前置，按首次出现顺序去重。
     *
     * @param addresses 前置集合，空集合清除全部前置。
     */
    void setAddresses(const std::vector<AsterCtpAddress>& addresses);

    /**
     * @brief 读取名字服务器地址。
     *
     * @return 未配置时返回空指针，借用指针在配置被替换、清除或销毁后失效。
     */
    const AsterCtpAddress* nameServer() const noexcept;

    /**
     * @brief 复制名字服务器地址，保留输入供校验。
     *
     * @param nameServer 名字服务器地址。
     */
    void setNameServer(const AsterCtpAddress& nameServer);

    /**
     * @brief 取消名字服务器地址配置，保留其他设置。
     */
    void clearNameServer() noexcept;

    /**
     * @brief 读取 FENS 用户信息。
     *
     * @return 未配置时返回空指针，借用指针在配置被替换、清除或销毁后失效。
     */
    const AsterFensUserInfo* fensUserInfo() const noexcept;

    /**
     * @brief 复制 FENS 用户信息，保留输入供校验。
     *
     * @param fensUserInfo FENS 用户信息。
     */
    void setFensUserInfo(const AsterFensUserInfo& fensUserInfo);

    /**
     * @brief 取消 FENS 用户信息配置，保留其他设置。
     */
    void clearFensUserInfo() noexcept;

    /**
     * @brief 读取流文件目录。
     *
     * @return 对象持有的目录字符串，空字符串表示 SDK 默认目录。
     */
    const std::string& flowPath() const noexcept;

    /**
     * @brief 记录流文件目录，不访问文件系统。
     *
     * @param flowPath 目录路径，空字符串恢复默认目录。
     */
    void setFlowPath(const std::string& flowPath);

protected:
    /**
     * @brief 由具体接入配置创建，初始前置集合为空。
     */
    AsterCtpConfig() noexcept;

    /**
     * @brief 从 JSON 对象读取公共连接参数，缺省的可选字段沿用默认值。
     *
     * @param json 行情或交易配置节点。
     *
     * @throws std::invalid_argument 字段格式错误时指出对应字段。
     */
    explicit AsterCtpConfig(const Json::Value& json);

    /**
     * @brief 仅由具体配置销毁公共部分。
     */
    ~AsterCtpConfig() = default;

    /**
     * @brief 复制具体配置的公共字段。
     *
     * @param other 源配置。
     */
    AsterCtpConfig(const AsterCtpConfig& other) = default;

    /**
     * @brief 替换当前配置的公共字段。
     *
     * @param other 源配置。
     *
     * @return 当前配置的公共部分。
     */
    AsterCtpConfig& operator=(const AsterCtpConfig& other) = default;

    /**
     * @brief 转移具体配置持有的公共字段。
     *
     * @param other 移动后可重新赋值的源配置。
     */
    AsterCtpConfig(AsterCtpConfig&& other) noexcept = default;

    /**
     * @brief 通过移动替换公共字段，原有借用指针失效。
     *
     * @param other 移动后可重新赋值的源配置。
     *
     * @return 当前配置的公共部分。
     */
    AsterCtpConfig& operator=(AsterCtpConfig&& other) noexcept = default;

protected:
    /**
     * @brief 检查前置有效性和协议一致性、名字服务器、FENS 及流目录。
     *
     * @return 首个配置错误，通过时返回无错误对象。
     */
    AsterError validateConnection() const;

    /**
     * @brief 检查公共接入参数是否保留默认值。
     *
     * @return 未指定地址、FENS 和流目录时返回 true。
     */
    bool isConnectionEmpty() const noexcept;

private:
    std::vector<AsterCtpAddress> m_addresses; ///< 按配置顺序保存的前置。
    std::optional<AsterCtpAddress> m_nameServer; ///< 显式配置的名字服务器。
    std::string m_flowPath; ///< SDK 流文件目录。
    std::optional<AsterFensUserInfo> m_fensUserInfo; ///< 名字服务器注册信息。
};
