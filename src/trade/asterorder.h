#pragma once

#include <cstdint>
#include <string>

#include "asterdate.h"
#include "asterdatetime.h"
#include "astertime.h"

/**
 * @brief 一张委托的已确认数据，不负责回报归并、终态裁决、成交入账或撤单执行。
 */
class AsterOrder
{
public:
    /**
     * @brief 复制账户和合约身份，编号为 0，整数为 -1，价格为 NaN，其余字段未设置。
     *
     * @param accountId 本地交易账户主键 accounts.id。
     * @param exchangeCode 交易所编码，入口负责校验。
     * @param instrumentCode 自定义合约编码，入口负责原生编码映射。
     */
    AsterOrder(std::int64_t accountId, const std::string& exchangeCode, const std::string& instrumentCode);

public:
    /**
     * @brief 读取本地委托主键，不从其他字段推算。
     *
     * @return 本地委托编号，0 表示尚未分配。
     */
    std::int64_t id() const noexcept;

    /**
     * @brief 读取accounts.id，不是 CTP 资金账号，不从其他字段推算。
     *
     * @return 本地交易账户编号。
     */
    std::int64_t accountId() const noexcept;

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
     * @brief 读取所属交易日，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 读取CTP 前置编号，不从其他字段推算。
     *
     * @return 保存的整数，默认 -1 表示未设置；柜台标识范围须由接入流程确认。
     */
    int frontId() const noexcept;

    /**
     * @brief 读取CTP 会话编号，不从其他字段推算。
     *
     * @return 保存的整数，默认 -1 表示未设置；柜台标识范围须由接入流程确认。
     */
    int sessionId() const noexcept;

    /**
     * @brief 读取会话内报单引用，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& orderRef() const noexcept;

    /**
     * @brief 读取交易所报单编号，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& orderSysId() const noexcept;

    /**
     * @brief 读取柜台本地报单编号，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& orderLocalId() const noexcept;

    /**
     * @brief 读取业务来源，空表示未知，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& source() const noexcept;

    /**
     * @brief 读取业务编号，不是 CTP RequestID，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& reference() const noexcept;

    /**
     * @brief 读取买卖方向代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& direction() const noexcept;

    /**
     * @brief 读取开平标志字符串，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& offsetFlags() const noexcept;

    /**
     * @brief 读取投保标志字符串，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& hedgeFlags() const noexcept;

    /**
     * @brief 读取报单价格类型代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& priceType() const noexcept;

    /**
     * @brief 读取委托价格，不从其他字段推算。
     *
     * @return 保存的价格，NaN 表示缺失。
     */
    double limitPrice() const noexcept;

    /**
     * @brief 读取原始委托数量，不从其他字段推算。
     *
     * @return 保存的整数，默认 -1 表示未设置；柜台标识范围须由接入流程确认。
     */
    int volume() const noexcept;

    /**
     * @brief 读取有效期类型代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& timeCondition() const noexcept;

    /**
     * @brief 读取成交量条件代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& volumeCondition() const noexcept;

    /**
     * @brief 读取最小成交量，不从其他字段推算。
     *
     * @return 保存的整数，默认 -1 表示未设置；柜台标识范围须由接入流程确认。
     */
    int minVolume() const noexcept;

    /**
     * @brief 读取强平原因代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& forceCloseReason() const noexcept;

    /**
     * @brief 读取柜台委托状态代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& status() const noexcept;

    /**
     * @brief 读取提交状态代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& submitStatus() const noexcept;

    /**
     * @brief 读取柜台状态说明，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& statusMsg() const noexcept;

    /**
     * @brief 读取累计已成交数量，不从其他字段推算。
     *
     * @return 保存的整数，默认 -1 表示未设置；柜台标识范围须由接入流程确认。
     */
    int tradedVolume() const noexcept;

    /**
     * @brief 读取柜台剩余数量，不从其他字段推算。
     *
     * @return 保存的整数，默认 -1 表示未设置；柜台标识范围须由接入流程确认。
     */
    int remainingVolume() const noexcept;

    /**
     * @brief 读取CTP 原始报单日期，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& insertDate() const noexcept;

    /**
     * @brief 读取原始报单时刻，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterTime& insertTime() const noexcept;

    /**
     * @brief 读取修改时刻，不推算自然日期，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterTime& updateTime() const noexcept;

    /**
     * @brief 读取撤销时刻，不推算自然日期，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterTime& cancelTime() const noexcept;

    /**
     * @brief 读取本地最后接收时间，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& receivedAt() const noexcept;

    /**
     * @brief 保存本地委托主键，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param id 数据库分配或加载的本地委托编号。
     */
    void setId(std::int64_t id) noexcept;

    /**
     * @brief 保存所属交易日，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param tradingDay 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setTradingDay(const AsterDate& tradingDay);

    /**
     * @brief 保存CTP 前置编号，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param frontId 对应整数，默认未设置标记为 -1；柜台编号的范围由接入流程确认。
     */
    void setFrontId(int frontId) noexcept;

    /**
     * @brief 保存CTP 会话编号，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param sessionId 对应整数，默认未设置标记为 -1；柜台编号的范围由接入流程确认。
     */
    void setSessionId(int sessionId) noexcept;

    /**
     * @brief 保存会话内报单引用，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param orderRef 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setOrderRef(const std::string& orderRef);

    /**
     * @brief 保存交易所报单编号，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param orderSysId 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setOrderSysId(const std::string& orderSysId);

    /**
     * @brief 保存柜台本地报单编号，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param orderLocalId 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setOrderLocalId(const std::string& orderLocalId);

    /**
     * @brief 保存业务来源，空表示未知，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param source manual、strategy、system，未知时为空。
     */
    void setSource(const std::string& source);

