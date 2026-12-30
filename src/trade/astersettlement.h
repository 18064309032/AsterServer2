#pragma once

#include <cstdint>
#include <string>

#include "asterdate.h"
#include "asterdatetime.h"
#include "astertime.h"

/**
 * @brief 完整结算单及明确关联的柜台确认信息，不负责分片查询、确认请求或数据库访问。
 */
class AsterSettlement
{
public:
    /**
     * @brief 复制账户和币种，结算编号初始为 -1，文本为空，日期时间未设置。
     *
     * @param accountId 本地交易账户主键 accounts.id，由入口校验。
     * @param currency 币种编码，由入口校验，来源未知时不能擅自填写 CNY。
     */
    AsterSettlement(std::int64_t accountId, const std::string& currency);

public:
    /**
     * @brief 读取accounts.id，不是 CTP 资金账号。
     *
     * @return 本地交易账户编号。
     */
    std::int64_t accountId() const noexcept;

    /**
     * @brief 读取币种编码，不默认填写 CNY。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 读取账单所属交易日。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 读取CTP 结算编号。
     *
     * @return 结算编号，默认 -1 表示未设置。
     */
    int settlementId() const noexcept;

    /**
     * @brief 读取完整结算单原文。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& content() const noexcept;

    /**
     * @brief 读取首次完整取得账单的时间。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& receivedAt() const noexcept;

    /**
     * @brief 读取柜台确认日期。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& confirmDate() const noexcept;

    /**
     * @brief 读取柜台确认时刻。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterTime& confirmTime() const noexcept;

    /**
     * @brief 保存账单所属交易日，不自动校验或补替缺失值。
     *
     * @param tradingDay 对应日期或时间，入口负责必填、格式及有效性校验。
     */
    void setTradingDay(const AsterDate& tradingDay);

    /**
     * @brief 保存CTP 结算编号，不自动校验或补替缺失值。
     *
     * @param settlementId 结算编号，默认 -1 表示未设置，写入前校验必填。
     */
    void setSettlementId(int settlementId) noexcept;

    /**
     * @brief 保存完整结算单原文，保留原始换行、缩进和空格，不拼接分片或规范化文本。
     *
     * @param content 查询流程完整拼接并解码后的原文，入口校验非空。
     */
    void setContent(const std::string& content);

    /**
     * @brief 保存首次完整取得账单的时间，重复查询不能覆盖首次完整接收时间，由流程控制。
     *
     * @param receivedAt 对应日期或时间，入口负责必填、格式及有效性校验。
     */
    void setReceivedAt(const AsterDateTime& receivedAt);

    /**
     * @brief 保存柜台确认日期，不发送确认请求，成对性及账单归属由入口校验。
     *
     * @param date 柜台确认日期，允许晚于账单交易日；空值不证明柜台未确认。
     */
    void setConfirmDate(const AsterDate& date);

    /**
     * @brief 保存柜台确认时刻，不发送确认请求，成对性及账单归属由入口校验。
     *
     * @param time 柜台确认时刻，未设置表示本地缺少明确记录。
     */
    void setConfirmTime(const AsterTime& time);

private:
    std::int64_t m_accountId; ///< accounts.id，不是 CTP 资金账号
    std::string m_currency; ///< 币种编码，不默认填写 CNY
    AsterDate m_tradingDay; ///< 账单所属交易日，默认未设置
    int m_settlementId; ///< CTP 结算编号，默认 -1 表示未设置
    std::string m_content; ///< 完整结算单原文，默认空
    AsterDateTime m_receivedAt; ///< 首次完整取得账单的时间，默认未设置
    AsterDate m_confirmDate; ///< 柜台确认日期，默认未设置
    AsterTime m_confirmTime; ///< 柜台确认时刻，默认未设置
};
