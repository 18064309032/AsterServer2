#pragma once

#include <cstdint>
#include <string>

#include "asterdate.h"
#include "asterdatetime.h"

/**
 * @brief 单个账户、币种及业务类型的一次资金快照，不保存数据库记录 id，不维护资金预留。
 */
class AsterFundSnapshot
{
public:
    /**
     * @brief 复制快照身份，日期时间初始未设置、结算编号为 -1、金额为 NaN。
     *
     * @param accountId 本地交易账户主键 accounts.id，由入口校验。
     * @param currency 三位大写币种编码，由入口校验。
     * @param bizType CTP 单字符业务类型，由入口校验。
     */
    AsterFundSnapshot(std::int64_t accountId, const std::string& currency, const std::string& bizType);

public:
    /**
     * @brief 读取accounts.id，不是 CTP 资金账号，不推算或替换原始值。
     *
     * @return 本地账户主键。
     */
    std::int64_t accountId() const noexcept;

    /**
     * @brief 读取币种编码，不推算或替换原始值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& currency() const noexcept;

    /**
     * @brief 读取CTP 业务类型代码，不推算或替换原始值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& bizType() const noexcept;

    /**
     * @brief 读取所属交易日，不推算或替换原始值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDate& tradingDay() const noexcept;

    /**
     * @brief 读取CTP 结算编号，不推算或替换原始值。
     *
     * @return 结算编号，-1 表示尚未设置。
     */
    int settlementId() const noexcept;

    /**
     * @brief 读取本批资金查询完成时间，不推算或替换原始值。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& snapshotAt() const noexcept;

    /**
     * @brief 读取上次结算准备金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double preBalance() const noexcept;

    /**
     * @brief 读取上次占用保证金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double preMargin() const noexcept;

    /**
     * @brief 读取CTP 返回的动态权益，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double balance() const noexcept;

    /**
     * @brief 读取可用资金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double available() const noexcept;

    /**
     * @brief 读取可取资金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double withdrawQuota() const noexcept;

    /**
     * @brief 读取当前占用保证金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double margin() const noexcept;

    /**
     * @brief 读取交易所保证金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double exchangeMargin() const noexcept;

    /**
     * @brief 读取投资者交割保证金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double deliveryMargin() const noexcept;

    /**
     * @brief 读取冻结保证金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double frozenMargin() const noexcept;

    /**
     * @brief 读取冻结资金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double frozenCash() const noexcept;

    /**
     * @brief 读取冻结手续费，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double frozenCommission() const noexcept;

    /**
     * @brief 读取手续费，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double commission() const noexcept;

    /**
     * @brief 读取平仓盈亏，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double closeProfit() const noexcept;

    /**
     * @brief 读取持仓盈亏，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double positionProfit() const noexcept;

    /**
     * @brief 读取当日入金累计额，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double deposit() const noexcept;

    /**
     * @brief 读取当日出金累计额，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double withdraw() const noexcept;

    /**
     * @brief 读取资金差额，不是普通入金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double cashIn() const noexcept;

    /**
     * @brief 读取利息收入，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double interest() const noexcept;

    /**
     * @brief 读取基本准备金，不推算或替换原始值。
     *
     * @return 保存的金额，NaN 表示缺失，允许有效零值和负值。
     */
    double reserve() const noexcept;

    /**
     * @brief 保存所属交易日，不校正输入。
     *
     * @param tradingDay 对应日期或时间，允许未设置值，写入前由入口校验必填。
     */
    void setTradingDay(const AsterDate& tradingDay);

    /**
     * @brief 保存CTP 结算编号，不校正输入。
     *
     * @param settlementId 结算编号，-1 表示尚未设置，写入前校验必填。
     */
    void setSettlementId(int settlementId) noexcept;

    /**
     * @brief 保存本批资金查询完成时间，同批完整查询须统一设置，不校正输入。
     *
     * @param snapshotAt 对应日期或时间，允许未设置值，写入前由入口校验必填。
     */
    void setSnapshotAt(const AsterDateTime& snapshotAt);

    /**
     * @brief 保存上次结算准备金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setPreBalance(double amount) noexcept;

    /**
     * @brief 保存上次占用保证金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setPreMargin(double amount) noexcept;

    /**
     * @brief 保存CTP 返回的动态权益，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setBalance(double amount) noexcept;

    /**
     * @brief 保存可用资金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setAvailable(double amount) noexcept;

    /**
     * @brief 保存可取资金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setWithdrawQuota(double amount) noexcept;

    /**
     * @brief 保存当前占用保证金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setMargin(double amount) noexcept;

    /**
     * @brief 保存交易所保证金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setExchangeMargin(double amount) noexcept;

    /**
     * @brief 保存投资者交割保证金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setDeliveryMargin(double amount) noexcept;

    /**
     * @brief 保存冻结保证金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setFrozenMargin(double amount) noexcept;

    /**
     * @brief 保存冻结资金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setFrozenCash(double amount) noexcept;

    /**
     * @brief 保存冻结手续费，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setFrozenCommission(double amount) noexcept;

    /**
     * @brief 保存手续费，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setCommission(double amount) noexcept;

    /**
     * @brief 保存平仓盈亏，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setCloseProfit(double amount) noexcept;

    /**
     * @brief 保存持仓盈亏，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setPositionProfit(double amount) noexcept;

    /**
     * @brief 保存当日入金累计额，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setDeposit(double amount) noexcept;

    /**
     * @brief 保存当日出金累计额，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setWithdraw(double amount) noexcept;

    /**
     * @brief 保存资金差额，不是普通入金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setCashIn(double amount) noexcept;

    /**
     * @brief 保存利息收入，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setInterest(double amount) noexcept;

    /**
     * @brief 保存基本准备金，不校正输入。
     *
     * @param amount 柜台原始金额，NaN 表示缺失，有限性由入口校验，不统一限制非负。
     */
    void setReserve(double amount) noexcept;

private:
    std::int64_t m_accountId; ///< accounts.id，不是 CTP 资金账号
    std::string m_currency; ///< 币种编码
    std::string m_bizType; ///< CTP 业务类型代码
    AsterDate m_tradingDay; ///< 所属交易日，默认未设置
    int m_settlementId; ///< CTP 结算编号，默认 -1 表示未设置
    AsterDateTime m_snapshotAt; ///< 本批资金查询完成时间，默认未设置
    double m_preBalance; ///< 上次结算准备金，默认 NaN
    double m_preMargin; ///< 上次占用保证金，默认 NaN
    double m_balance; ///< CTP 返回的动态权益，默认 NaN
    double m_available; ///< 可用资金，默认 NaN
    double m_withdrawQuota; ///< 可取资金，默认 NaN
    double m_margin; ///< 当前占用保证金，默认 NaN
    double m_exchangeMargin; ///< 交易所保证金，默认 NaN
    double m_deliveryMargin; ///< 投资者交割保证金，默认 NaN
    double m_frozenMargin; ///< 冻结保证金，默认 NaN
    double m_frozenCash; ///< 冻结资金，默认 NaN
    double m_frozenCommission; ///< 冻结手续费，默认 NaN
    double m_commission; ///< 手续费，默认 NaN
    double m_closeProfit; ///< 平仓盈亏，默认 NaN
    double m_positionProfit; ///< 持仓盈亏，默认 NaN
    double m_deposit; ///< 当日入金累计额，默认 NaN
    double m_withdraw; ///< 当日出金累计额，默认 NaN
    double m_cashIn; ///< 资金差额，不是普通入金，默认 NaN
    double m_interest; ///< 利息收入，默认 NaN
    double m_reserve; ///< 基本准备金，默认 NaN
};
