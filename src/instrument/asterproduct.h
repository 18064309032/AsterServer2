#pragma once

#include <string>

/**
 * @brief 品种资料，对应 products 表，以编码关联交易所，不负责数据库访问。
 */
class AsterProduct
{
public:
    /**
     * @brief 复制品种身份，其他字符串初始为空，整数初始为 -1，浮点数初始为 NaN。
     *
     * @param exchangeCode 所属交易所编码，由入口校验。
     * @param code 自定义品种编码，保留大小写，由入口校验。
     */
    AsterProduct(const std::string& exchangeCode, const std::string& code);

public:
    /**
     * @brief 读取交易所编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义品种编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& code() const noexcept;

    /**
     * @brief 读取CTP 提供的交易所品种编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& exchangeSymbol() const noexcept;

    /**
     * @brief 读取品种名称。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& name() const noexcept;

    /**
     * @brief 读取产品类别，保存 CTP 单字符代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& type() const noexcept;

    /**
     * @brief 读取业务分类。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& category() const noexcept;

    /**
     * @brief 读取合约乘数。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int multiplier() const noexcept;

    /**
     * @brief 读取最小变动价位。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double priceTick() const noexcept;

    /**
     * @brief 读取交易单位。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& unit() const noexcept;

    /**
     * @brief 读取报价单位。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& quoteUnit() const noexcept;

    /**
     * @brief 读取交易币种编码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 读取市价单最小数量。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int minMarketVolume() const noexcept;

    /**
     * @brief 读取市价单最大数量。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int maxMarketVolume() const noexcept;

    /**
     * @brief 读取限价单最小数量。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int minLimitVolume() const noexcept;

    /**
     * @brief 读取限价单最大数量。
     *
     * @return 保存的整数，-1 表示缺失。
     */
    int maxLimitVolume() const noexcept;

    /**
     * @brief 读取持仓类型代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& positionType() const noexcept;

    /**
     * @brief 读取今昨仓区分方式代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& positionDateType() const noexcept;

    /**
     * @brief 读取平仓处理方式代码。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& closeType() const noexcept;

    /**
     * @brief 读取品种简介或备注。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& description() const noexcept;

    /**
     * @brief 读取主要产地或产区。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& origin() const noexcept;

    /**
     * @brief 读取主要用途及下游消费领域。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& uses() const noexcept;

    /**
     * @brief 读取生产、消费的季节性特点。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& seasonality() const noexcept;

    /**
     * @brief 读取交割单位。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& deliveryUnit() const noexcept;

    /**
     * @brief 读取可交割商品质量标准。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& deliveryStandard() const noexcept;

    /**
     * @brief 读取交割方式。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& deliveryMethod() const noexcept;

    /**
     * @brief 保存CTP 提供的交易所品种编码，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param exchangeSymbol 对应文本，可选文本为空时表示缺失。
     */
    void setExchangeSymbol(const std::string& exchangeSymbol);

    /**
     * @brief 保存品种名称，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param name 对应文本，可选文本为空时表示缺失。
     */
    void setName(const std::string& name);

    /**
     * @brief 保存产品类别，保存 CTP 单字符代码，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param type 对应文本，可选文本为空时表示缺失。
     */
    void setType(const std::string& type);

    /**
     * @brief 保存业务分类，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param category 对应文本，可选文本为空时表示缺失。
     */
    void setCategory(const std::string& category);

    /**
     * @brief 保存合约乘数，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param multiplier 对应整数，-1 表示缺失。
     */
    void setMultiplier(int multiplier) noexcept;

    /**
     * @brief 保存最小变动价位，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param priceTick 对应数值，NaN 表示缺失。
     */
    void setPriceTick(double priceTick) noexcept;

    /**
     * @brief 保存交易单位，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param unit 对应文本，可选文本为空时表示缺失。
     */
    void setUnit(const std::string& unit);

    /**
     * @brief 保存报价单位，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param quoteUnit 对应文本，可选文本为空时表示缺失。
     */
    void setQuoteUnit(const std::string& quoteUnit);

    /**
     * @brief 保存交易币种编码，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param currency 对应文本，可选文本为空时表示缺失。
     */
    void setCurrency(const std::string& currency);

