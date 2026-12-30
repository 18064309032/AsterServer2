#pragma once

#include <cstdint>
#include <string>
#include <vector>

/**
 * @brief 交易账户身份及连接资料，不保存交易密码、资金密码或 AuthCode，不管理资金和柜台会话。
 */
class AsterAccount
{
public:
    /**
     * @brief 复制账户唯一身份；编号为 0、启用为 false，其他字符串及地址列表为空。
     *
     * @param environment 接入环境，区分实盘及不同模拟环境。
     * @param brokerCode CTP 经纪公司代码，保留前导零。
     * @param userId CTP 登录账号，不默认等于投资者编号或资金账号。
     */
    AsterAccount(const std::string& environment, const std::string& brokerCode, const std::string& userId);

public:
    /**
     * @brief 读取本地账户主键。
     *
     * @return 本地编号，0 表示尚未分配，不是 CTP 资金账号。
     */
    std::int64_t id() const noexcept;

    /**
     * @brief 读取账户显示名称。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 读取CTP 经纪公司代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& brokerCode() const noexcept;

    /**
     * @brief 读取期货公司名称。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& brokerName() const noexcept;

    /**
     * @brief 读取CTP 登录账号。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& userId() const noexcept;

    /**
     * @brief 读取CTP 投资者编号。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& investorId() const noexcept;

    /**
     * @brief 读取CTP 资金账号。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& accountId() const noexcept;

    /**
     * @brief 读取接入环境标识。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& environment() const noexcept;

    /**
     * @brief 读取行情前置地址列表。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::vector<std::string>& mdFronts() const noexcept;

    /**
     * @brief 读取交易前置地址列表。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::vector<std::string>& tdFronts() const noexcept;

    /**
     * @brief 读取CTP AppID。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& appId() const noexcept;

    /**
     * @brief 读取CTP UserProductInfo。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& productInfo() const noexcept;

    /**
     * @brief 读取是否允许选用账户，不表示柜台登录或交易就绪。
     *
     * @return 允许选用时为 true，默认 false。
     */
    bool isEnabled() const noexcept;

    /**
     * @brief 读取账户备注。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& description() const noexcept;

    /**
     * @brief 保存本地账户主键，不执行连接、格式校验或权限动作。
     *
     * @param id 数据库分配或加载的本地账户编号。
     */
    void setId(std::int64_t id) noexcept;

    /**
     * @brief 保存账户显示名称，不执行连接、格式校验或权限动作。
     *
     * @param name 对应资料，入口校验必填、格式、空白及 SDK 长度限制。
     */
    void setName(const std::string& name);

    /**
     * @brief 保存期货公司名称，不执行连接、格式校验或权限动作。
     *
     * @param brokerName 对应资料，入口校验必填、格式、空白及 SDK 长度限制。
     */
    void setBrokerName(const std::string& brokerName);

    /**
     * @brief 保存CTP 投资者编号，不执行连接、格式校验或权限动作。
     *
     * @param investorId 对应资料，入口校验必填、格式、空白及 SDK 长度限制。
     */
    void setInvestorId(const std::string& investorId);

    /**
     * @brief 保存CTP 资金账号，不执行连接、格式校验或权限动作。
     *
     * @param accountId 对应资料，入口校验必填、格式、空白及 SDK 长度限制。
     */
    void setAccountId(const std::string& accountId);

    /**
     * @brief 保存行情前置地址列表，不执行连接、格式校验或权限动作。
     *
     * @param fronts 按原顺序复制的地址列表，入口校验非空、重复及协议、主机和端口。
     */
    void setMdFronts(const std::vector<std::string>& fronts);

    /**
     * @brief 保存交易前置地址列表，不执行连接、格式校验或权限动作。
     *
     * @param fronts 按原顺序复制的地址列表，入口校验非空、重复及协议、主机和端口。
     */
    void setTdFronts(const std::vector<std::string>& fronts);

    /**
     * @brief 保存CTP AppID，不执行连接、格式校验或权限动作。
     *
     * @param appId 对应资料，入口校验必填、格式、空白及 SDK 长度限制。
     */
    void setAppId(const std::string& appId);

    /**
     * @brief 保存CTP UserProductInfo，不执行连接、格式校验或权限动作。
     *
     * @param productInfo 对应资料，入口校验必填、格式、空白及 SDK 长度限制。
     */
    void setProductInfo(const std::string& productInfo);

    /**
     * @brief 保存是否允许选用账户，不执行连接、格式校验或权限动作。
     *
     * @param enabled 是否允许选用，不改变会话状态。
     */
    void setEnabled(bool enabled) noexcept;

    /**
     * @brief 保存账户备注，不执行连接、格式校验或权限动作。
     *
     * @param description 对应资料，入口校验必填、格式、空白及 SDK 长度限制。
     */
    void setDescription(const std::string& description);

private:
    std::int64_t m_id; ///< 本地账户主键，默认 0 表示尚未分配
    std::string m_name; ///< 账户显示名称，默认空
    std::string m_brokerCode; ///< CTP 经纪公司代码
    std::string m_brokerName; ///< 期货公司名称，默认空
    std::string m_userId; ///< CTP 登录账号
    std::string m_investorId; ///< CTP 投资者编号，默认空
    std::string m_accountId; ///< CTP 资金账号，默认空
    std::string m_environment; ///< 接入环境标识
    std::vector<std::string> m_mdFronts; ///< 行情前置地址列表，默认空
    std::vector<std::string> m_tdFronts; ///< 交易前置地址列表，默认空
    std::string m_appId; ///< CTP AppID，默认空
    std::string m_productInfo; ///< CTP UserProductInfo，默认空
    bool m_enabled; ///< 是否允许选用账户，默认 false
    std::string m_description; ///< 账户备注，默认空
};
