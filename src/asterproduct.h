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

    enum class PositionType
    {
        Unknown, ///< 未知。
        Net, ///< 净持仓。
        Gross ///< 综合持仓。
    };

    enum class PositionDateType
    {
        Unknown, ///< 未知。
        UseHistory, ///< 区分今昨仓。
        NoHistory ///< 不区分今昨仓。
    };

    enum class CloseDealType
    {
        Unknown, ///< 未知。
        Normal, ///< 普通。
        SpeculationFirst ///< 投机优先。
    };

    enum class MortgageFundUseRange
    {
        Unknown, ///< 未知。
        Disabled, ///< 不可使用。
        Margin, ///< 仅保证金。
        All, ///< 手续费、盈亏和保证金。
        CnyThree ///< 人民币方案三。
    };

    enum class ControlLevel
    {
        Unknown, ///< 未知。
        Disabled, ///< 不控制。
        Product, ///< 品种级。
        Instrument ///< 合约级。
    };

public:
    /**
     * @brief 创建无效品种，类型为 Unknown，其他字段为空。
     */
    AsterProduct();

public:
    /**
     * @brief 检查基础资料，不要求本地交易时段已配置。
     *
     * @return 标识及业务字段有效时为真。
     */
    bool hasValidDefinition() const noexcept;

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
     * @brief 获取交易所产品代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& exchangeProductCode() const noexcept;

    /**
     * @brief 设置交易所产品代码。
     *
     * @param exchangeProductCode 交易所产品代码，按值复制。
     */
    void setExchangeProductCode(const std::string& exchangeProductCode);

    /**
     * @brief 获取合约数量乘数。
     *
     * @return 合约数量乘数。
     */
    int multiplier() const noexcept;

    /**
     * @brief 设置合约数量乘数。
     *
     * @param multiplier 合约数量乘数。
     */
    void setMultiplier(int multiplier) noexcept;

    /**
     * @brief 获取最小变动价位。
     *
     * @return 最小变动价位。
     */
    double priceTick() const noexcept;

    /**
     * @brief 设置最小变动价位。
     *
     * @param priceTick 最小变动价位。
     */
    void setPriceTick(double priceTick) noexcept;

    /**
     * @brief 获取市价单最小手数。
     *
     * @return 市价单最小手数。
     */
    int minMarketOrderVolume() const noexcept;

    /**
     * @brief 设置市价单最小手数。
     *
     * @param minMarketOrderVolume 市价单最小手数。
     */
    void setMinMarketOrderVolume(int minMarketOrderVolume) noexcept;

    /**
     * @brief 获取市价单最大手数。
     *
     * @return 市价单最大手数。
     */
    int maxMarketOrderVolume() const noexcept;

    /**
     * @brief 设置市价单最大手数。
     *
     * @param maxMarketOrderVolume 市价单最大手数。
     */
    void setMaxMarketOrderVolume(int maxMarketOrderVolume) noexcept;

    /**
     * @brief 获取限价单最小手数。
     *
     * @return 限价单最小手数。
     */
    int minLimitOrderVolume() const noexcept;

    /**
     * @brief 设置限价单最小手数。
     *
     * @param minLimitOrderVolume 限价单最小手数。
     */
    void setMinLimitOrderVolume(int minLimitOrderVolume) noexcept;

    /**
     * @brief 获取限价单最大手数。
     *
     * @return 限价单最大手数。
     */
    int maxLimitOrderVolume() const noexcept;

    /**
     * @brief 设置限价单最大手数。
     *
     * @param maxLimitOrderVolume 限价单最大手数。
     */
    void setMaxLimitOrderVolume(int maxLimitOrderVolume) noexcept;

    /**
     * @brief 获取持仓类型。
     *
     * @return 持仓类型。
     */
    PositionType positionType() const noexcept;

    /**
     * @brief 设置持仓类型。
     *
     * @param positionType 持仓类型。
     */
    void setPositionType(PositionType positionType) noexcept;

    /**
     * @brief 获取持仓日期类型。
     *
     * @return 持仓日期类型。
     */
    PositionDateType positionDateType() const noexcept;

    /**
     * @brief 设置持仓日期类型。
     *
     * @param positionDateType 持仓日期类型。
     */
    void setPositionDateType(PositionDateType positionDateType) noexcept;

    /**
     * @brief 获取平仓处理方式。
     *
     * @return 平仓处理方式。
     */
    CloseDealType closeDealType() const noexcept;

    /**
     * @brief 设置平仓处理方式。
     *
     * @param closeDealType 平仓处理方式。
     */
    void setCloseDealType(CloseDealType closeDealType) noexcept;

    /**
     * @brief 获取质押资金使用范围。
     *
     * @return 质押资金使用范围。
     */
    MortgageFundUseRange mortgageFundUseRange() const noexcept;

    /**
     * @brief 设置质押资金使用范围。
     *
     * @param mortgageFundUseRange 质押资金使用范围。
     */
    void setMortgageFundUseRange(MortgageFundUseRange mortgageFundUseRange) noexcept;

    /**
     * @brief 获取标的乘数。
     *
     * @return 标的乘数。
     */
    double underlyingMultiple() const noexcept;

    /**
     * @brief 设置标的乘数。
     *
     * @param underlyingMultiple 标的乘数。
     */
    void setUnderlyingMultiple(double underlyingMultiple) noexcept;

    /**
     * @brief 获取开仓量限制粒度。
     *
     * @return 开仓量限制粒度。
     */
    ControlLevel openLimitControlLevel() const noexcept;

    /**
     * @brief 设置开仓量限制粒度。
     *
     * @param openLimitControlLevel 开仓量限制粒度。
     */
    void setOpenLimitControlLevel(ControlLevel openLimitControlLevel) noexcept;

    /**
     * @brief 获取报单频率限制粒度。
     *
     * @return 报单频率限制粒度。
     */
    ControlLevel orderFrequencyControlLevel() const noexcept;

    /**
     * @brief 设置报单频率限制粒度。
     *
     * @param orderFrequencyControlLevel 报单频率限制粒度。
     */
    void setOrderFrequencyControlLevel(ControlLevel orderFrequencyControlLevel) noexcept;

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

    std::string m_exchangeProductCode; ///< 交易所产品代码。
    int m_multiplier; ///< 合约数量乘数。
    double m_priceTick; ///< 最小变动价位。
    int m_minMarketOrderVolume; ///< 市价单最小手数。
    int m_maxMarketOrderVolume; ///< 市价单最大手数。
    int m_minLimitOrderVolume; ///< 限价单最小手数。
    int m_maxLimitOrderVolume; ///< 限价单最大手数。
    PositionType m_positionType; ///< 持仓类型。
    PositionDateType m_positionDateType; ///< 持仓日期类型。
    CloseDealType m_closeDealType; ///< 平仓处理方式。
    MortgageFundUseRange m_mortgageFundUseRange; ///< 质押资金使用范围。
    double m_underlyingMultiple; ///< 标的乘数。
    ControlLevel m_openLimitControlLevel; ///< 开仓量限制粒度。
    ControlLevel m_orderFrequencyControlLevel; ///< 报单频率限制粒度。
};