    /**
     * @brief 保存市价单最小数量，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param volume 对应整数，-1 表示缺失。
     */
    void setMinMarketVolume(int volume) noexcept;

    /**
     * @brief 保存市价单最大数量，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param volume 对应整数，-1 表示缺失。
     */
    void setMaxMarketVolume(int volume) noexcept;

    /**
     * @brief 保存限价单最小数量，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param volume 对应整数，-1 表示缺失。
     */
    void setMinLimitVolume(int volume) noexcept;

    /**
     * @brief 保存限价单最大数量，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param volume 对应整数，-1 表示缺失。
     */
    void setMaxLimitVolume(int volume) noexcept;

    /**
     * @brief 保存持仓类型代码，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param positionType 对应文本，可选文本为空时表示缺失。
     */
    void setPositionType(const std::string& positionType);

    /**
     * @brief 保存今昨仓区分方式代码，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param positionDateType 对应文本，可选文本为空时表示缺失。
     */
    void setPositionDateType(const std::string& positionDateType);

    /**
     * @brief 保存平仓处理方式代码，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param closeType 对应文本，可选文本为空时表示缺失。
     */
    void setCloseType(const std::string& closeType);

    /**
     * @brief 保存品种简介或备注，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param description 对应文本，可选文本为空时表示缺失。
     */
    void setDescription(const std::string& description);

    /**
     * @brief 保存主要产地或产区，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param origin 对应文本，可选文本为空时表示缺失。
     */
    void setOrigin(const std::string& origin);

    /**
     * @brief 保存主要用途及下游消费领域，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param uses 对应文本，可选文本为空时表示缺失。
     */
    void setUses(const std::string& uses);

    /**
     * @brief 保存生产、消费的季节性特点，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param seasonality 对应文本，可选文本为空时表示缺失。
     */
    void setSeasonality(const std::string& seasonality);

    /**
     * @brief 保存交割单位，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param deliveryUnit 对应文本，可选文本为空时表示缺失。
     */
    void setDeliveryUnit(const std::string& deliveryUnit);

    /**
     * @brief 保存可交割商品质量标准，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param deliveryStandard 对应文本，可选文本为空时表示缺失。
     */
    void setDeliveryStandard(const std::string& deliveryStandard);

    /**
     * @brief 保存交割方式，不自动校正输入，入口负责格式及业务约束校验。
     *
     * @param deliveryMethod 对应文本，可选文本为空时表示缺失。
     */
    void setDeliveryMethod(const std::string& deliveryMethod);

private:
    std::string m_exchangeCode; ///< 交易所编码
    std::string m_code; ///< 自定义品种编码
    std::string m_exchangeSymbol; ///< CTP 提供的交易所品种编码
    std::string m_name; ///< 品种名称
    std::string m_type; ///< 产品类别，保存 CTP 单字符代码
    std::string m_category; ///< 业务分类
    int m_multiplier; ///< 合约乘数，默认 -1 表示缺失
    double m_priceTick; ///< 最小变动价位，默认 NaN 表示缺失
    std::string m_unit; ///< 交易单位
    std::string m_quoteUnit; ///< 报价单位
    std::string m_currency; ///< 交易币种编码
    int m_minMarketVolume; ///< 市价单最小数量，默认 -1 表示缺失
    int m_maxMarketVolume; ///< 市价单最大数量，默认 -1 表示缺失
    int m_minLimitVolume; ///< 限价单最小数量，默认 -1 表示缺失
    int m_maxLimitVolume; ///< 限价单最大数量，默认 -1 表示缺失
    std::string m_positionType; ///< 持仓类型代码
    std::string m_positionDateType; ///< 今昨仓区分方式代码
    std::string m_closeType; ///< 平仓处理方式代码
    std::string m_description; ///< 品种简介或备注
    std::string m_origin; ///< 主要产地或产区
    std::string m_uses; ///< 主要用途及下游消费领域
    std::string m_seasonality; ///< 生产、消费的季节性特点
    std::string m_deliveryUnit; ///< 交割单位
    std::string m_deliveryStandard; ///< 可交割商品质量标准
    std::string m_deliveryMethod; ///< 交割方式
};
