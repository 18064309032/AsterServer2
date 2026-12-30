#pragma once

#include <cstdint>
#include <string>

#include "asterdate.h"
#include "asterdatetime.h"

/**
 * @brief 一条 CTP 持仓汇总快照，不代替实时持仓账簿，不保存数据库自增 id。
 */
class AsterPositionSnapshot
{
public:
    /**
     * @brief 复制账户及合约身份，其他字段初始为空、-1 或 NaN。
     *
     * @param accountId 本地交易账户主键 accounts.id。
     * @param exchangeCode 交易所编码，入口负责校验。
     * @param instrumentCode 自定义合约编码，入口负责映射及关联校验。
     */
    AsterPositionSnapshot(std::int64_t accountId, const std::string& exchangeCode, const std::string& instrumentCode);

public:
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
     * @brief 读取本批持仓查询完成时间，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const AsterDateTime& snapshotAt() const noexcept;

    /**
     * @brief 读取持仓方向代码，不是委托买卖方向，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& direction() const noexcept;

    /**
     * @brief 读取投机套保标志代码，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& hedge() const noexcept;

    /**
     * @brief 读取今仓昨仓分类代码，不是自然日期，不从其他字段推算。
     *
     * @return 内部只读引用，有效期至对象被赋值或销毁；对应 setter 会改变内容。
     */
    const std::string& positionDate() const noexcept;

    /**
     * @brief 读取本条记录持仓量，不从其他字段推算。
     *
     * @return 保存的数量，-1 表示缺失。
     */
    int position() const noexcept;

    /**
     * @brief 读取今持仓，不从其他字段推算。
     *
     * @return 保存的数量，-1 表示缺失。
     */
    int todayPosition() const noexcept;

    /**
     * @brief 读取上一交易日结束时的持仓量，不从其他字段推算。
     *
     * @return 保存的数量，-1 表示缺失。
     */
    int ydPosition() const noexcept;

    /**
     * @brief 读取多头冻结数量，不从其他字段推算。
     *
     * @return 保存的数量，-1 表示缺失。
     */
    int longFrozen() const noexcept;

    /**
     * @brief 读取空头冻结数量，不从其他字段推算。
     *
     * @return 保存的数量，-1 表示缺失。
     */
    int shortFrozen() const noexcept;

    /**
     * @brief 读取当日开仓数量，不从其他字段推算。
     *
     * @return 保存的数量，-1 表示缺失。
     */
    int openVolume() const noexcept;

    /**
     * @brief 读取当日平仓数量，不从其他字段推算。
     *
     * @return 保存的数量，-1 表示缺失。
     */
    int closeVolume() const noexcept;

    /**
     * @brief 读取持仓成本金额，不从其他字段推算。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double positionCost() const noexcept;

    /**
     * @brief 读取开仓成本金额，不从其他字段推算。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double openCost() const noexcept;

    /**
     * @brief 读取占用保证金，不从其他字段推算。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double margin() const noexcept;

    /**
     * @brief 读取冻结保证金，不从其他字段推算。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double frozenMargin() const noexcept;

    /**
     * @brief 读取手续费，不从其他字段推算。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double commission() const noexcept;

    /**
     * @brief 读取平仓盈亏，不从其他字段推算。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double closeProfit() const noexcept;

    /**
     * @brief 读取持仓盈亏，不从其他字段推算。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double positionProfit() const noexcept;

    /**
     * @brief 读取昨结算价，不从其他字段推算。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double preSettlementPrice() const noexcept;

    /**
     * @brief 读取结算价，不从其他字段推算。
     *
     * @return 保存的数值，NaN 表示缺失。
     */
    double settlementPrice() const noexcept;

    /**
     * @brief 保存所属交易日，不校正输入或修改实时持仓。
     *
     * @param tradingDay 对应字段，由入口负责格式、必填及 NULL 转换。
     */
    void setTradingDay(const AsterDate& tradingDay);

    /**
     * @brief 保存本批持仓查询完成时间，同批成功查询统一设置，不校正输入或修改实时持仓。
     *
     * @param snapshotAt 对应字段，由入口负责格式、必填及 NULL 转换。
     */
    void setSnapshotAt(const AsterDateTime& snapshotAt);

    /**
     * @brief 保存持仓方向代码，不是委托买卖方向，不校正输入或修改实时持仓。
     *
     * @param direction 对应字段，由入口负责格式、必填及 NULL 转换。
     */
    void setDirection(const std::string& direction);

    /**
     * @brief 保存投机套保标志代码，不校正输入或修改实时持仓。
     *
     * @param hedge 对应字段，由入口负责格式、必填及 NULL 转换。
     */
    void setHedge(const std::string& hedge);

    /**
     * @brief 保存今仓昨仓分类代码，不是自然日期，不校正输入或修改实时持仓。
     *
     * @param positionDate 对应字段，由入口负责格式、必填及 NULL 转换。
     */
    void setPositionDate(const std::string& positionDate);

    /**
     * @brief 保存本条记录持仓量，不校正输入或修改实时持仓。
     *
     * @param position 对应数量，-1 表示缺失，入口校验有效数量非负及必填。
     */
    void setPosition(int position) noexcept;

    /**
     * @brief 保存今持仓，不校正输入或修改实时持仓。
     *
     * @param position 对应数量，-1 表示缺失，入口校验有效数量非负及必填。
     */
    void setTodayPosition(int position) noexcept;

