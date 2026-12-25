#pragma once

#include <json/value.h>

#include <cstddef>
#include <string>

/**
 * @brief 保存向 CTP 名字服务器注册的用户信息，供行情和交易接入共用。
 */
class AsterFensUserInfo
{
public:
    enum class LoginMode
    {
        Trade,    ///< 交易。
        Transfer  ///< 转账。
    };

public:
    /**
     * @brief 创建两个编码均为空、登录模式为 Trade 的注册信息。
     */
    AsterFensUserInfo() noexcept;

    /**
     * @brief 从 JSON 对象读取FENS 注册信息，缺省的可选字段沿用默认值。
     *
     * @param json fensUserInfo 节点。
     *
     * @throws std::invalid_argument 字段格式错误时指出对应字段。
     */
    explicit AsterFensUserInfo(const Json::Value& json);

    /**
     * @brief 复制注册字段，保留原始输入供 isValid 检查。
     *
     * @param brokerId 经纪公司编码，允许为空。
     * @param userId 用户编码，允许为空。
     * @param loginMode 注册时使用的登录模式。
     */
    AsterFensUserInfo(const std::string& brokerId, const std::string& userId, LoginMode loginMode = LoginMode::Trade);

public:
    /**
     * @brief 读取注册用的经纪公司编码。
     *
     * @return 当前对象持有的编码引用。
     */
    const std::string& brokerId() const noexcept;

    /**
     * @brief 保存经纪公司编码，校验时使用原始输入。
     *
     * @param brokerId 经纪公司编码，允许为空。
     */
    void setBrokerId(const std::string& brokerId);

    /**
     * @brief 读取注册用的用户编码。
     *
     * @return 当前对象持有的编码引用。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 保存用户编码，校验时使用原始输入。
     *
     * @param userId 用户编码，允许为空。
     */
    void setUserId(const std::string& userId);

    /**
     * @brief 读取名字服务器的登录模式。
     *
     * @return 当前登录模式。
     */
    LoginMode loginMode() const noexcept;

    /**
     * @brief 设置向名字服务器注册时使用的模式。
     *
     * @param loginMode 交易或转账模式。
     */
    void setLoginMode(LoginMode loginMode) noexcept;

    /**
     * @brief 检查注册字段能否按现有 CTP 字段格式传递。
     *
     * @return 经纪公司和用户编码分别不超过 10 和 15 字节、均不含空字符且模式有效时返回 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断所有字段是否处于默认状态。
     *
     * @return 两个编码均为空且登录模式为 Trade 时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清空两个编码并恢复 Trade 登录模式。
     */
    void clear() noexcept;

private:
    static constexpr std::size_t MaxBrokerIdLength = 10; ///< BrokerID 预留结束符后的最大字节数。
    static constexpr std::size_t MaxUserIdLength = 15; ///< UserID 预留结束符后的最大字节数。

    std::string m_brokerId; ///< 经纪公司编码。
    std::string m_userId; ///< FENS 用户编码。
    LoginMode m_loginMode; ///< 名字服务器登录模式。
};