    /**
     * @brief 保存业务编号，不是 CTP RequestID，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param reference 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setReference(const std::string& reference);

    /**
     * @brief 保存买卖方向代码，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param direction 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setDirection(const std::string& direction);

    /**
     * @brief 保存开平标志字符串，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param offsetFlags 完整原生标志字符串，不截断为单字符。
     */
    void setOffsetFlags(const std::string& offsetFlags);

    /**
     * @brief 保存投保标志字符串，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param hedgeFlags 完整原生标志字符串，不截断为单字符。
     */
    void setHedgeFlags(const std::string& hedgeFlags);

    /**
     * @brief 保存报单价格类型代码，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param priceType 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setPriceType(const std::string& priceType);

    /**
     * @brief 保存委托价格，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param price 委托价格，NaN 表示缺失，不统一要求正数。
     */
    void setLimitPrice(double price) noexcept;

    /**
     * @brief 保存原始委托数量，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param volume 对应整数，默认未设置标记为 -1；柜台编号的范围由接入流程确认。
     */
    void setVolume(int volume) noexcept;

    /**
     * @brief 保存有效期类型代码，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param timeCondition 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setTimeCondition(const std::string& timeCondition);

    /**
     * @brief 保存成交量条件代码，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param volumeCondition 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setVolumeCondition(const std::string& volumeCondition);

    /**
     * @brief 保存最小成交量，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param volume 对应整数，默认未设置标记为 -1；柜台编号的范围由接入流程确认。
     */
    void setMinVolume(int volume) noexcept;

    /**
     * @brief 保存强平原因代码，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param forceCloseReason 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setForceCloseReason(const std::string& forceCloseReason);

    /**
     * @brief 保存柜台委托状态代码，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param status 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setStatus(const std::string& status);

    /**
     * @brief 保存提交状态代码，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param submitStatus 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setSubmitStatus(const std::string& submitStatus);

    /**
     * @brief 保存柜台状态说明，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param statusMsg 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setStatusMsg(const std::string& statusMsg);

    /**
     * @brief 保存累计已成交数量，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param volume 对应整数，默认未设置标记为 -1；柜台编号的范围由接入流程确认。
     */
    void setTradedVolume(int volume) noexcept;

    /**
     * @brief 保存柜台剩余数量，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param volume 对应整数，默认未设置标记为 -1；柜台编号的范围由接入流程确认。
     */
    void setRemainingVolume(int volume) noexcept;

    /**
     * @brief 保存CTP 原始报单日期，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param date 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setInsertDate(const AsterDate& date);

    /**
     * @brief 保存原始报单时刻，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param time 原始日内时刻，未设置表示缺失，零点是有效时刻。
     */
    void setInsertTime(const AsterTime& time);

    /**
     * @brief 保存修改时刻，不推算自然日期，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param time 原始日内时刻，未设置表示缺失，零点是有效时刻。
     */
    void setUpdateTime(const AsterTime& time);

    /**
     * @brief 保存撤销时刻，不推算自然日期，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param time 原始日内时刻，未设置表示缺失，零点是有效时刻。
     */
    void setCancelTime(const AsterTime& time);

    /**
     * @brief 保存本地最后接收时间，不校正输入或判定状态推进；入口及交易账簿负责校验。
     *
     * @param receivedAt 对应字段，缺失时保持空值，格式及必填由入口校验。
     */
    void setReceivedAt(const AsterDateTime& receivedAt);

private:
    std::int64_t m_id; ///< 本地委托主键，默认 0
    std::int64_t m_accountId; ///< accounts.id，不是 CTP 资金账号
    std::string m_exchangeCode; ///< 交易所编码
    std::string m_instrumentCode; ///< 自定义合约编码
    AsterDate m_tradingDay; ///< 所属交易日，默认未设置
    int m_frontId; ///< CTP 前置编号，默认 -1
    int m_sessionId; ///< CTP 会话编号，默认 -1
    std::string m_orderRef; ///< 会话内报单引用
    std::string m_orderSysId; ///< 交易所报单编号
    std::string m_orderLocalId; ///< 柜台本地报单编号
    std::string m_source; ///< 业务来源，空表示未知
    std::string m_reference; ///< 业务编号，不是 CTP RequestID
    std::string m_direction; ///< 买卖方向代码
    std::string m_offsetFlags; ///< 开平标志字符串
    std::string m_hedgeFlags; ///< 投保标志字符串
    std::string m_priceType; ///< 报单价格类型代码
    double m_limitPrice; ///< 委托价格，默认 NaN
    int m_volume; ///< 原始委托数量，默认 -1
    std::string m_timeCondition; ///< 有效期类型代码
    std::string m_volumeCondition; ///< 成交量条件代码
    int m_minVolume; ///< 最小成交量，默认 -1
    std::string m_forceCloseReason; ///< 强平原因代码
    std::string m_status; ///< 柜台委托状态代码
    std::string m_submitStatus; ///< 提交状态代码
    std::string m_statusMsg; ///< 柜台状态说明
    int m_tradedVolume; ///< 累计已成交数量，默认 -1
    int m_remainingVolume; ///< 柜台剩余数量，默认 -1
    AsterDate m_insertDate; ///< CTP 原始报单日期，默认未设置
    AsterTime m_insertTime; ///< 原始报单时刻，默认未设置
    AsterTime m_updateTime; ///< 修改时刻，不推算自然日期，默认未设置
    AsterTime m_cancelTime; ///< 撤销时刻，不推算自然日期，默认未设置
    AsterDateTime m_receivedAt; ///< 本地最后接收时间，默认未设置
};
