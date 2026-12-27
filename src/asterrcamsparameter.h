#pragma once

#include <string>

#include "asterdate.h"
#include "astertypedef.h"

/**
 * @brief RCAMS 产品、组合产品、跨品种及空头期权调整参数。
 */
class AsterRcamsParameter
{
public:
    enum class Kind
    {
        Unknown, ///< 未指定。
        Instrument, ///< 同合约。
        Intra, ///< 品种内。
        Inter, ///< 跨品种。
        ShortOptionAdjustment ///< 空头期权调整。
    };

public:
    /**
     * @brief 创建空记录。
     */
    AsterRcamsParameter();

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
     * @brief 获取产品代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& productCode() const noexcept;

    /**
     * @brief 复制产品代码。
     *
     * @param productCode 产品代码。
     */
    void setProductCode(const std::string& productCode);

    /**
     * @brief 获取对冲比率。
     *
     * @return 对冲比率，未提供时为 NaN。
     */
    double hedgeRate() const noexcept;

    /**
     * @brief 设置对冲比率。
     *
     * @param hedgeRate 对冲比率。
     */
    void setHedgeRate(double hedgeRate) noexcept;

    /**
     * @brief 获取产品组合代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& combinationProductCode() const noexcept;

    /**
     * @brief 复制产品组合代码。
     *
     * @param combinationProductCode 产品组合代码。
     */
    void setCombinationProductCode(const std::string& combinationProductCode);

    /**
     * @brief 获取商品群代码。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& productGroupId() const noexcept;

    /**
     * @brief 复制商品群代码。
     *
     * @param productGroupId 商品群代码。
     */
    void setProductGroupId(const std::string& productGroupId);

    /**
     * @brief 获取优先级。
     *
     * @return 优先级，未提供时为 -1。
     */
    int priority() const noexcept;

    /**
     * @brief 设置优先级。
     *
     * @param priority 优先级。
     */
    void setPriority(int priority) noexcept;

    /**
     * @brief 获取折抵率。
     *
     * @return 折抵率，未提供时为 NaN。
     */
    double creditRate() const noexcept;

    /**
     * @brief 设置折抵率。
     *
     * @param creditRate 折抵率。
     */
    void setCreditRate(double creditRate) noexcept;

    /**
     * @brief 获取产品组合代码1。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& firstCombinationProductCode() const noexcept;

    /**
     * @brief 复制产品组合代码1。
     *
     * @param firstCombinationProductCode 产品组合代码1。
     */
    void setFirstCombinationProductCode(const std::string& firstCombinationProductCode);

    /**
     * @brief 获取产品组合代码2。
     *
     * @return 由当前对象持有的只读引用，对象销毁后失效。
     */
    const std::string& secondCombinationProductCode() const noexcept;

    /**
     * @brief 复制产品组合代码2。
     *
     * @param secondCombinationProductCode 产品组合代码2。
     */
    void setSecondCombinationProductCode(const std::string& secondCombinationProductCode);

    /**
     * @brief 获取投保标志。
     *
     * @return 投保标志。
     */
    Aster::HedgeFlag hedgeFlag() const noexcept;

    /**
     * @brief 设置投保标志。
     *
     * @param hedgeFlag 投保标志。
     */
    void setHedgeFlag(Aster::HedgeFlag hedgeFlag) noexcept;

    /**
     * @brief 获取空头期权风险调整标准。
     *
     * @return 空头期权风险调整标准，未提供时为 NaN。
     */
    double adjustment() const noexcept;

    /**
     * @brief 设置空头期权风险调整标准。
     *
     * @param adjustment 空头期权风险调整标准。
     */
    void setAdjustment(double adjustment) noexcept;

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
    std::string m_productCode; ///< 产品代码。
    double m_hedgeRate; ///< 对冲比率。
    std::string m_combinationProductCode; ///< 产品组合代码。
    std::string m_productGroupId; ///< 商品群代码。
    int m_priority; ///< 优先级。
    double m_creditRate; ///< 折抵率。
    std::string m_firstCombinationProductCode; ///< 产品组合代码1。
    std::string m_secondCombinationProductCode; ///< 产品组合代码2。
    Aster::HedgeFlag m_hedgeFlag; ///< 投保标志。
    double m_adjustment; ///< 空头期权风险调整标准。
};
