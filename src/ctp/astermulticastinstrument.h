#pragma once

#include <string>

/**
 * @brief 一条组播主题下的合约映射，保留柜台原生编码及该主题返回的计价参数。
 */
class AsterMulticastInstrument
{
public:
    /**
     * @brief 复制主题和合约标识，计价参数初始缺失。
     *
     * @param topicId 组播主题号。
     * @param instrumentNo 主题内的合约编号。
     * @param nativeCode 原生合约编码。
     */
    AsterMulticastInstrument(int topicId, int instrumentNo, const std::string& nativeCode);

public:
    /**
     * @brief 读取组播主题号。
     *
     * @return 保存的组播主题号。
     */
    int topicId() const noexcept;

    /**
     * @brief 读取主题内的合约编号。
     *
     * @return 保存的主题内的合约编号。
     */
    int instrumentNo() const noexcept;

    /**
     * @brief 读取原生合约编码。
     *
     * @return 对象持有的只读引用，内容随对象更新，销毁后失效。
     */
    const std::string& nativeCode() const noexcept;

    /**
     * @brief 读取基准价。
     *
     * @return 保存的基准价，缺失时为NaN。
     */
    double codePrice() const noexcept;

    /**
     * @brief 保存基准价。
     *
     * @param codePrice 基准价，缺失时传入NaN。
     */
    void setCodePrice(double codePrice) noexcept;

    /**
     * @brief 读取合约数量乘数。
     *
     * @return 保存的合约数量乘数，缺失时为-1。
     */
    int volumeMultiple() const noexcept;

    /**
     * @brief 保存合约数量乘数。
     *
     * @param volumeMultiple 合约数量乘数，缺失时传入-1。
     */
    void setVolumeMultiple(int volumeMultiple) noexcept;

    /**
     * @brief 读取最小变动价位。
     *
     * @return 保存的最小变动价位，缺失时为NaN。
     */
    double priceTick() const noexcept;

    /**
     * @brief 保存最小变动价位。
     *
     * @param priceTick 最小变动价位，缺失时传入NaN。
     */
    void setPriceTick(double priceTick) noexcept;

private:
    int m_topicId; ///< 组播主题号
    int m_instrumentNo; ///< 主题内的合约编号
    std::string m_nativeCode; ///< 原生合约编码
    double m_codePrice; ///< 基准价
    int m_volumeMultiple; ///< 合约数量乘数
    double m_priceTick; ///< 最小变动价位
};
