#pragma once

#include <string>

#include "asterdate.h"

/**
 * @brief 行情和交易共用的单次登录请求。仅供接入层同步读取，禁止广播、记录或持久化。
 */
class AsterLoginRequest
{
public:
    /**
     * @brief 复制登录身份，其他字段初始未设置。所需凭据及字段长度由实际接入方式决定。
     *
     * @param brokerCode 经纪公司代码。
     * @param userId 登录用户编号。
     */
    AsterLoginRequest(const std::string& brokerCode, const std::string& userId);

    /**
     * @brief 销毁前清理本对象持有的两种口令。
     */
    ~AsterLoginRequest();

public:
    /**
     * @brief 读取经纪公司代码，保留前导零。
     *
     * @return 经纪公司代码，保留前导零的只读引用，对象销毁后失效。
     */
    const std::string& brokerCode() const noexcept;

    /**
     * @brief 读取登录用户编号。
     *
     * @return 登录用户编号的只读引用，对象销毁后失效。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 读取请求交易日，空日期表示未指定。
     *
     * @return 请求交易日，空日期表示未指定的只读引用，对象销毁后失效。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 设置请求交易日，空日期表示未指定。
     *
     * @param tradingDay 请求交易日，空日期表示未指定。
     */
    void setTradingDay(const AsterDate& tradingDay) noexcept;

    /**
     * @brief 读取登录密码。
     *
     * @return 登录密码的只读引用，对象销毁后失效。
     */
    const std::string& password() const noexcept;

    /**
     * @brief 清理原口令后复制新口令，调用方负责自身副本。
     *
     * @param password 登录密码。
     */
    void setPassword(const std::string& password);

    /**
     * @brief 读取动态口令。
     *
     * @return 动态口令的只读引用，对象销毁后失效。
     */
    const std::string& oneTimePassword() const noexcept;

    /**
     * @brief 清理原口令后复制新口令，调用方负责自身副本。
     *
     * @param oneTimePassword 动态口令。
     */
    void setOneTimePassword(const std::string& oneTimePassword);

    /**
     * @brief 读取客户端产品信息。
     *
     * @return 客户端产品信息的只读引用，对象销毁后失效。
     */
    const std::string& productInfo() const noexcept;

    /**
     * @brief 设置客户端产品信息。
     *
     * @param productInfo 客户端产品信息。
     */
    void setProductInfo(const std::string& productInfo);

    /**
     * @brief 读取接口端产品信息。
     *
     * @return 接口端产品信息的只读引用，对象销毁后失效。
     */
    const std::string& interfaceProductInfo() const noexcept;

    /**
     * @brief 设置接口端产品信息。
     *
     * @param interfaceProductInfo 接口端产品信息。
     */
    void setInterfaceProductInfo(const std::string& interfaceProductInfo);

    /**
     * @brief 读取协议信息。
     *
     * @return 协议信息的只读引用，对象销毁后失效。
     */
    const std::string& protocolInfo() const noexcept;

    /**
     * @brief 设置协议信息。
     *
     * @param protocolInfo 协议信息。
     */
    void setProtocolInfo(const std::string& protocolInfo);

    /**
     * @brief 读取终端 MAC 地址。
     *
     * @return 终端 MAC 地址的只读引用，对象销毁后失效。
     */
    const std::string& macAddress() const noexcept;

    /**
     * @brief 设置终端 MAC 地址。
     *
     * @param macAddress 终端 MAC 地址。
     */
    void setMacAddress(const std::string& macAddress);

    /**
     * @brief 读取客户端 IP 地址。
     *
     * @return 客户端 IP 地址的只读引用，对象销毁后失效。
     */
    const std::string& clientIpAddress() const noexcept;

    /**
     * @brief 设置客户端 IP 地址。
     *
     * @param clientIpAddress 客户端 IP 地址。
     */
    void setClientIpAddress(const std::string& clientIpAddress);

    /**
     * @brief 读取客户端端口，0 表示未指定。
     *
     * @return 客户端端口，0 表示未指定。
     */
    int clientIpPort() const noexcept;

    /**
     * @brief 设置客户端端口，超出范围抛出 std::invalid_argument。
     *
     * @param clientIpPort 客户端端口，0 表示未指定。
     */
    void setClientIpPort(int clientIpPort);

    /**
     * @brief 读取登录备注。
     *
     * @return 登录备注的只读引用，对象销毁后失效。
     */
    const std::string& loginRemark() const noexcept;

    /**
     * @brief 设置登录备注。
     *
     * @param loginRemark 登录备注。
     */
    void setLoginRemark(const std::string& loginRemark);

    /**
     * @brief 清除本对象的密码与动态口令，保留登录身份和终端参数。
     */
    void clearCredentials() noexcept;

private:
    AsterLoginRequest(const AsterLoginRequest&) = delete;
    AsterLoginRequest& operator=(const AsterLoginRequest&) = delete;
    AsterLoginRequest(AsterLoginRequest&&) = delete;
    AsterLoginRequest& operator=(AsterLoginRequest&&) = delete;

private:
    std::string m_brokerCode; ///< 经纪公司代码，保留前导零。
    std::string m_userId; ///< 登录用户编号。
    AsterDate m_tradingDay; ///< 请求交易日，空日期表示未指定。
    std::string m_password; ///< 登录密码。
    std::string m_oneTimePassword; ///< 动态口令。
    std::string m_productInfo; ///< 客户端产品信息。
    std::string m_interfaceProductInfo; ///< 接口端产品信息。
    std::string m_protocolInfo; ///< 协议信息。
    std::string m_macAddress; ///< 终端 MAC 地址。
    std::string m_clientIpAddress; ///< 客户端 IP 地址。
    int m_clientIpPort; ///< 客户端端口，0 表示未指定。
    std::string m_loginRemark; ///< 登录备注。
};
