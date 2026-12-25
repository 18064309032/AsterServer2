#pragma once

#include <string>

#include "asterdate.h"

/**
 * @brief 交易登录请求，验证码由调用方另外提交。仅限本次操作，禁止复制、持久化、广播或记录口令。
 */
class AsterLoginRequest
{
public:
    /**
     * @brief 创建默认对象。
     */
    AsterLoginRequest();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param brokerId 经纪公司代码。
     * @param userId 用户代码。
     * @param password 密码。
     */
    AsterLoginRequest(const std::string& brokerId, const std::string& userId, const std::string& password);

    /**
     * @brief 销毁前擦除对象持有的口令。
     */
    ~AsterLoginRequest();

public:
    /**
     * @brief 读取交易日。
     *
     * @return 当前字段值。
     */
    AsterDate tradingDate() const noexcept;

    /**
     * @brief 设置交易日。
     *
     * @param tradingDate 交易日。
     */
    void setTradingDate(AsterDate tradingDate) noexcept;

    /**
     * @brief 读取经纪公司代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& brokerId() const noexcept;

    /**
     * @brief 设置经纪公司代码。
     *
     * @param brokerId 经纪公司代码，最多 10 字节。
     */
    void setBrokerId(const std::string& brokerId);

    /**
     * @brief 读取用户代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 设置用户代码。
     *
     * @param userId 用户代码，最多 15 字节。
     */
    void setUserId(const std::string& userId);

    /**
     * @brief 读取密码。
     *
     * @return 仅供同步提交的借用引用，禁止保存、广播和记录。
     */
    const std::string& password() const noexcept;

    /**
     * @brief 擦除旧值并保存密码。
     *
     * @param password 密码，最多 40 字节。
     */
    void setPassword(const std::string& password);

    /**
     * @brief 读取用户端产品信息。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& userProductInfo() const noexcept;

    /**
     * @brief 设置用户端产品信息。
     *
     * @param userProductInfo 用户端产品信息，最多 10 字节。
     */
    void setUserProductInfo(const std::string& userProductInfo);

    /**
     * @brief 读取接口端产品信息。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& interfaceProductInfo() const noexcept;

    /**
     * @brief 设置接口端产品信息。
     *
     * @param interfaceProductInfo 接口端产品信息，最多 10 字节。
     */
    void setInterfaceProductInfo(const std::string& interfaceProductInfo);

    /**
     * @brief 读取协议信息。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& protocolInfo() const noexcept;

    /**
     * @brief 设置协议信息。
     *
     * @param protocolInfo 协议信息，最多 10 字节。
     */
    void setProtocolInfo(const std::string& protocolInfo);

    /**
     * @brief 读取Mac地址。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& macAddress() const noexcept;

    /**
     * @brief 设置Mac地址。
     *
     * @param macAddress Mac地址，最多 20 字节。
     */
    void setMacAddress(const std::string& macAddress);

    /**
     * @brief 读取登录备注。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& loginRemark() const noexcept;

    /**
     * @brief 设置登录备注。
     *
     * @param loginRemark 登录备注，最多 35 字节。
     */
    void setLoginRemark(const std::string& loginRemark);

    /**
     * @brief 读取终端IP端口。
     *
     * @return 当前字段值。
     */
    int clientPort() const noexcept;

    /**
     * @brief 设置终端IP端口。
     *
     * @param clientPort 终端IP端口。
     */
    void setClientPort(int clientPort) noexcept;

    /**
     * @brief 读取终端IP地址。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& clientIpAddress() const noexcept;

    /**
     * @brief 设置终端IP地址。
     *
     * @param clientIpAddress 终端IP地址，最多 32 字节。
     */
    void setClientIpAddress(const std::string& clientIpAddress);

    /**
     * @brief 检查字段、枚举及跨字段约束。不判断柜台权限或交易准入。
     *
     * @return 本地格式和业务约束均满足时返回 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断所有字段是否仍取默认值。
     *
     * @return 全部字段与默认构造一致时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除本次数据并恢复默认状态。
     */
    void clear();

private:
    AsterLoginRequest(const AsterLoginRequest&) = delete;
    AsterLoginRequest& operator=(const AsterLoginRequest&) = delete;
    AsterLoginRequest(AsterLoginRequest&&) = delete;
    AsterLoginRequest& operator=(AsterLoginRequest&&) = delete;

private:
    AsterDate m_tradingDate; ///< 交易日。
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_userId; ///< 用户代码。
    std::string m_password; ///< 密码。
    std::string m_userProductInfo; ///< 用户端产品信息。
    std::string m_interfaceProductInfo; ///< 接口端产品信息。
    std::string m_protocolInfo; ///< 协议信息。
    std::string m_macAddress; ///< Mac地址。
    std::string m_loginRemark; ///< 登录备注。
    int m_clientPort; ///< 终端IP端口。
    std::string m_clientIpAddress; ///< 终端IP地址。
};
