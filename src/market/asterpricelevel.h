#pragma once

class AsterPriceLevel
{
public:
    /**
     * @brief 创建未设置价格和数量的无效档位，价格为 NaN，数量为 -1。
     */
    AsterPriceLevel();

    /**
     * @brief 保存价格和数量，不自动校正输入，有效性通过 isValid() 判断。
     *
     * @param price 档位价格，允许零价和负价。
     * @param volume 挂单数量，零表示有效的零数量。
     */
    AsterPriceLevel(double price, int volume);

public:
    /**
     * @brief 根据当前价格和数量判断整档报价是否有效。
     *
     * @return 价格为有限数且数量不小于零时返回 true，否则返回 false。
     */
    bool isValid() const noexcept;

    /**
     * @brief 读取当前价格，不替换缺失值或无效值。
     *
     * @return 保存的价格，未设置时为 NaN。
     */
    double price() const noexcept;

    /**
     * @brief 读取当前挂单数量，不替换缺失值或无效值。
     *
     * @return 保存的数量，未设置时为 -1。
     */
    int volume() const noexcept;

    /**
     * @brief 设置价格，不修改数量；调用后通过 isValid() 判断整档有效性。
     *
     * @param price 档位价格，原样保存。
     */
    void setPrice(double price) noexcept;

    /**
     * @brief 设置数量，不修改价格；调用后通过 isValid() 判断整档有效性。
     *
     * @param volume 挂单数量，原样保存。
     */
    void setVolume(int volume) noexcept;

private:
    double m_price; ///< 价格，默认 NaN 表示未设置
    int m_volume;  ///< 挂单数量，默认 -1 表示未设置
};
