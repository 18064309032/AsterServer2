#pragma once

#include <cstdint>
#include <string>

#include "asterdatetime.h"

/**
 * @brief 系统用户资料，仅保存密码哈希，不执行密码验证、权限裁决或会话管理。
 */
class AsterUser
{
public:
    /**
     * @brief 复制登录名，编号初始为 0，权限标志为 false，其他字段初始未设置。
     *
     * @param username 登录名，入口负责校验唯一性、长度和允许字符。
     */
    explicit AsterUser(const std::string& username);

public:
    /**
     * @brief 读取用户编号。
     *
     * @return 用户编号，0 表示尚未分配。
     */
    std::int64_t id() const noexcept;

    /**
     * @brief 读取登录名。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& username() const noexcept;

    /**
     * @brief 读取姓名或显示名称。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& displayName() const noexcept;

    /**
     * @brief 读取密码哈希编码，仅供内部认证和持久化，禁止输出到客户端、广播或日志。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& passwordHash() const noexcept;

    /**
     * @brief 读取管理员标志。
     *
     * @return 保存的标志，默认 false，具体授权由认证流程判断。
     */
    bool isAdmin() const noexcept;

    /**
     * @brief 读取是否允许使用系统。
     *
     * @return 保存的标志，默认 false，具体授权由认证流程判断。
     */
    bool isEnabled() const noexcept;

    /**
     * @brief 读取联系邮箱。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& email() const noexcept;

    /**
     * @brief 读取联系电话。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& phone() const noexcept;

    /**
     * @brief 读取创建时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& createdAt() const noexcept;

    /**
     * @brief 读取最后修改时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& updatedAt() const noexcept;

    /**
     * @brief 读取最近成功登录时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& lastLoginAt() const noexcept;

    /**
     * @brief 读取最近成功登录 IP。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& lastLoginIp() const noexcept;

    /**
     * @brief 保存用户编号，不执行格式校验或业务动作。
     *
     * @param id 数据库分配或加载的用户编号。
     */
    void setId(std::int64_t id) noexcept;

    /**
     * @brief 保存姓名或显示名称，不执行格式校验或业务动作。
     *
     * @param displayName 对应文本，必填、格式及空白规则由入口校验。
     */
    void setDisplayName(const std::string& displayName);

    /**
     * @brief 保存密码哈希编码，须由成熟密码哈希库生成，不接受明文密码，不执行格式校验或业务动作。
     *
     * @param passwordHash 包含算法、盐和参数的哈希编码，禁止记录日志或公开。
     */
    void setPasswordHash(const std::string& passwordHash);

    /**
     * @brief 保存管理员标志，不执行格式校验或业务动作。
     *
     * @param admin 对应标志，修改后会话和权限处理由认证流程负责。
     */
    void setAdmin(bool admin) noexcept;

    /**
     * @brief 保存是否允许使用系统，不执行格式校验或业务动作。
     *
     * @param enabled 对应标志，修改后会话和权限处理由认证流程负责。
     */
    void setEnabled(bool enabled) noexcept;

    /**
     * @brief 保存联系邮箱，不执行格式校验或业务动作。
     *
     * @param email 对应文本，必填、格式及空白规则由入口校验。
     */
    void setEmail(const std::string& email);

    /**
     * @brief 保存联系电话，不执行格式校验或业务动作。
     *
     * @param phone 对应文本，必填、格式及空白规则由入口校验。
     */
    void setPhone(const std::string& phone);

    /**
     * @brief 保存创建时间，不执行格式校验或业务动作。
     *
     * @param createdAt 对应时间，未设置值由入口处理并校验必填及先后关系。
     */
    void setCreatedAt(const AsterDateTime& createdAt);

    /**
     * @brief 保存最后修改时间，不执行格式校验或业务动作。
     *
     * @param updatedAt 对应时间，未设置值由入口处理并校验必填及先后关系。
     */
    void setUpdatedAt(const AsterDateTime& updatedAt);

    /**
     * @brief 保存最近成功登录时间，不执行格式校验或业务动作。
     *
     * @param lastLoginAt 对应时间，未设置值由入口处理并校验必填及先后关系。
     */
    void setLastLoginAt(const AsterDateTime& lastLoginAt);

    /**
     * @brief 保存最近成功登录 IP，不执行格式校验或业务动作。
     *
     * @param lastLoginIp 对应文本，必填、格式及空白规则由入口校验。
     */
    void setLastLoginIp(const std::string& lastLoginIp);

private:
    std::int64_t m_id; ///< 用户编号，默认 0 表示尚未分配
    std::string m_username; ///< 登录名
    std::string m_displayName; ///< 姓名或显示名称，默认空
    std::string m_passwordHash; ///< 密码哈希编码，不保存明文，禁止公开或记录日志
    bool m_admin; ///< 管理员标志，默认 false
    bool m_enabled; ///< 是否允许使用系统，默认 false
    std::string m_email; ///< 联系邮箱，默认空
    std::string m_phone; ///< 联系电话，默认空
    AsterDateTime m_createdAt; ///< 创建时间，默认未设置
    AsterDateTime m_updatedAt; ///< 最后修改时间，默认未设置
    AsterDateTime m_lastLoginAt; ///< 最近成功登录时间，默认未设置
    std::string m_lastLoginIp; ///< 最近成功登录 IP，默认空
};
