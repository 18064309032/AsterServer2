#pragma once

#include <array>

#include "asterpricelevel.h"

/**
 * @brief 五档盘口快照，允许部分档位无效。
 */
class AsterOrderBook
{
public:
    /**
     * @brief 创建买卖各五档均无效的盘口。
     */
    AsterOrderBook();

    /**
     * @brief 复制完整买卖盘口，不校正档位数据。
     *
     * @param bids 买一至买五，数组下标为 0～4。
     * @param asks 卖一至卖五，数组下标为 0～4。
     */
    AsterOrderBook(const std::array<AsterPriceLevel, 5>& bids, const std::array<AsterPriceLevel, 5>& asks);

public:
    /**
     * @brief 读取全部买盘档位，数组下标为 0～4。
     *
     * @return 内部数组的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const std::array<AsterPriceLevel, 5>& bids() const noexcept;

    /**
     * @brief 读取全部卖盘档位，数组下标为 0～4。
     *
     * @return 内部数组的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const std::array<AsterPriceLevel, 5>& asks() const noexcept;

    /**
     * @brief 读取买1档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& bid1() const noexcept;

    /**
     * @brief 读取买2档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& bid2() const noexcept;

    /**
     * @brief 读取买3档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& bid3() const noexcept;

    /**
     * @brief 读取买4档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& bid4() const noexcept;

    /**
     * @brief 读取买5档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& bid5() const noexcept;

    /**
     * @brief 读取卖1档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& ask1() const noexcept;

    /**
     * @brief 读取卖2档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& ask2() const noexcept;

    /**
     * @brief 读取卖3档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& ask3() const noexcept;

    /**
     * @brief 读取卖4档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& ask4() const noexcept;

    /**
     * @brief 读取卖5档，档位有效性由 AsterPriceLevel::isValid() 判断。
     *
     * @return 内部档位的只读引用，有效期至对象销毁；后续设置会改变对应内容。
     */
    const AsterPriceLevel& ask5() const noexcept;

    /**
     * @brief 复制全部买盘档位，保留输入的无效档位。
     *
     * @param bids 买一至买五，数组下标为 0～4。
     */
    void setBids(const std::array<AsterPriceLevel, 5>& bids) noexcept;

    /**
     * @brief 复制全部卖盘档位，保留输入的无效档位。
     *
     * @param asks 卖一至卖五，数组下标为 0～4。
     */
    void setAsks(const std::array<AsterPriceLevel, 5>& asks) noexcept;

    /**
     * @brief 复制指定买盘档位；档位越界时抛出 std::out_of_range，盘口不变。
     *
     * @param level 档位编号，范围为 1～5。
     * @param priceLevel 要复制的档位，允许无效。
     */
    void setBid(int level, const AsterPriceLevel& priceLevel);

    /**
     * @brief 复制指定卖盘档位；档位越界时抛出 std::out_of_range，盘口不变。
     *
     * @param level 档位编号，范围为 1～5。
     * @param priceLevel 要复制的档位，允许无效。
     */
    void setAsk(int level, const AsterPriceLevel& priceLevel);

private:
    std::array<AsterPriceLevel, 5> m_bids; ///< 买一至买五，数组下标为 0～4
    std::array<AsterPriceLevel, 5> m_asks; ///< 卖一至卖五，数组下标为 0～4
};
