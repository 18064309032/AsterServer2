#pragma once

#include <string>

#include "asterdate.h"

/**
 * @brief SPBM 期货、期权及品种内外的保证金参数。
 */
class AsterSpbmParameter
{
public:
    enum class Kind
    {
        Unknown, ///< 未指定。
        Future, ///< 期货。
        Option, ///< 期权。
        Intra, ///< 品种内。
        Inter, ///< 跨品种。
        AdditionalInter ///< 附加跨品种。
    };

    enum class TimeRange
    {
        Unknown, ///< 未指定。
        Usual, ///< 一般月份。
        FirstHalfBeforeDelivery, ///< 交割月前一月上半月。
        SecondHalfBeforeDelivery, ///< 交割月前一月下半月。
        Delivery ///< 交割月。
    };

public:
    /**
     * @brief 创建空记录。
     */
    AsterSpbmParameter();

public:
    /**
     * @brief 获取参数类别。
     *
     * @return 参数类别。
     */
    Kind kind() const noexcept;

    /**
     * @brief 设置参数类别。切换分支前应先调用 clear()，避免保留上个分支的数据。
     *
     * @param kind 参数类别。
     */
    void setKind(Kind kind) noexcept;

    /**
     * @brief 获取交易日。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const AsterDate& tradingDate() const noexcept;

    /**
     * @brief 复制交易日。
     *
     * @param tradingDate 交易日。
     */
    void setTradingDate(const AsterDate& tradingDate) noexcept;

    /**
     * @brief 获取交易所代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 复制交易所代码。
     *
     * @param exchangeCode 交易所代码。
     */
    void setExchangeCode(const std::string& exchangeCode);

    /**
     * @brief 获取柜台原生合约代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& nativeInstrumentCode() const noexcept;

    /**
     * @brief 复制柜台原生合约代码。
     *
     * @param nativeInstrumentCode 柜台原生合约代码。
     */
    void setNativeInstrumentCode(const std::string& nativeInstrumentCode);

    /**
     * @brief 获取产品族代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& productFamilyCode() const noexcept;

    /**
     * @brief 复制产品族代码。
     *
     * @param productFamilyCode 产品族代码。
     */
    void setProductFamilyCode(const std::string& productFamilyCode);

    /**
     * @brief 获取合约因子。
     *
     * @return 合约因子。
     */
    int contractFactor() const noexcept;

    /**
     * @brief 设置合约因子。
     *
     * @param contractFactor 合约因子。
     */
    void setContractFactor(int contractFactor) noexcept;

    /**
     * @brief 获取阶段标识。
     *
     * @return 阶段标识。
     */
    TimeRange timeRange() const noexcept;

    /**
     * @brief 设置阶段标识。
     *
     * @param timeRange 阶段标识。
     */
    void setTimeRange(TimeRange timeRange) noexcept;

    /**
     * @brief 获取品种保证金标准。
     *
     * @return 品种保证金标准，未提供时为 NaN。
     */
    double marginRate() const noexcept;

    /**
     * @brief 设置品种保证金标准。
     *
     * @param marginRate 品种保证金标准。
     */
    void setMarginRate(double marginRate) noexcept;

    /**
     * @brief 获取期货合约内部对锁仓费率折扣比例。
     *
     * @return 期货合约内部对锁仓费率折扣比例，未提供时为 NaN。
     */
    double lockRate() const noexcept;

    /**
     * @brief 设置期货合约内部对锁仓费率折扣比例。
     *
     * @param lockRate 期货合约内部对锁仓费率折扣比例。
     */
    void setLockRate(double lockRate) noexcept;

    /**
     * @brief 获取提高保证金标准。
     *
     * @return 提高保证金标准，未提供时为 NaN。
     */
    double addOnRate() const noexcept;

    /**
     * @brief 设置提高保证金标准。
     *
     * @param addOnRate 提高保证金标准。
     */
    void setAddOnRate(double addOnRate) noexcept;

    /**
     * @brief 获取昨结算价。
     *
     * @return 昨结算价，未提供时为 NaN。
     */
    double previousSettlementPrice() const noexcept;

    /**
     * @brief 设置昨结算价。
     *
     * @param previousSettlementPrice 昨结算价。
     */
    void setPreviousSettlementPrice(double previousSettlementPrice) noexcept;

    /**
     * @brief 获取期货合约内部对锁仓附加费率折扣比例。
     *
     * @return 期货合约内部对锁仓附加费率折扣比例，未提供时为 NaN。
     */
    double additionalLockRate() const noexcept;

    /**
     * @brief 设置期货合约内部对锁仓附加费率折扣比例。
     *
     * @param additionalLockRate 期货合约内部对锁仓附加费率折扣比例。
     */
    void setAdditionalLockRate(double additionalLockRate) noexcept;

    /**
     * @brief 获取期权冲抵价格。
     *
     * @return 期权冲抵价格，未提供时为 NaN。
     */
    double optionOffsetPrice() const noexcept;

    /**
     * @brief 设置期权冲抵价格。
     *
     * @param optionOffsetPrice 期权冲抵价格。
     */
    void setOptionOffsetPrice(double optionOffsetPrice) noexcept;

