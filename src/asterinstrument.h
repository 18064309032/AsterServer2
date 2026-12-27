#pragma once

#include <string>

#include "asterdate.h"
#include "asterproduct.h"

/**
 * @brief 合约资料，分别保留原生标识、交易所标识和本地品种编码。
 */
class AsterInstrument
{
public:
    enum class LifePhase
    {
        Unknown,    ///< 未知。
        NotStarted, ///< 尚未开始。
        Started,    ///< 已开始。
        Paused,     ///< 暂停。
        Expired     ///< 已到期。
    };

    enum class OptionType
    {
        Unknown, ///< 未知。
        Call, ///< 看涨。
        Put ///< 看跌。
    };

    enum class CombinationType
    {
        Unknown, ///< 未知。
        Futures, ///< 期货组合。
        BullSpread, ///< 牛市垂直价差。
        BearSpread, ///< 熊市垂直价差。
        Straddle, ///< 跨式。
        Strangle, ///< 宽跨式。
        Covered, ///< 备兑。
        CalendarSpread, ///< 时间价差。
        OptionLock, ///< 期权对锁。
        BuyCovered, ///< 买备兑。
        BuyVertical, ///< 买入期权垂直价差。
        SellVertical ///< 卖出期权垂直价差。
    };

public:
    /**
     * @brief 创建尚未设置品种、原生编码及交割年月的无效合约。
     */
    AsterInstrument();

public:
    /**
     * @brief 检查合约资料的完整性，不判断当前能否交易。
     * 市价手数上下限可同时为零，创建日和成对的交割起止日期可缺省。
     *
     * @return 身份、名称、交易规格、上市与到期日期及生命周期有效，且可选资料无冲突时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 获取所属品种编码。
     *
     * @return 合约持有的品种编码只读引用。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 复制品种编码，保留原生编码与交割年月。
     *
     * @param productCode 所属品种编码。
     */
    void setProductCode(const std::string& productCode);

    /**
     * @brief 按品种编码、年份末两位和两位月份生成普通期货标准编码，保留大小写。
     *
     * @return 非普通期货、品种编码无效或交割年月无效时返回空串。
     */
    std::string code() const;

    /**
     * @brief 获取交易接口提供的原生合约编码。
     *
     * @return 合约持有的原始字符串只读引用。
     */
    const std::string& nativeCode() const noexcept;

    /**
     * @brief 原样复制原生编码，不从中解析交割年月。
     *
     * @param code 交易接口返回的合约编码，例如 CTP 的 InstrumentID。
     */
    void setNativeCode(const std::string& code);

    /**
     * @brief 获取完整交割年份。
     *
     * @return 最近设置的年份，默认为零。
     */
    int deliveryYear() const noexcept;

    /**
     * @brief 获取交割月份。
     *
     * @return 最近设置的月份，默认为零。
     */
    int deliveryMonth() const noexcept;

    /**
     * @brief 同时设置交割年月，超出范围的输入会使合约无效。
     *
     * @param year 完整年份，范围为 1 至 9999。
     * @param month 月份，范围为 1 至 12。
     */
    void setDelivery(int year, int month) noexcept;

    /**
     * @brief 获取合约名称。
     *
     * @return 合约持有的只读引用。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 设置合约名称。
     *
     * @param name 合约名称，按值复制。
     */
    void setName(const std::string& name);

    /**
     * @brief 获取每手合约乘数。
     *
     * @return 当前值，默认为 0。
     */
    int multiplier() const noexcept;

    /**
     * @brief 设置每手合约乘数。
     *
     * @param multiplier 每手合约乘数。
     */
    void setMultiplier(int multiplier) noexcept;

    /**
     * @brief 获取最小变动价位。
     *
     * @return 当前值，默认为 0.0。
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
     * @return 当前值，默认为 0。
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
     * @return 当前值，默认为 0。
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
     * @return 当前值，默认为 0。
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
     * @return 当前值，默认为 0。
     */
    int maxLimitOrderVolume() const noexcept;

    /**
     * @brief 设置限价单最大手数。
     *
     * @param maxLimitOrderVolume 限价单最大手数。
     */
    void setMaxLimitOrderVolume(int maxLimitOrderVolume) noexcept;

    /**
     * @brief 获取创建日。
     *
     * @return 合约持有的只读引用。
     */
    const AsterDate& createDate() const noexcept;

    /**
     * @brief 设置创建日。
     *
     * @param createDate 创建日，按值复制。
     */
    void setCreateDate(const AsterDate& createDate) noexcept;

    /**
     * @brief 获取上市日。
     *
     * @return 合约持有的只读引用。
     */
    const AsterDate& openDate() const noexcept;

    /**
     * @brief 设置上市日。
     *
     * @param openDate 上市日，按值复制。
     */
    void setOpenDate(const AsterDate& openDate) noexcept;

    /**
     * @brief 获取到期日。
     *
     * @return 合约持有的只读引用。
     */
    const AsterDate& expireDate() const noexcept;

    /**
     * @brief 设置到期日。
     *
     * @param expireDate 到期日，按值复制。
     */
    void setExpireDate(const AsterDate& expireDate) noexcept;

