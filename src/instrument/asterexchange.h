#pragma once

#include <string>

/**
 * @brief 交易所资料，对应 exchanges 表，不负责数据库访问或时区解析。
 */
class AsterExchange
{
public:
    /**
     * @brief 复制交易所编码，其余资料初始为空，由入口校验并填充。
     *
     * @param code 交易所编码，仅允许非空大写英文字母和数字，由入口校验。
     */
    explicit AsterExchange(const std::string& code);

public:
    /**
     * @brief 读取交易所编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& code() const noexcept;

    /**
     * @brief 读取交易所全称。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 读取交易所简称。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& shortName() const noexcept;

    /**
     * @brief 读取ISO 两位国家代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& countryCode() const noexcept;

    /**
     * @brief 读取国家中文名称。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& countryName() const noexcept;

    /**
     * @brief 读取IANA 时区名称。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& timezone() const noexcept;

    /**
     * @brief 读取官方网站。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& website() const noexcept;

    /**
     * @brief 读取办公地址。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& address() const noexcept;

    /**
     * @brief 读取联系电话。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& phone() const noexcept;

    /**
     * @brief 读取联系邮箱。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& email() const noexcept;

    /**
     * @brief 读取简介或备注。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& description() const noexcept;

    /**
     * @brief 复制交易所全称，不自动规范化或校验输入。
     *
     * @param name 交易所全称，入口负责校验必填、格式及空白规则。
     */
    void setName(const std::string& name);

    /**
     * @brief 复制交易所简称，不自动规范化或校验输入。
     *
     * @param shortName 交易所简称，入口负责校验必填、格式及空白规则。
     */
    void setShortName(const std::string& shortName);

    /**
     * @brief 复制ISO 两位国家代码，不自动规范化或校验输入。
     *
     * @param countryCode ISO 两位国家代码，入口负责校验必填、格式及空白规则。
     */
    void setCountryCode(const std::string& countryCode);

    /**
     * @brief 复制国家中文名称，不自动规范化或校验输入。
     *
     * @param countryName 国家中文名称，入口负责校验必填、格式及空白规则。
     */
    void setCountryName(const std::string& countryName);

    /**
     * @brief 复制IANA 时区名称，不自动规范化或校验输入。
     *
     * @param timezone IANA 时区名称，入口负责校验必填、格式及空白规则。
     */
    void setTimezone(const std::string& timezone);

    /**
     * @brief 复制官方网站，不自动规范化或校验输入。
     *
     * @param website 官方网站，入口负责校验必填、格式及空白规则。
     */
    void setWebsite(const std::string& website);

    /**
     * @brief 复制办公地址，不自动规范化或校验输入。
     *
     * @param address 办公地址，入口负责校验必填、格式及空白规则。
     */
    void setAddress(const std::string& address);

    /**
     * @brief 复制联系电话，不自动规范化或校验输入。
     *
     * @param phone 联系电话，入口负责校验必填、格式及空白规则。
     */
    void setPhone(const std::string& phone);

    /**
     * @brief 复制联系邮箱，不自动规范化或校验输入。
     *
     * @param email 联系邮箱，入口负责校验必填、格式及空白规则。
     */
    void setEmail(const std::string& email);

    /**
     * @brief 复制简介或备注，不自动规范化或校验输入。
     *
     * @param description 简介或备注，入口负责校验必填、格式及空白规则。
     */
    void setDescription(const std::string& description);

private:
    std::string m_code; ///< 交易所编码
    std::string m_name; ///< 交易所全称
    std::string m_shortName; ///< 交易所简称
    std::string m_countryCode; ///< ISO 两位国家代码
    std::string m_countryName; ///< 国家中文名称
    std::string m_timezone; ///< IANA 时区名称
    std::string m_website; ///< 官方网站
    std::string m_address; ///< 办公地址
    std::string m_phone; ///< 联系电话
    std::string m_email; ///< 联系邮箱
    std::string m_description; ///< 简介或备注
};
