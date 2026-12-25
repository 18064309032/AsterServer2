#pragma once

#include <string>

#include "asterexchange.h"
#include "astertradinghours.h"

/**
 * @brief 品种基础资料，按值保存交易所编码和常规交易时间，不依赖外部对象的生命周期。
 */
class AsterProduct
{
public:
    enum class Type
    {
        Unknown,        ///< 未知类型。
        Futures,        ///< 期货。
        FuturesOption,  ///< 期货期权。
        Combination,    ///< 组合。
        Spot,           ///< 即期。
        EFP,            ///< 期转现。
        SpotOption,     ///< 现货期权。
        TAS,            ///< TAS 合约。
        MetalIndex      ///< 金属指数。
    };

public:
    /**
     * @brief 创建无效品种，类型为 Unknown，其他字段为空。
     */
    AsterProduct();

public:
    /**
     * @brief 按当前字段检查完整性及格式。允许按任意顺序赋值，使用前应检查有效性。
     *
     * @return 所有必要字段有效时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 获取所属交易所编码。
     *
     * @return 品种持有的只读引用，品种销毁或重新赋值后不再使用。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 设置所属交易所编码，其他字段保持不变。
     *
     * @param exchangeCode 所属交易所编码，按值复制。
     */
    void setExchangeCode(const std::string& exchangeCode);

    /**
     * @brief 获取品种在所属交易所的代码。
     *
     * @return 本对象持有的代码，保留原始大小写。
     */
    const std::string& code() const noexcept;

    /**
     * @brief 设置品种代码，其他字段保持不变。
     *
     * @param code 品种代码。保留大小写，有效代码非空且不含 ASCII 空白或控制字符。
     */
    void setCode(const std::string& code);

    /**
     * @brief 获取品种显示名称。
     *
     * @return 本对象持有的名称，未设置时为空串。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 设置品种名称，其他字段保持不变。
     *
     * @param name 品种名称。有效名称不能为纯空白或含有内嵌空字符。
     */
    void setName(const std::string& name);

    /**
     * @brief 获取品种类别。
     *
     * @return 产品类型，未设置时返回 Unknown。
     */
    Type type() const noexcept;

    /**
     * @brief 设置产品类型，其他字段保持不变。
     *
     * @param type 产品类型。Unknown 或未定义的枚举值使品种无效。
     */
    void setType(Type type) noexcept;

    /**
     * @brief 获取交易币种。
     *
     * @return 本对象持有的币种代码，未设置时为空串。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 设置交易币种，其他字段保持不变。
     *
     * @param currency 交易币种。有效币种代码非空且不含 ASCII 空白或控制字符。
     */
    void setCurrency(const std::string& currency);

    /**
     * @brief 获取常规交易时间，不包含特定日期的休市安排。
     *
     * @return 品种持有的只读引用，品种销毁或重新赋值后不再使用。
     */
    const AsterTradingHours& tradingHours() const noexcept;

    /**
     * @brief 设置常规交易时间，其他字段保持不变。
     *
     * @param tradingHours 常规交易时间。复制日盘和夜盘安排。
     */
    void setTradingHours(const AsterTradingHours& tradingHours);

    /**
     * @brief 比较完整品种资料，包含交易所编码及交易时间。
     *
     * @param other 待比较的品种。
     *
     * @return 所有字段相等时为真。
     */
    bool operator==(const AsterProduct& other) const noexcept;

private:
    /**
     * @brief 检查品种及币种代码，不施加外部协议的长度限制。
     *
     * @param code 待检查的代码。
     *
     * @return 非空且不含 ASCII 空白和控制字符时为真。
     */
    static bool isValidCode(const std::string& code) noexcept;

private:
    std::string m_exchangeCode; ///< 所属交易所编码。
    std::string m_code; ///< 品种代码。
    std::string m_name; ///< 品种名称。
    Type m_type; ///< 产品类型。
    std::string m_currency; ///< 交易币种代码。

    AsterTradingHours m_tradingHours; ///< 品种常规交易时间的值副本。
};
