#pragma once

#include <cstdint>
#include <string>

#include "asterdate.h"
#include "asterdatetime.h"
#include "astertime.h"

/**
 * @brief 一笔实际成交记录，不自行去重、重复入账或更新资金持仓。
 */
class AsterTrade
{
public:
    /**
     * @brief 复制账户及合约身份，其余字段初始未设置。
     *
     * @param accountId 本地交易账户主键 accounts.id。
     * @param exchangeCode 交易所编码，由入口校验。
     * @param instrumentCode 自定义合约编码，由入口完成原生映射和校验。
     */
    AsterTrade(std::int64_t accountId, const std::string& exchangeCode, const std::string& instrumentCode);

public:
    /**
     * @brief 读取本地成交主键，不从其他字段推算。
     *
     * @return 本地成交编号，0 表示尚未分配。
     */
    std::int64_t id() const noexcept;

    /**
     * @brief 读取accounts.id，不是 CTP 资金账号，不从其他字段推算。
     *
     * @return 本地交易账户编号。
     */
    std::int64_t accountId() const noexcept;

    /**
     * @brief 读取orders.id，不从其他字段推算。
     *
     * @return 本地委托编号，0 表示尚未关联。
     */
    std::int64_t orderId() const noexcept;

    /**
     * @brief 读取交易所编码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& exchangeCode() const noexcept;

    /**
     * @brief 读取自定义合约编码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& instrumentCode() const noexcept;

    /**
     * @brief 读取成交所属交易日，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 读取交易所成交编号，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& tradeId() const noexcept;

    /**
     * @brief 读取交易所报单编号，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& orderSysId() const noexcept;

    /**
     * @brief 读取会话内报单引用，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& orderRef() const noexcept;

    /**
     * @brief 读取柜台本地报单编号，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& orderLocalId() const noexcept;

    /**
     * @brief 读取买卖方向代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& direction() const noexcept;

    /**
     * @brief 读取开平标志代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& offset() const noexcept;

    /**
     * @brief 读取投机套保标志代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& hedge() const noexcept;

    /**
     * @brief 读取本笔成交价格，不从其他字段推算。
     *
     * @return 保存的价格，默认 NaN 表示未设置。
     */
    double price() const noexcept;

    /**
     * @brief 读取本笔成交数量，不从其他字段推算。
     *
     * @return 本笔成交数量，默认 -1 表示未设置。
     */
    int volume() const noexcept;

    /**
     * @brief 读取CTP 原始成交日期，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& tradeDate() const noexcept;

    /**
     * @brief 读取CTP 原始成交时刻，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterTime& tradeTime() const noexcept;

    /**
     * @brief 读取成交类型代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& tradeType() const noexcept;

    /**
     * @brief 读取成交价来源代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& priceSource() const noexcept;

    /**
     * @brief 读取本地首次接收时间，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& receivedAt() const noexcept;

    /**
     * @brief 保存本地成交主键，不校验输入或执行记账。
     *
     * @param id 数据库分配或加载的本地成交编号。
     */
    void setId(std::int64_t id) noexcept;

    /**
     * @brief 保存orders.id，补关联不表示再次成交，不校验输入或执行记账。
     *
     * @param orderId 经流程核验的本地委托编号，0 表示未关联，对应 NULL。
     */
    void setOrderId(std::int64_t orderId) noexcept;

    /**
     * @brief 保存成交所属交易日，不校验输入或执行记账。
     *
     * @param tradingDay 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setTradingDay(const AsterDate& tradingDay);

    /**
     * @brief 保存交易所成交编号，不校验输入或执行记账。
     *
     * @param tradeId 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setTradeId(const std::string& tradeId);

    /**
     * @brief 保存交易所报单编号，不校验输入或执行记账。
     *
     * @param orderSysId 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setOrderSysId(const std::string& orderSysId);

    /**
     * @brief 保存会话内报单引用，不校验输入或执行记账。
     *
     * @param orderRef 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setOrderRef(const std::string& orderRef);

    /**
     * @brief 保存柜台本地报单编号，不校验输入或执行记账。
     *
     * @param orderLocalId 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setOrderLocalId(const std::string& orderLocalId);

    /**
     * @brief 保存买卖方向代码，不校验输入或执行记账。
     *
     * @param direction 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setDirection(const std::string& direction);

    /**
     * @brief 保存开平标志代码，不校验输入或执行记账。
     *
     * @param offset 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setOffset(const std::string& offset);

    /**
     * @brief 保存投机套保标志代码，不校验输入或执行记账。
     *
     * @param hedge 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setHedge(const std::string& hedge);

    /**
     * @brief 保存本笔成交价格，不校验输入或执行记账。
     *
     * @param price 本笔成交价格，入口校验有限性，不统一限制正数。
     */
    void setPrice(double price) noexcept;

    /**
     * @brief 保存本笔成交数量，不校验输入或执行记账。
     *
     * @param volume 本笔成交数量，入口要求大于零。
     */
    void setVolume(int volume) noexcept;

    /**
     * @brief 保存CTP 原始成交日期，不校验输入或执行记账。
     *
     * @param date 原始成交日期，不默认等于交易日。
     */
    void setTradeDate(const AsterDate& date);

    /**
     * @brief 保存CTP 原始成交时刻，不校验输入或执行记账。
     *
     * @param time 原始成交时刻，不擅自拼接交易日生成实际时间。
     */
    void setTradeTime(const AsterTime& time);

    /**
     * @brief 保存成交类型代码，不校验输入或执行记账。
     *
     * @param tradeType 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setTradeType(const std::string& tradeType);

    /**
     * @brief 保存成交价来源代码，不校验输入或执行记账。
     *
     * @param priceSource 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setPriceSource(const std::string& priceSource);

    /**
     * @brief 保存本地首次接收时间，重复回报不应覆盖首次接收时间，不校验输入或执行记账。
     *
     * @param receivedAt 对应字段，入口负责必填、范围、格式及缺失值转换。
     */
    void setReceivedAt(const AsterDateTime& receivedAt);

private:
    std::int64_t m_id; ///< 本地成交主键，默认 0 表示未分配
    std::int64_t m_accountId; ///< accounts.id，不是 CTP 资金账号
    std::int64_t m_orderId; ///< orders.id，默认 0 表示未关联
    std::string m_exchangeCode; ///< 交易所编码
    std::string m_instrumentCode; ///< 自定义合约编码
    AsterDate m_tradingDay; ///< 成交所属交易日，默认未设置
    std::string m_tradeId; ///< 交易所成交编号
    std::string m_orderSysId; ///< 交易所报单编号
    std::string m_orderRef; ///< 会话内报单引用
    std::string m_orderLocalId; ///< 柜台本地报单编号
    std::string m_direction; ///< 买卖方向代码
    std::string m_offset; ///< 开平标志代码
    std::string m_hedge; ///< 投机套保标志代码
    double m_price; ///< 本笔成交价格，默认 NaN
    int m_volume; ///< 本笔成交数量，默认 -1
    AsterDate m_tradeDate; ///< CTP 原始成交日期，默认未设置
    AsterTime m_tradeTime; ///< CTP 原始成交时刻，默认未设置
    std::string m_tradeType; ///< 成交类型代码
    std::string m_priceSource; ///< 成交价来源代码
    AsterDateTime m_receivedAt; ///< 本地首次接收时间，默认未设置
};