    /**
     * @brief 获取开始交割日。
     *
     * @return 合约持有的只读引用。
     */
    const AsterDate& startDeliveryDate() const noexcept;

    /**
     * @brief 设置开始交割日。
     *
     * @param startDeliveryDate 开始交割日，按值复制。
     */
    void setStartDeliveryDate(const AsterDate& startDeliveryDate) noexcept;

    /**
     * @brief 获取结束交割日。
     *
     * @return 合约持有的只读引用。
     */
    const AsterDate& endDeliveryDate() const noexcept;

    /**
     * @brief 设置结束交割日。
     *
     * @param endDeliveryDate 结束交割日，按值复制。
     */
    void setEndDeliveryDate(const AsterDate& endDeliveryDate) noexcept;

    /**
     * @brief 获取合约生命周期阶段。
     *
     * @return 当前值，默认为 LifePhase::Unknown。
     */
    LifePhase lifePhase() const noexcept;

    /**
     * @brief 设置合约生命周期阶段。
     *
     * @param lifePhase 合约生命周期阶段。
     */
    void setLifePhase(LifePhase lifePhase) noexcept;

    /**
     * @brief 获取接口报告的当前交易标志。
     *
     * @return 当前值，默认为 false。
     */
    bool isTrading() const noexcept;

    /**
     * @brief 设置接口报告的当前交易标志。
     *
     * @param trading 接口报告的当前交易标志。
     */
    void setTrading(bool trading) noexcept;

    /**
     * @brief 获取持仓类型。
     *
     * @return 当前值，默认为 AsterProduct::PositionType::Unknown。
     */
    AsterProduct::PositionType positionType() const noexcept;

    /**
     * @brief 设置持仓类型。
     *
     * @param positionType 持仓类型。
     */
    void setPositionType(AsterProduct::PositionType positionType) noexcept;

    /**
     * @brief 获取持仓日期类型。
     *
     * @return 当前值，默认为 AsterProduct::PositionDateType::Unknown。
     */
    AsterProduct::PositionDateType positionDateType() const noexcept;

    /**
     * @brief 设置持仓日期类型。
     *
     * @param positionDateType 持仓日期类型。
     */
    void setPositionDateType(AsterProduct::PositionDateType positionDateType) noexcept;

    /**
     * @brief 获取接口提供的多头保证金率。
     *
     * @return 当前值，默认为 0.0。
     */
    double longMarginRatio() const noexcept;

    /**
     * @brief 设置接口提供的多头保证金率。
     *
     * @param longMarginRatio 接口提供的多头保证金率。
     */
    void setLongMarginRatio(double longMarginRatio) noexcept;

    /**
     * @brief 获取接口提供的空头保证金率。
     *
     * @return 当前值，默认为 0.0。
     */
    double shortMarginRatio() const noexcept;

    /**
     * @brief 设置接口提供的空头保证金率。
     *
     * @param shortMarginRatio 接口提供的空头保证金率。
     */
    void setShortMarginRatio(double shortMarginRatio) noexcept;

    /**
     * @brief 获取是否采用大额单边保证金算法。
     *
     * @return 当前值，默认为 false。
     */
    bool usesMaxMarginSide() const noexcept;

    /**
     * @brief 设置是否采用大额单边保证金算法。
     *
     * @param maxMarginSide 是否采用大额单边保证金算法。
     */
    void setMaxMarginSide(bool maxMarginSide) noexcept;

    /**
     * @brief 获取交易所代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 设置交易所代码。
     *
     * @param exchangeCode 交易所代码，按值复制。
     */
    void setExchangeCode(const std::string& exchangeCode);

    /**
     * @brief 获取柜台原生品种代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& nativeProductCode() const noexcept;

    /**
     * @brief 设置柜台原生品种代码。
     *
     * @param nativeProductCode 柜台原生品种代码，按值复制。
     */
    void setNativeProductCode(const std::string& nativeProductCode);

    /**
     * @brief 获取交易所合约代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& exchangeInstrumentCode() const noexcept;

    /**
     * @brief 设置交易所合约代码。
     *
     * @param exchangeInstrumentCode 交易所合约代码，按值复制。
     */
    void setExchangeInstrumentCode(const std::string& exchangeInstrumentCode);

    /**
     * @brief 获取品种类别。
     *
     * @return 品种类别。
     */
    AsterProduct::Type productType() const noexcept;

    /**
     * @brief 设置品种类别。
     *
     * @param productType 品种类别。
     */
    void setProductType(AsterProduct::Type productType) noexcept;

    /**
     * @brief 获取执行价。
     *
     * @return 执行价。
     */
    double strikePrice() const noexcept;

    /**
     * @brief 设置执行价。
     *
     * @param strikePrice 执行价。
     */
    void setStrikePrice(double strikePrice) noexcept;

    /**
     * @brief 获取期权类型。
     *
     * @return 期权类型。
     */
    OptionType optionType() const noexcept;

    /**
     * @brief 设置期权类型。
     *
     * @param optionType 期权类型。
     */
    void setOptionType(OptionType optionType) noexcept;

