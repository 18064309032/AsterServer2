#pragma once

#include <string>

#include "asterdatetime.h"
#include "astertimezone.h"

/**
 * @brief 交易所基础资料。代码和名称由外部数据提供，时区由调用方指定。
 */
class AsterExchange
{
public:
    enum class Property
    {
        Unknown, ///< 未知。
        Normal, ///< 普通。
        GenerateOrderByTrade ///< 成交生成报单。
    };

public:
    /**
     * @brief 创建无效交易所，代码和名称为空，时区无效。
     */
    AsterExchange();

    /**
     * @brief 保存柜台基础资料，不推断交易所时区。无效输入保持空状态。
     *
     * @param code 交易所代码。
     * @param name 交易所名称。
     * @param property 交易所属性。
     */
    AsterExchange(const std::string& code, const std::string& name, Property property);

    /**
     * @brief 复制交易所资料。任一字段不合法时，整个对象保持默认无效状态。
     *
     * @param code 非空且不含 ASCII 空白或控制字符的代码，保留大小写，不限制长度。
     * @param name 非空白名称，允许内部空格，不允许内嵌空字符。
     * @param timeZone 交易所使用的有效时区。
     */
    AsterExchange(const std::string& code, const std::string& name, const AsterTimeZone& timeZone);

public:
    /**
     * @brief 检查基础资料，不要求本地时区已配置。
     *
     * @return 标识及业务字段有效时为真。
     */
    bool hasValidDefinition() const noexcept;

    /**
     * @brief 检查交易所资料是否完整，不查询外部交易所名录。
     *
     * @return 代码、名称和时区均有效时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 获取原始交易所代码。
     *
     * @return 当前对象持有的只读引用，对象销毁或重新赋值后不再使用。
     */
    const std::string& code() const noexcept;

    /**
     * @brief 获取交易所名称。
     *
     * @return 当前对象持有的只读引用，对象销毁或重新赋值后不再使用。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 获取交易所时区。
     *
     * @return 当前对象持有的只读引用，对象销毁或重新赋值后不再使用。
     */
    const AsterTimeZone& timeZone() const noexcept;

    /**
     * @brief 获取交易所属性。
     *
     * @return 交易所属性。
     */
    Property property() const noexcept;

    /**
     * @brief 设置交易所属性。
     *
     * @param property 交易所属性。
     */
    void setProperty(Property property) noexcept;

    /**
     * @brief 将本机系统时钟表示为交易所当地时间，不访问柜台。
     *
     * @return 当地日期时间，资料无效或时区转换失败时返回无效值。
     */
    AsterDateTime currentDateTime() const;

    /**
     * @brief 比较完整交易所资料，代码及名称区分大小写。
     *
     * @param other 另一个交易所对象。
     *
     * @return 代码、名称及时间表示均相同时为真。
     */
    bool operator==(const AsterExchange& other) const noexcept;

private:
    std::string m_code; ///< 交易所代码。
    std::string m_name; ///< 交易所名称。
    AsterTimeZone m_timeZone; ///< 交易所时区。

    Property m_property; ///< 交易所属性。
};