    /**
     * @brief 获取Delta值。
     *
     * @return Delta值，未提供时为 NaN。
     */
    double delta() const noexcept;

    /**
     * @brief 设置Delta值。
     *
     * @param delta Delta值。
     */
    void setDelta(double delta) noexcept;

    /**
     * @brief 获取卖方期权风险转换最低值。
     *
     * @return 卖方期权风险转换最低值，未提供时为 NaN。
     */
    double minimumSellerDelta() const noexcept;

    /**
     * @brief 设置卖方期权风险转换最低值。
     *
     * @param minimumSellerDelta 卖方期权风险转换最低值。
     */
    void setMinimumSellerDelta(double minimumSellerDelta) noexcept;

    /**
     * @brief 获取品种内合约间对锁仓费率折扣比例。
     *
     * @return 品种内合约间对锁仓费率折扣比例，未提供时为 NaN。
     */
    double intraRate() const noexcept;

    /**
     * @brief 设置品种内合约间对锁仓费率折扣比例。
     *
     * @param intraRate 品种内合约间对锁仓费率折扣比例。
     */
    void setIntraRate(double intraRate) noexcept;

    /**
     * @brief 获取品种内合约间对锁仓附加费率折扣比例。
     *
     * @return 品种内合约间对锁仓附加费率折扣比例，未提供时为 NaN。
     */
    double additionalIntraRate() const noexcept;

    /**
     * @brief 设置品种内合约间对锁仓附加费率折扣比例。
     *
     * @param additionalIntraRate 品种内合约间对锁仓附加费率折扣比例。
     */
    void setAdditionalIntraRate(double additionalIntraRate) noexcept;

    /**
     * @brief 获取价差优先级编号。
     *
     * @return 价差优先级编号，未提供时为 -1。
     */
    int spreadId() const noexcept;

    /**
     * @brief 设置价差优先级编号。
     *
     * @param spreadId 价差优先级编号。
     */
    void setSpreadId(int spreadId) noexcept;

    /**
     * @brief 获取品种间对锁仓费率折扣比例。
     *
     * @return 品种间对锁仓费率折扣比例，未提供时为 NaN。
     */
    double interRate() const noexcept;

    /**
     * @brief 设置品种间对锁仓费率折扣比例。
     *
     * @param interRate 品种间对锁仓费率折扣比例。
     */
    void setInterRate(double interRate) noexcept;

    /**
     * @brief 获取第一腿产品族代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& firstProductFamilyCode() const noexcept;

    /**
     * @brief 复制第一腿产品族代码。
     *
     * @param firstProductFamilyCode 第一腿产品族代码。
     */
    void setFirstProductFamilyCode(const std::string& firstProductFamilyCode);

    /**
     * @brief 获取第二腿产品族代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& secondProductFamilyCode() const noexcept;

    /**
     * @brief 复制第二腿产品族代码。
     *
     * @param secondProductFamilyCode 第二腿产品族代码。
     */
    void setSecondProductFamilyCode(const std::string& secondProductFamilyCode);

    /**
     * @brief 获取品种间对锁仓附加费率折扣比例。
     *
     * @return 品种间对锁仓附加费率折扣比例，未提供时为 NaN。
     */
    double additionalInterRate() const noexcept;

    /**
     * @brief 设置品种间对锁仓附加费率折扣比例。
     *
     * @param additionalInterRate 品种间对锁仓附加费率折扣比例。
     */
    void setAdditionalInterRate(double additionalInterRate) noexcept;

    /**
     * @brief 按参数类别检查主键及数值，拒绝其他类别的残留字段。
     *
     * @return 必需字段完整且已填数据符合约束时为真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 检查所有字段是否均为初始值。
     *
     * @return 记录为空时为真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除记录及其持有的业务数据。
     */
    void clear();

private:
    Kind m_kind; ///< 参数类别。
    AsterDate m_tradingDate; ///< 交易日。
    std::string m_exchangeCode; ///< 交易所代码。
    std::string m_nativeInstrumentCode; ///< 柜台原生合约代码。
    std::string m_productFamilyCode; ///< 产品族代码。
    int m_contractFactor; ///< 合约因子。
    TimeRange m_timeRange; ///< 阶段标识。
    double m_marginRate; ///< 品种保证金标准。
    double m_lockRate; ///< 期货合约内部对锁仓费率折扣比例。
    double m_addOnRate; ///< 提高保证金标准。
    double m_previousSettlementPrice; ///< 昨结算价。
    double m_additionalLockRate; ///< 期货合约内部对锁仓附加费率折扣比例。
    double m_optionOffsetPrice; ///< 期权冲抵价格。
    double m_delta; ///< Delta值。
    double m_minimumSellerDelta; ///< 卖方期权风险转换最低值。
    double m_intraRate; ///< 品种内合约间对锁仓费率折扣比例。
    double m_additionalIntraRate; ///< 品种内合约间对锁仓附加费率折扣比例。
    int m_spreadId; ///< 价差优先级编号。
    double m_interRate; ///< 品种间对锁仓费率折扣比例。
    std::string m_firstProductFamilyCode; ///< 第一腿产品族代码。
    std::string m_secondProductFamilyCode; ///< 第二腿产品族代码。
    double m_additionalInterRate; ///< 品种间对锁仓附加费率折扣比例。
};