    /**
     * @brief 保存上一交易日结束时的持仓量，不校正输入或修改实时持仓。
     *
     * @param position 对应数量，-1 表示缺失，入口校验有效数量非负及必填。
     */
    void setYdPosition(int position) noexcept;

    /**
     * @brief 保存多头冻结数量，不校正输入或修改实时持仓。
     *
     * @param volume 对应数量，-1 表示缺失，入口校验有效数量非负及必填。
     */
    void setLongFrozen(int volume) noexcept;

    /**
     * @brief 保存空头冻结数量，不校正输入或修改实时持仓。
     *
     * @param volume 对应数量，-1 表示缺失，入口校验有效数量非负及必填。
     */
    void setShortFrozen(int volume) noexcept;

    /**
     * @brief 保存当日开仓数量，不校正输入或修改实时持仓。
     *
     * @param volume 对应数量，-1 表示缺失，入口校验有效数量非负及必填。
     */
    void setOpenVolume(int volume) noexcept;

    /**
     * @brief 保存当日平仓数量，不校正输入或修改实时持仓。
     *
     * @param volume 对应数量，-1 表示缺失，入口校验有效数量非负及必填。
     */
    void setCloseVolume(int volume) noexcept;

    /**
     * @brief 保存持仓成本金额，不校正输入或修改实时持仓。
     *
     * @param amount 柜台原始数值，NaN 表示缺失，入口校验有限性，盈亏允许负数。
     */
    void setPositionCost(double amount) noexcept;

    /**
     * @brief 保存开仓成本金额，不校正输入或修改实时持仓。
     *
     * @param amount 柜台原始数值，NaN 表示缺失，入口校验有限性，盈亏允许负数。
     */
    void setOpenCost(double amount) noexcept;

    /**
     * @brief 保存占用保证金，不校正输入或修改实时持仓。
     *
     * @param amount 柜台原始数值，NaN 表示缺失，入口校验有限性，盈亏允许负数。
     */
    void setMargin(double amount) noexcept;

    /**
     * @brief 保存冻结保证金，不校正输入或修改实时持仓。
     *
     * @param amount 柜台原始数值，NaN 表示缺失，入口校验有限性，盈亏允许负数。
     */
    void setFrozenMargin(double amount) noexcept;

    /**
     * @brief 保存手续费，不校正输入或修改实时持仓。
     *
     * @param amount 柜台原始数值，NaN 表示缺失，入口校验有限性，盈亏允许负数。
     */
    void setCommission(double amount) noexcept;

    /**
     * @brief 保存平仓盈亏，不校正输入或修改实时持仓。
     *
     * @param amount 柜台原始数值，NaN 表示缺失，入口校验有限性，盈亏允许负数。
     */
    void setCloseProfit(double amount) noexcept;

    /**
     * @brief 保存持仓盈亏，不校正输入或修改实时持仓。
     *
     * @param amount 柜台原始数值，NaN 表示缺失，入口校验有限性，盈亏允许负数。
     */
    void setPositionProfit(double amount) noexcept;

    /**
     * @brief 保存昨结算价，不校正输入或修改实时持仓。
     *
     * @param price 柜台原始数值，NaN 表示缺失，入口校验有限性，盈亏允许负数。
     */
    void setPreSettlementPrice(double price) noexcept;

    /**
     * @brief 保存结算价，不校正输入或修改实时持仓。
     *
     * @param price 柜台原始数值，NaN 表示缺失，入口校验有限性，盈亏允许负数。
     */
    void setSettlementPrice(double price) noexcept;

private:
    std::int64_t m_accountId; ///< accounts.id，不是 CTP 资金账号
    std::string m_exchangeCode; ///< 交易所编码
    std::string m_instrumentCode; ///< 自定义合约编码
    AsterDate m_tradingDay; ///< 所属交易日，默认未设置
    AsterDateTime m_snapshotAt; ///< 本批持仓查询完成时间，默认未设置
    std::string m_direction; ///< 持仓方向代码，不是委托买卖方向
    std::string m_hedge; ///< 投机套保标志代码
    std::string m_positionDate; ///< 今仓昨仓分类代码，不是自然日期
    int m_position; ///< 本条记录持仓量，默认 -1
    int m_todayPosition; ///< 今持仓，默认 -1
    int m_ydPosition; ///< 上一交易日结束时的持仓量，默认 -1
    int m_longFrozen; ///< 多头冻结数量，默认 -1
    int m_shortFrozen; ///< 空头冻结数量，默认 -1
    int m_openVolume; ///< 当日开仓数量，默认 -1
    int m_closeVolume; ///< 当日平仓数量，默认 -1
    double m_positionCost; ///< 持仓成本金额，默认 NaN
    double m_openCost; ///< 开仓成本金额，默认 NaN
    double m_margin; ///< 占用保证金，默认 NaN
    double m_frozenMargin; ///< 冻结保证金，默认 NaN
    double m_commission; ///< 手续费，默认 NaN
    double m_closeProfit; ///< 平仓盈亏，默认 NaN
    double m_positionProfit; ///< 持仓盈亏，默认 NaN
    double m_preSettlementPrice; ///< 昨结算价，默认 NaN
    double m_settlementPrice; ///< 结算价，默认 NaN
};
