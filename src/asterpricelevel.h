#pragma once

/**
 * @brief 一档盘口的委托价格和数量，买卖方向及档位序号由行情对象决定。
 */
class AsterPriceLevel
{
public:
    /**
     * @brief 创建价格为 NaN、数量为零的空档位。
     */
    AsterPriceLevel() noexcept;

    /**
     * @brief 原样保存价格和数量，允许通过 isValid() 检查输入。
     *
     * @param price 委托价格，NaN 表示价格缺失。
     * @param volume 委托数量，单位为手。
     */
    AsterPriceLevel(double price, int volume) noexcept;

public:
    /**
     * @brief 检查档位的价格和数量。
     *
     * @return 价格有限且为正、数量为正时返回真。
     */
    bool isValid() const noexcept;

    /**
     * @brief 判断是否为空档位。
     *
     * @return 仅价格为 NaN 且数量为零时返回真。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 获取委托价格。
     *
     * @return 原始价格，缺失时为 NaN。
     */
    double price() const noexcept;

    /**
     * @brief 获取委托数量。
     *
     * @return 原始手数，默认值为零。
     */
    int volume() const noexcept;

    /**
     * @brief 恢复默认空档位。
     */
    void clear() noexcept;

    /**
     * @brief 精确比较价格和数量，两个缺失价格视为相同。
     *
     * @param other 待比较的档位。
     *
     * @return 价格和数量均相同时返回真。
     */
    bool operator==(const AsterPriceLevel& other) const noexcept;

private:
    double m_price; ///< 委托价格
    int m_volume;   ///< 委托手数
};