    /**
     * @brief 获取标的合约代码。
     *
     * @return 由对象持有的只读引用。
     */
    const std::string& underlyingInstrumentCode() const noexcept;

    /**
     * @brief 设置标的合约代码。
     *
     * @param underlyingInstrumentCode 标的合约代码，按值复制。
     */
    void setUnderlyingInstrumentCode(const std::string& underlyingInstrumentCode);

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
     * @brief 获取组合类型。
     *
     * @return 组合类型。
     */
    CombinationType combinationType() const noexcept;

    /**
     * @brief 设置组合类型。
     *
     * @param combinationType 组合类型。
     */
    void setCombinationType(CombinationType combinationType) noexcept;

    /**
     * @brief 按上市日至到期日的闭区间判断，不判断休市或暂停交易。
     *
     * @param date 待检查的日期。
     *
     * @return 日期均有效且在上市区间内时为真。
     */
    bool isListed(const AsterDate& date) const noexcept;

    /**
     * @brief 判断是否已经过到期日。
     *
     * @param date 待检查的日期。
     *
     * @return 两个日期有效且指定日期晚于到期日时为真。
     */
    bool isExpired(const AsterDate& date) const noexcept;

    /**
     * @brief 检查正价格是否符合最小变动价位，允许浮点舍入误差。
     *
     * @param price 委托价格。
     *
     * @return 价格和价位有限且为正，价格处于价位网格上时为真。
     */
    bool isValidPrice(double price) const noexcept;

    /**
     * @brief 按含上下限的范围检查市价单手数。
     *
     * @param volume 委托手数。
     *
     * @return 上下限均为正且手数在范围内时为真。
     */
    bool isValidMarketOrderVolume(int volume) const noexcept;

    /**
     * @brief 按含上下限的范围检查限价单手数。
     *
     * @param volume 委托手数。
     *
     * @return 上下限均为正且手数在范围内时为真。
     */
    bool isValidLimitOrderVolume(int volume) const noexcept;

    /**
     * @brief 计算一手普通期货价格变动一个最小价位的金额。
     *
     * @return 每手每跳金额，规格无效或结果溢出时返回 NaN。
     */
    double tickValue() const noexcept;

    /**
     * @brief 按价格、手数和乘数计算普通期货成交金额，不校验委托限制。
     *
     * @param price 正的成交价格
     * @param volume 正的成交手数。
     *
     * @return 成交金额，输入或乘数无效、计算溢出时返回 NaN。
     */
    double turnover(double price, int volume) const noexcept;

    /**
     * @brief 比较全部合约资料，包括完整年份和原生编码。
     *
     * @param other 待比较的合约。
     *
     * @return 所有字段相同时为真。
     */
    bool operator==(const AsterInstrument& other) const noexcept;

private:
    /**
     * @brief 检查交割年月是否在支持范围内。
     *
     * @return 年份和月份均有效时为真。
     */
    bool hasValidDelivery() const noexcept;

private:
    /**
     * @brief 检查编码格式，不查询市场资料。
     *
     * @param code 品种或原生合约编码。
     *
     * @return 非空且不含 ASCII 空白和控制字符时为真。
     */
    static bool isValidCode(const std::string& code) noexcept;

private:
    std::string m_productCode;   ///< 所属品种编码
    std::string m_nativeCode; ///< 原生合约编码
    int m_deliveryYear;       ///< 完整交割年份
    int m_deliveryMonth;      ///< 交割月份

    std::string m_name; ///< 合约名称
    int m_multiplier; ///< 每手合约乘数
    double m_priceTick; ///< 最小变动价位
    int m_minMarketOrderVolume; ///< 市价单最小手数
    int m_maxMarketOrderVolume; ///< 市价单最大手数
    int m_minLimitOrderVolume; ///< 限价单最小手数
    int m_maxLimitOrderVolume; ///< 限价单最大手数
    AsterDate m_createDate; ///< 创建日
    AsterDate m_openDate; ///< 上市日
    AsterDate m_expireDate; ///< 到期日
    AsterDate m_startDeliveryDate; ///< 开始交割日
    AsterDate m_endDeliveryDate; ///< 结束交割日
    LifePhase m_lifePhase; ///< 合约生命周期阶段
    bool m_trading; ///< 接口报告的当前交易标志
    AsterProduct::PositionType m_positionType; ///< 持仓类型
    AsterProduct::PositionDateType m_positionDateType; ///< 持仓日期类型
    double m_longMarginRatio; ///< 接口提供的多头保证金率
    double m_shortMarginRatio; ///< 接口提供的空头保证金率
    bool m_maxMarginSide; ///< 是否采用大额单边保证金算法

    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_nativeProductCode; ///< 柜台原生品种代码。
    std::string m_exchangeInstrumentCode; ///< 交易所合约代码。
    AsterProduct::Type m_productType; ///< 品种类别。
    double m_strikePrice; ///< 执行价。
    OptionType m_optionType; ///< 期权类型。
    std::string m_underlyingInstrumentCode; ///< 标的合约代码。
    double m_underlyingMultiple; ///< 标的乘数。
    CombinationType m_combinationType; ///< 组合类型。
};
