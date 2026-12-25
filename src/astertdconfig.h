#pragma once

#include <json/value.h>

#include "asterctpconfig.h"
#include "asterdate.h"

/**
 * @brief 保存一次交易接入的启动参数。前置及名字服务器仅支持 TCP，私有流与公共流默认均为 Quick。
 */
class AsterTdConfig : public AsterCtpConfig
{
public:
    enum class ResumeType
    {
        Restart = 0, ///< 从本交易日开始重传。
        Resume = 1,  ///< 从上次接收的位置续传。
        Quick = 2,   ///< 仅接收登录后的数据。
        None = 3     ///< 取消公共流订阅。
    };

public:
    /**
     * @brief 创建未指定交易前置的空配置。
     */
    AsterTdConfig() noexcept;

    /**
     * @brief 使用单个交易前置创建配置。
     *
     * @param address 交易前置地址，保留原始值供校验。
     */
    explicit AsterTdConfig(const AsterCtpAddress& address);

    /**
     * @brief 直接读取交易配置，privateTopic 和 publicTopic 使用 ResumeType 的整数值。
     *
     * @param json trade 节点。
     */
    explicit AsterTdConfig(const Json::Value& json);

public:
    /**
     * @brief 读取私有流重传方式。
     *
     * @return 当前配置值，默认 Quick。
     */
    ResumeType privateTopic() const noexcept;

    /**
     * @brief 设置私有流重传方式，调用 validate 时检查取值。
     *
     * @param type 允许 Restart、Resume 或 Quick。
     */
    void setPrivateTopic(ResumeType type) noexcept;

    /**
     * @brief 读取公共流重传方式。
     *
     * @return 当前配置值，默认 Quick。
     */
    ResumeType publicTopic() const noexcept;

    /**
     * @brief 设置公共流重传方式，调用 validate 时检查取值。
     *
     * @param type 允许使用 None 取消公共流订阅。
     */
    void setPublicTopic(ResumeType type) noexcept;

    /**
     * @brief 读取经纪公司代码。
     * @return 经纪公司代码的只读引用。
     */
    const std::string& brokerId() const noexcept;

    /**
     * @brief 设置经纪公司代码。
     * @param brokerId 经纪公司代码，最多 10 字节。
     */
    void setBrokerId(const std::string& brokerId);

    /**
     * @brief 读取用户代码。
     * @return 用户代码的只读引用。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 设置用户代码。
     * @param userId 用户代码，最多 15 字节。
     */
    void setUserId(const std::string& userId);

    /**
     * @brief 读取投资者代码。
     * @return 投资者代码的只读引用。
     */
    const std::string& investorId() const noexcept;

    /**
     * @brief 设置投资者代码。
     * @param investorId 投资者代码，最多 12 字节。
     */
    void setInvestorId(const std::string& investorId);

    /**
     * @brief 读取应用标识。
     * @return 应用标识的只读引用。
     */
    const std::string& appId() const noexcept;

    /**
     * @brief 设置应用标识。
     * @param appId 应用标识，最多 32 字节。
     */
    void setAppId(const std::string& appId);

    /**
     * @brief 读取客户端认证码。
     * @return 客户端认证码的只读引用。
     */
    const std::string& authCode() const noexcept;

    /**
     * @brief 设置客户端认证码。
     * @param authCode 客户端认证码，最多 16 字节。
     */
    void setAuthCode(const std::string& authCode);

    /**
     * @brief 读取用户端产品信息。
     * @return 用户端产品信息的只读引用。
     */
    const std::string& userProductInfo() const noexcept;

    /**
     * @brief 设置用户端产品信息。
     * @param userProductInfo 用户端产品信息，最多 10 字节。
     */
    void setUserProductInfo(const std::string& userProductInfo);

    /**
     * @brief 读取交易日。
     * @return 交易日。
     */
    AsterDate tradingDate() const noexcept;

    /**
     * @brief 设置交易日。
     * @param tradingDate 交易日。
     */
    void setTradingDate(AsterDate tradingDate) noexcept;

    /**
     * @brief 读取接口端产品信息。
     * @return 接口端产品信息的只读引用。
     */
    const std::string& interfaceProductInfo() const noexcept;

    /**
     * @brief 设置接口端产品信息。
     * @param interfaceProductInfo 接口端产品信息，最多 10 字节。
     */
    void setInterfaceProductInfo(const std::string& interfaceProductInfo);

    /**
     * @brief 读取协议信息。
     * @return 协议信息的只读引用。
     */
    const std::string& protocolInfo() const noexcept;

    /**
     * @brief 设置协议信息。
     * @param protocolInfo 协议信息，最多 10 字节。
     */
    void setProtocolInfo(const std::string& protocolInfo);

    /**
     * @brief 读取网卡地址。
     * @return 网卡地址的只读引用。
     */
    const std::string& macAddress() const noexcept;

    /**
     * @brief 设置网卡地址。
     * @param macAddress 网卡地址，最多 20 字节。
     */
    void setMacAddress(const std::string& macAddress);

    /**
     * @brief 读取登录备注。
     * @return 登录备注的只读引用。
     */
    const std::string& loginRemark() const noexcept;

    /**
     * @brief 设置登录备注。
     * @param loginRemark 登录备注，最多 35 字节。
     */
    void setLoginRemark(const std::string& loginRemark);

    /**
     * @brief 读取客户端端口。
     * @return 客户端端口。
     */
    int clientPort() const noexcept;

    /**
     * @brief 设置客户端端口。
     * @param clientPort 客户端端口。
     */
    void setClientPort(int clientPort) noexcept;

    /**
     * @brief 读取客户端 IP 地址。
     * @return 客户端 IP 地址的只读引用。
     */
    const std::string& clientIpAddress() const noexcept;

    /**
     * @brief 设置客户端 IP 地址。
     * @param clientIpAddress 客户端 IP 地址，最多 32 字节。
     */
    void setClientIpAddress(const std::string& clientIpAddress);

    /**
     * @brief 检查连接、流订阅和会话字段的格式。
     *
     * @return 返回首个配置错误，全部通过时返回无错误对象。
     */
    AsterError validate() const;

    /**
     * @brief 检查当前配置能否通过启动参数校验。
     *
     * @return 全部字段及组合有效时返回 true。
     */
    bool isValid() const;

    /**
     * @brief 检查配置是否处于默认状态。
     *
     * @return 连接和会话参数为空且两种流均为 Quick 时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除全部配置，恢复默认构造状态。
     */
    void clear() noexcept;

private:
    ResumeType m_privateTopic; ///< 私有流重传方式。
    ResumeType m_publicTopic; ///< 公共流重传方式。
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_userId; ///< 用户代码。
    std::string m_investorId; ///< 投资者代码。
    std::string m_appId; ///< 应用标识。
    std::string m_authCode; ///< 客户端认证码。
    std::string m_userProductInfo; ///< 用户端产品信息。
    AsterDate m_tradingDate; ///< 交易日。
    std::string m_interfaceProductInfo; ///< 接口端产品信息。
    std::string m_protocolInfo; ///< 协议信息。
    std::string m_macAddress; ///< 网卡地址。
    std::string m_loginRemark; ///< 登录备注。
    int m_clientPort; ///< 客户端端口。
    std::string m_clientIpAddress; ///< 客户端 IP 地址。
};
