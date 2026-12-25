#pragma once

#include "asterctpaddress.h"

/**
 * @brief 前置连接信息。
 */
class AsterFrontInfo
{
public:
    /**
     * @brief 创建默认对象。
     */
    AsterFrontInfo();

    /**
     * @brief 设置主要字段，未提供的字段保持默认值，提交前检查 isValid。
     *
     * @param address 前置地址。
     * @param queryFrequency 查询频率。
     * @param ftdPackageFrequency FTD频率。
     */
    AsterFrontInfo(const AsterCtpAddress& address, int queryFrequency, int ftdPackageFrequency);

public:
    /**
     * @brief 读取前置地址。
     *
     * @return 当前对象持有的只读引用。
     */
    const AsterCtpAddress& address() const noexcept;

    /**
     * @brief 设置前置地址。
     *
     * @param address 前置地址。
     */
    void setAddress(const AsterCtpAddress& address);

    /**
     * @brief 读取查询频率。
     *
     * @return 当前字段值。
     */
    int queryFrequency() const noexcept;

    /**
     * @brief 设置查询频率。
     *
     * @param queryFrequency 查询频率。
     */
    void setQueryFrequency(int queryFrequency) noexcept;

    /**
     * @brief 读取FTD频率。
     *
     * @return 当前字段值。
     */
    int ftdPackageFrequency() const noexcept;

    /**
     * @brief 设置FTD频率。
     *
     * @param ftdPackageFrequency FTD频率。
     */
    void setFtdPackageFrequency(int ftdPackageFrequency) noexcept;

    /**
     * @brief 检查字段、枚举及跨字段约束。不判断柜台权限或交易准入。
     *
     * @return 本地格式和业务约束均满足时返回 true。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断所有字段是否仍取默认值。
     *
     * @return 全部字段与默认构造一致时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除本次数据并恢复默认状态。
     */
    void clear();

private:
    AsterCtpAddress m_address; ///< 前置地址。
    int m_queryFrequency; ///< 查询频率。
    int m_ftdPackageFrequency; ///< FTD频率。
};
