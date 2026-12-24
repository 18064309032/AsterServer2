#pragma once

#include <string>

/**
 * @brief CTP 组播合约查询返回的一条记录，独立于 SDK 回调缓冲区。
 */
class AsterMulticastInstrument
{
public:
    /**
     * @brief 创建空记录，合约编码为空，数值字段为零。
     */
    AsterMulticastInstrument();

public:
    /**
     * @brief 获取原生合约编码。
     *
     * @return 本对象持有的只读字符串引用，空记录返回空字符串。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 保存柜台返回的原生合约编码。
     *
     * @param instrumentCode 原生合约编码。
     */
    void setInstrumentCode(const std::string& instrumentCode);

    /**
     * @brief 获取组播主题编号。
     *
     * @return 组播主题编号。
     */
    int topicId() const noexcept;

    /**
     * @brief 保存柜台返回的组播主题编号。
     *
     * @param topicId 组播主题编号。
     */
    void setTopicId(int topicId) noexcept;

    /**
     * @brief 获取主题内的合约编号。
     *
     * @return 主题内的合约编号。
     */
    int instrumentNo() const noexcept;

    /**
     * @brief 保存柜台返回的主题内的合约编号。
     *
     * @param instrumentNo 主题内的合约编号。
     */
    void setInstrumentNo(int instrumentNo) noexcept;

    /**
     * @brief 获取基准价。
     *
     * @return 基准价。
     */
    double codePrice() const noexcept;

    /**
     * @brief 保存柜台返回的基准价。
     *
     * @param codePrice 基准价。
     */
    void setCodePrice(double codePrice) noexcept;

    /**
     * @brief 获取合约乘数。
     *
     * @return 合约乘数。
     */
    int volumeMultiple() const noexcept;

    /**
     * @brief 保存柜台返回的合约乘数。
     *
     * @param volumeMultiple 合约乘数。
     */
    void setVolumeMultiple(int volumeMultiple) noexcept;

    /**
     * @brief 获取最小变动价位。
     *
     * @return 最小变动价位。
     */
    double priceTick() const noexcept;

    /**
     * @brief 保存柜台返回的最小变动价位。
     *
     * @param priceTick 最小变动价位。
     */
    void setPriceTick(double priceTick) noexcept;

private:
    std::string m_instrumentCode; ///< 原生合约编码。
    int m_topicId; ///< 组播主题编号。
    int m_instrumentNo; ///< 主题内的合约编号。
    double m_codePrice; ///< 基准价。
    int m_volumeMultiple; ///< 合约乘数。
    double m_priceTick; ///< 最小变动价位。
};
