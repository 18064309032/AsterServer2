#pragma once

#include <string>

#include "asterdate.h"

/**
 * @brief RULE 合约、品种内及跨品种参数。
 */
class AsterRuleParameter
{
public:
    enum class Kind
    {
        Unknown, ///< 未指定。
        Instrument, ///< 合约。
        Intra, ///< 品种内。
        Inter ///< 跨品种。
    };

    enum class InstrumentClass
    {
        Unknown, ///< 未指定。
        Usual, ///< 一般月份。
        Delivery, ///< 临近交割。
        NonCombination ///< 非组合合约。
    };

public:
    /**
     * @brief 创建空记录。
     */
    AsterRuleParameter();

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
     * @brief 获取合约类别。
     *
     * @return 合约类别。
     */
    InstrumentClass instrumentClass() const noexcept;

    /**
     * @brief 设置合约类别。
     *
     * @param instrumentClass 合约类别。
     */
    void setInstrumentClass(InstrumentClass instrumentClass) noexcept;

    /**
     * @brief 获取模型标准合约代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& standardInstrumentCode() const noexcept;

    /**
     * @brief 复制模型标准合约代码。
     *
     * @param standardInstrumentCode 模型标准合约代码。
     */
    void setStandardInstrumentCode(const std::string& standardInstrumentCode);

    /**
     * @brief 获取投机买折算系数。
     *
     * @return 投机买折算系数，未提供时为 NaN。
     */
    double buySpeculationRatio() const noexcept;

    /**
     * @brief 设置投机买折算系数。
     *
     * @param buySpeculationRatio 投机买折算系数。
     */
    void setBuySpeculationRatio(double buySpeculationRatio) noexcept;

    /**
     * @brief 获取投机卖折算系数。
     *
     * @return 投机卖折算系数，未提供时为 NaN。
     */
    double sellSpeculationRatio() const noexcept;

    /**
     * @brief 设置投机卖折算系数。
     *
     * @param sellSpeculationRatio 投机卖折算系数。
     */
    void setSellSpeculationRatio(double sellSpeculationRatio) noexcept;

    /**
     * @brief 获取套保买折算系数。
     *
     * @return 套保买折算系数，未提供时为 NaN。
     */
    double buyHedgeRatio() const noexcept;

    /**
     * @brief 设置套保买折算系数。
     *
     * @param buyHedgeRatio 套保买折算系数。
     */
    void setBuyHedgeRatio(double buyHedgeRatio) noexcept;

    /**
     * @brief 获取套保卖折算系数。
     *
     * @return 套保卖折算系数，未提供时为 NaN。
     */
    double sellHedgeRatio() const noexcept;

    /**
     * @brief 设置套保卖折算系数。
     *
     * @param sellHedgeRatio 套保卖折算系数。
     */
    void setSellHedgeRatio(double sellHedgeRatio) noexcept;

    /**
     * @brief 获取买附加风险保证金。
     *
     * @return 买附加风险保证金，未提供时为 NaN。
     */
    double buyAddOnMargin() const noexcept;

    /**
     * @brief 设置买附加风险保证金。
     *
     * @param buyAddOnMargin 买附加风险保证金。
     */
    void setBuyAddOnMargin(double buyAddOnMargin) noexcept;

    /**
     * @brief 获取卖附加风险保证金。
     *
     * @return 卖附加风险保证金，未提供时为 NaN。
     */
    double sellAddOnMargin() const noexcept;

    /**
     * @brief 设置卖附加风险保证金。
     *
     * @param sellAddOnMargin 卖附加风险保证金。
     */
    void setSellAddOnMargin(double sellAddOnMargin) noexcept;

    /**
     * @brief 获取商品群标识。
     *
     * @return 商品群标识，未提供时为 -1。
     */
    int commodityGroupId() const noexcept;

    /**
     * @brief 设置商品群标识。
     *
     * @param commodityGroupId 商品群标识。
     */
    void setCommodityGroupId(int commodityGroupId) noexcept;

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
     * @brief 获取标准合约保证金。
     *
     * @return 标准合约保证金，未提供时为 NaN。
     */
    double standardInstrumentMargin() const noexcept;

    /**
     * @brief 设置标准合约保证金。
     *
     * @param standardInstrumentMargin 标准合约保证金。
     */
    void setStandardInstrumentMargin(double standardInstrumentMargin) noexcept;

    /**
     * @brief 获取一般月份合约组合保证金系数。
     *
     * @return 一般月份合约组合保证金系数，未提供时为 NaN。
     */
    double usualIntraRate() const noexcept;

    /**
     * @brief 设置一般月份合约组合保证金系数。
     *
     * @param usualIntraRate 一般月份合约组合保证金系数。
     */
    void setUsualIntraRate(double usualIntraRate) noexcept;

    /**
     * @brief 获取临近交割合约组合保证金系数。
     *
     * @return 临近交割合约组合保证金系数，未提供时为 NaN。
     */
    double deliveryIntraRate() const noexcept;

    /**
     * @brief 设置临近交割合约组合保证金系数。
     *
     * @param deliveryIntraRate 临近交割合约组合保证金系数。
     */
    void setDeliveryIntraRate(double deliveryIntraRate) noexcept;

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
     * @brief 获取腿1比例系数。
     *
     * @return 腿1比例系数。
     */
    int firstLegFactor() const noexcept;

    /**
     * @brief 设置腿1比例系数。
     *
     * @param firstLegFactor 腿1比例系数。
     */
    void setFirstLegFactor(int firstLegFactor) noexcept;

    /**
     * @brief 获取腿2比例系数。
     *
     * @return 腿2比例系数。
     */
    int secondLegFactor() const noexcept;

    /**
     * @brief 设置腿2比例系数。
     *
     * @param secondLegFactor 腿2比例系数。
     */
    void setSecondLegFactor(int secondLegFactor) noexcept;

    /**
     * @brief 获取商品群名称。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& commodityGroupName() const noexcept;

    /**
     * @brief 复制商品群名称。
     *
     * @param commodityGroupName 商品群名称。
     */
    void setCommodityGroupName(const std::string& commodityGroupName);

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
    InstrumentClass m_instrumentClass; ///< 合约类别。
    std::string m_standardInstrumentCode; ///< 模型标准合约代码。
    double m_buySpeculationRatio; ///< 投机买折算系数。
    double m_sellSpeculationRatio; ///< 投机卖折算系数。
    double m_buyHedgeRatio; ///< 套保买折算系数。
    double m_sellHedgeRatio; ///< 套保卖折算系数。
    double m_buyAddOnMargin; ///< 买附加风险保证金。
    double m_sellAddOnMargin; ///< 卖附加风险保证金。
    int m_commodityGroupId; ///< 商品群标识。
    std::string m_productFamilyCode; ///< 产品族代码。
    double m_standardInstrumentMargin; ///< 标准合约保证金。
    double m_usualIntraRate; ///< 一般月份合约组合保证金系数。
    double m_deliveryIntraRate; ///< 临近交割合约组合保证金系数。
    int m_spreadId; ///< 价差优先级编号。
    double m_interRate; ///< 品种间对锁仓费率折扣比例。
    std::string m_firstProductFamilyCode; ///< 第一腿产品族代码。
    std::string m_secondProductFamilyCode; ///< 第二腿产品族代码。
    int m_firstLegFactor; ///< 腿1比例系数。
    int m_secondLegFactor; ///< 腿2比例系数。
    std::string m_commodityGroupName; ///< 商品群名称。
};
