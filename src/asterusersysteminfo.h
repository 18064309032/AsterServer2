#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "astertime.h"

/**
 * @brief 终端采集与注册信息。
 */
class AsterUserSystemInfo
{
public:
    /**
     * @brief 创建默认对象。
     */
    AsterUserSystemInfo();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param brokerId 经纪公司代码。
     * @param userId 用户代码。
     * @param clientSystemInfo 用户端系统内部信息。
     */
    AsterUserSystemInfo(
        const std::string& brokerId,
        const std::string& userId,
        const std::vector<std::uint8_t>& clientSystemInfo);

public:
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
     * @brief 读取用户端系统内部信息。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::vector<std::uint8_t>& clientSystemInfo() const noexcept;

    /**
     * @brief 设置用户端系统内部信息。
     *
     * @param clientSystemInfo 用户端系统内部信息。
     */
    void setClientSystemInfo(const std::vector<std::uint8_t>& clientSystemInfo);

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
     * @brief 读取登录成功时间。
     *
     * @return 当前字段值。
     */
    AsterTime clientLoginTime() const noexcept;

    /**
     * @brief 设置登录成功时间。
     *
     * @param clientLoginTime 登录成功时间。
     */
    void setClientLoginTime(AsterTime clientLoginTime) noexcept;

    /**
     * @brief 读取App代码。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& clientAppId() const noexcept;

    /**
     * @brief 设置App代码。
     *
     * @param clientAppId App代码，最多 32 字节。
     */
    void setClientAppId(const std::string& clientAppId);

    /**
     * @brief 读取用户公网IP。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& clientPublicIp() const noexcept;

    /**
     * @brief 设置用户公网IP。
     *
     * @param clientPublicIp 用户公网IP，最多 32 字节。
     */
    void setClientPublicIp(const std::string& clientPublicIp);

    /**
     * @brief 读取客户登录备注2。
     *
     * @return 当前对象持有的只读引用。
     */
    const std::string& clientLoginRemark() const noexcept;

    /**
     * @brief 设置客户登录备注2。
     *
     * @param clientLoginRemark 客户登录备注2，最多 150 字节。
     */
    void setClientLoginRemark(const std::string& clientLoginRemark);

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
    std::string m_brokerId; ///< 经纪公司代码。
    std::string m_userId; ///< 用户代码。
    std::vector<std::uint8_t> m_clientSystemInfo; ///< 用户端系统内部信息。
    int m_clientPort; ///< 终端IP端口。
    AsterTime m_clientLoginTime; ///< 登录成功时间。
    std::string m_clientAppId; ///< App代码。
    std::string m_clientPublicIp; ///< 用户公网IP。
    std::string m_clientLoginRemark; ///< 客户登录备注2。
};
