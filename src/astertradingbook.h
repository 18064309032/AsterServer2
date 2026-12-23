#pragma once

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <string>
#include <vector>

#include "asteraccount.h"
#include "astercommissionrate.h"
#include "asterdate.h"
#include "asterinstrument.h"
#include "asterinvestor.h"
#include "astermarginrate.h"
#include "asterorder.h"
#include "asterposition.h"
#include "asterpositiondetail.h"
#include "astertrade.h"
#include "astertypedef.h"

/**
 * @brief 单投资者、单交易日的交易账簿。写入前须绑定投资者和交易日。
 *
 * 查询返回独立快照。单项查询无匹配或有歧义时返回无效对象。
 * 批量查询按编号首次出现顺序分组，组内按存储顺序保留全部匹配项，空集合返回空结果。
 * 同一账簿的并发读写由调用方同步。
 */
class AsterTradingBook
{
public:
    /**
     * @brief 创建未绑定的空账簿。
     */
    AsterTradingBook();

    /**
     * @brief 绑定有效投资者，交易日待设置。
     *
     * @param investor 投资者。
     */
    explicit AsterTradingBook(const AsterInvestor& investor);

    /**
     * @brief 绑定投资者与交易日，无效参数对应的属性保持为空。
     *
     * @param investor 投资者。
     * @param tradingDate 交易日。
     */
    AsterTradingBook(const AsterInvestor& investor, const AsterDate& tradingDate);

public:
    /**
     * @brief 读取账簿所属投资者。
     *
     * @return 投资者资料副本。
     */
    AsterInvestor investor() const;

    /**
     * @brief 绑定或更新投资者资料，有记录时禁止更换身份。
     *
     * @param investor 投资者。
     *
     * @return 写入成功返回 true，身份不符或数据无效时返回 false。
     */
    bool setInvestor(const AsterInvestor& investor);

    /**
     * @brief 读取交易日。
     *
     * @return 交易日副本。
     */
    AsterDate tradingDate() const;

    /**
     * @brief 设置交易日，切换日期前须清空记录。
     *
     * @param date 交易日。
     *
     * @return 写入成功返回 true，身份不符或数据无效时返回 false。
     */
    bool setTradingDate(const AsterDate& date);

    /**
     * @brief 新增或替换同一身份的资金账户，由调用方确认资金账户归属。
     *
     * @param account 资金账户。
     *
     * @return 写入成功返回 true，身份不符或数据无效时返回 false。
     */
    bool updateAccount(const AsterAccount& account);

    /**
     * @brief 按业务标识移除资金账户。
     *
     * @param account 资金账户。
     *
     * @return 找到并移除时返回 true。
     */
    bool removeAccount(const AsterAccount& account);

    /**
     * @brief 按账号查询账户。
     *
     * @param accountId 资金账号。
     *
     * @return 唯一匹配的资金账户快照，否则返回无效对象。
     */
    AsterAccount account(const std::string& accountId) const;

    /**
     * @brief 按账号、币种与业务类型查询账户。
     *
     * @param accountId 资金账号。
     * @param currency 币种。
     * @param businessType 业务类型。
     *
     * @return 唯一匹配的资金账户快照，否则返回无效对象。
     */
    AsterAccount account(const std::string& accountId, const std::string& currency, Aster::BusinessType businessType) const;

    /**
     * @brief 查询全部资金账户。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterAccount> accounts() const;

    /**
     * @brief 查询账号对应的所有币种及业务账户。
     *
     * @param accountId 资金账号。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterAccount> accounts(const std::string& accountId) const;

    /**
     * @brief 按资金账号批量查询资金账户。
     *
     * @param accountIds 资金账号集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterAccount> accounts(const std::vector<std::string>& accountIds) const;

    /**
     * @brief 按资金账号列表查询资金账户。
     *
     * @param accountIds 资金账号集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterAccount> accounts(std::initializer_list<std::string> accountIds) const;

    /**
     * @brief 判断是否记录了该资金账户。
     *
     * @param account 资金账户。
     *
     * @return 满足条件时返回 true。
     */
    bool containsAccount(const AsterAccount& account) const;

    /**
     * @brief 统计资金账户。
     *
     * @return 记录条数。
     */
    std::size_t accountCount() const noexcept;

    /**
     * @brief 清空全部资金账户，保留账簿身份。
     */
    void clearAccounts();

    /**
     * @brief 合并委托回报，拒绝冲突标识和终态回退到活动状态。
     *
     * @param order 委托。
     *
     * @return 写入成功返回 true，身份不符或数据无效时返回 false。
     */
    bool updateOrder(const AsterOrder& order);

    /**
     * @brief 按报单引用查询委托。
     *
     * @param orderRef 报单引用。
     *
     * @return 唯一匹配的委托快照，否则返回无效对象。
     */
    AsterOrder order(const std::string& orderRef) const;

    /**
     * @brief 按报单会话查询委托。
     *
     * @param frontId 前置编号。
     * @param sessionId 会话编号。
     * @param orderRef 报单引用。
     *
     * @return 唯一匹配的委托快照，否则返回无效对象。
     */
    AsterOrder order(int frontId, int sessionId, const std::string& orderRef) const;

    /**
     * @brief 按交易所报单编号查询委托。
     *
     * @param exchangeCode 交易所编码。
     * @param orderSysId 交易所报单编号。
     *
     * @return 唯一匹配的委托快照，否则返回无效对象。
     */
    AsterOrder orderBySysId(const std::string& exchangeCode, const std::string& orderSysId) const;

    /**
     * @brief 从成交反查委托，优先使用交易所报单编号。
     *
     * @param trade 成交。
     *
     * @return 唯一关联的委托快照，否则返回无效对象。
     */
    AsterOrder order(const AsterTrade& trade) const;

    /**
     * @brief 查询全部委托。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterOrder> orders() const;

    /**
     * @brief 查询指定合约的委托。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterOrder> orders(const std::string& instrumentCode) const;

    /**
     * @brief 按合约编码批量查询委托。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterOrder> orders(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 按合约编码列表查询委托。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterOrder> orders(std::initializer_list<std::string> instrumentCodes) const;

    /**
     * @brief 按合约查询委托。
     *
     * @param instrument 合约。
     *
     * @return 匹配记录的副本。
     */
    std::vector<AsterOrder> orders(const AsterInstrument& instrument) const;

    /**
     * @brief 查询全部活动委托。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterOrder> activeOrders() const;

    /**
     * @brief 查询指定合约的活动委托。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterOrder> activeOrders(const std::string& instrumentCode) const;

    /**
     * @brief 按合约编码批量查询活动委托。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterOrder> activeOrders(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 按合约编码列表查询活动委托。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterOrder> activeOrders(std::initializer_list<std::string> instrumentCodes) const;

    /**
     * @brief 按合约查询活动委托。
     *
     * @param instrument 合约。
     *
     * @return 匹配记录的副本。
     */
    std::vector<AsterOrder> activeOrders(const AsterInstrument& instrument) const;

    /**
     * @brief 判断是否记录了该委托。
     *
     * @param order 委托。
     *
     * @return 满足条件时返回 true。
     */
    bool containsOrder(const AsterOrder& order) const;

    /**
     * @brief 判断是否存在活动委托。
     *
     * @return 满足条件时返回 true。
     */
    bool hasActiveOrders() const;

    /**
     * @brief 判断合约是否存在活动委托。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 满足条件时返回 true。
     */
    bool hasActiveOrders(const std::string& instrumentCode) const;

    /**
     * @brief 按合约查询活动委托。
     *
     * @param instrument 合约。
     *
     * @return 存在匹配记录时返回 true。
     */
    bool hasActiveOrders(const AsterInstrument& instrument) const;

    /**
     * @brief 统计委托。
     *
     * @return 记录条数。
     */
    std::size_t orderCount() const noexcept;

    /**
     * @brief 统计合约的委托。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 记录条数。
     */
    std::size_t orderCount(const std::string& instrumentCode) const;

    /**
     * @brief 统计活动委托。
     *
     * @return 记录条数。
     */
    std::size_t activeOrderCount() const;

    /**
     * @brief 统计合约的活动委托。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 记录条数。
     */
    std::size_t activeOrderCount(const std::string& instrumentCode) const;

    /**
     * @brief 清空全部委托，保留账簿身份。
     */
    void clearOrders();

    /**
     * @brief 记录新成交，拒绝同一成交的重复回报。
     *
     * @param trade 成交。
     *
     * @return 仅首次接收有效成交返回 true。
     */
    bool addTrade(const AsterTrade& trade);

    /**
     * @brief 按成交编号查询成交。
     *
     * @param tradeId 成交编号。
     *
     * @return 唯一匹配的成交快照，否则返回无效对象。
     */
    AsterTrade trade(const std::string& tradeId) const;

    /**
     * @brief 按交易所与成交编号查询成交。
     *
     * @param exchangeCode 交易所编码。
     * @param tradeId 成交编号。
     *
     * @return 唯一匹配的成交快照，否则返回无效对象。
     */
    AsterTrade trade(const std::string& exchangeCode, const std::string& tradeId) const;

    /**
     * @brief 查询全部成交。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterTrade> trades() const;

    /**
     * @brief 查询指定合约的成交。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterTrade> trades(const std::string& instrumentCode) const;

    /**
     * @brief 按合约编码批量查询成交。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterTrade> trades(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 按合约编码列表查询成交。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterTrade> trades(std::initializer_list<std::string> instrumentCodes) const;

    /**
     * @brief 按合约查询成交。
     *
     * @param instrument 合约。
     *
     * @return 匹配记录的副本。
     */
    std::vector<AsterTrade> trades(const AsterInstrument& instrument) const;

    /**
     * @brief 查询可唯一关联到该委托的成交。
     *
     * @param order 委托。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterTrade> trades(const AsterOrder& order) const;

    /**
     * @brief 判断是否记录了该成交。
     *
     * @param trade 成交。
     *
     * @return 满足条件时返回 true。
     */
    bool containsTrade(const AsterTrade& trade) const;

    /**
     * @brief 统计成交。
     *
     * @return 记录条数。
     */
    std::size_t tradeCount() const noexcept;

    /**
     * @brief 统计合约的成交。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 记录条数。
     */
    std::size_t tradeCount(const std::string& instrumentCode) const;

    /**
     * @brief 统计委托关联的成交。
     *
     * @param order 委托。
     *
     * @return 记录条数。
     */
    std::size_t tradeCount(const AsterOrder& order) const;

    /**
     * @brief 清空全部成交，保留账簿身份。
     */
    void clearTrades();

    /**
     * @brief 新增或替换同一身份的持仓。
     *
     * @param position 持仓。
     *
     * @return 写入成功返回 true，身份不符或数据无效时返回 false。
     */
    bool updatePosition(const AsterPosition& position);

    /**
     * @brief 按业务标识移除持仓。
     *
     * @param position 持仓。
     *
     * @return 找到并移除时返回 true。
     */
    bool removePosition(const AsterPosition& position);

    /**
     * @brief 整体替换持仓，空集合清空记录，重复或无效输入保留原快照。
     *
     * @param positions 完整持仓快照。
     *
     * @return 完整替换成功时返回 true。
     */
    bool setPositions(const std::vector<AsterPosition>& positions);

    /**
     * @brief 按持仓身份查询最新快照。
     *
     * @param position 持仓。
     *
     * @return 唯一匹配的持仓快照，否则返回无效对象。
     */
    AsterPosition position(const AsterPosition& position) const;

    /**
     * @brief 查询全部持仓。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterPosition> positions() const;

    /**
     * @brief 查询指定合约的持仓。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterPosition> positions(const std::string& instrumentCode) const;

    /**
     * @brief 按合约编码批量查询持仓。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterPosition> positions(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 按合约编码列表查询持仓。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterPosition> positions(std::initializer_list<std::string> instrumentCodes) const;

    /**
     * @brief 按合约查询持仓。
     *
     * @param instrument 合约。
     *
     * @return 匹配记录的副本。
     */
    std::vector<AsterPosition> positions(const AsterInstrument& instrument) const;

    /**
     * @brief 查询合约指定方向的持仓。
     *
     * @param instrumentCode 合约编码。
     * @param direction 持仓方向。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterPosition> positions(const std::string& instrumentCode, Aster::PositionDirection direction) const;

    /**
     * @brief 查询多头持仓。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterPosition> longPositions() const;

    /**
     * @brief 查询指定合约的多头持仓。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 匹配记录的副本。
     */
    std::vector<AsterPosition> longPositions(const std::string& instrumentCode) const;

    /**
     * @brief 按合约编码批量查询多头持仓。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterPosition> longPositions(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 按合约编码列表查询多头持仓。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterPosition> longPositions(std::initializer_list<std::string> instrumentCodes) const;

    /**
     * @brief 查询空头持仓。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterPosition> shortPositions() const;

    /**
     * @brief 查询指定合约的空头持仓。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 匹配记录的副本。
     */
    std::vector<AsterPosition> shortPositions(const std::string& instrumentCode) const;

    /**
     * @brief 按合约编码批量查询空头持仓。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterPosition> shortPositions(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 按合约编码列表查询空头持仓。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterPosition> shortPositions(std::initializer_list<std::string> instrumentCodes) const;

    /**
     * @brief 判断是否记录了该持仓。
     *
     * @param position 持仓。
     *
     * @return 满足条件时返回 true。
     */
    bool containsPosition(const AsterPosition& position) const;

    /**
     * @brief 判断是否存在非零持仓。
     *
     * @return 满足条件时返回 true。
     */
    bool hasPosition() const;

    /**
     * @brief 判断合约是否存在非零持仓。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 满足条件时返回 true。
     */
    bool hasPosition(const std::string& instrumentCode) const;

    /**
     * @brief 按合约查询非零持仓。
     *
     * @param instrument 合约。
     *
     * @return 存在匹配记录时返回 true。
     */
    bool hasPosition(const AsterInstrument& instrument) const;

    /**
     * @brief 判断合约是否存在非零多头持仓。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 满足条件时返回 true。
     */
    bool hasLongPosition(const std::string& instrumentCode) const;

    /**
     * @brief 判断合约是否存在非零空头持仓。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 满足条件时返回 true。
     */
    bool hasShortPosition(const std::string& instrumentCode) const;

    /**
     * @brief 统计持仓。
     *
     * @return 记录条数。
     */
    std::size_t positionCount() const noexcept;

    /**
     * @brief 统计合约的持仓。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 记录条数。
     */
    std::size_t positionCount(const std::string& instrumentCode) const;

    /**
     * @brief 清空全部持仓，保留账簿身份。
     */
    void clearPositions();

    /**
     * @brief 汇总合约多头手数，不推断净持仓记录的方向。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 无匹配时为零，超出 int 范围抛出 std::overflow_error。
     */
    int longVolume(const std::string& instrumentCode) const;

    /**
     * @brief 汇总合约空头手数，不推断净持仓记录的方向。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 无匹配时为零，超出 int 范围抛出 std::overflow_error。
     */
    int shortVolume(const std::string& instrumentCode) const;

    /**
     * @brief 汇总合约多头减空头手数，不推断净持仓记录的方向。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 无匹配时为零，超出 int 范围抛出 std::overflow_error。
     */
    int netVolume(const std::string& instrumentCode) const;

    /**
     * @brief 汇总合约可用多头手数，不推断净持仓记录的方向。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 无匹配时为零，超出 int 范围抛出 std::overflow_error。
     */
    int availableLongVolume(const std::string& instrumentCode) const;

    /**
     * @brief 汇总合约可用空头手数，不推断净持仓记录的方向。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 无匹配时为零，超出 int 范围抛出 std::overflow_error。
     */
    int availableShortVolume(const std::string& instrumentCode) const;

    /**
     * @brief 新增或替换同一身份的持仓明细。
     *
     * @param positionDetail 持仓明细。
     *
     * @return 写入成功返回 true，身份不符或数据无效时返回 false。
     */
    bool updatePositionDetail(const AsterPositionDetail& positionDetail);

    /**
     * @brief 按业务标识移除持仓明细。
     *
     * @param positionDetail 持仓明细。
     *
     * @return 找到并移除时返回 true。
     */
    bool removePositionDetail(const AsterPositionDetail& positionDetail);

    /**
     * @brief 整体替换持仓明细，空集合清空记录，重复或无效输入保留原快照。
     *
     * @param positionDetails 完整明细快照。
     *
     * @return 完整替换成功时返回 true。
     */
    bool setPositionDetails(const std::vector<AsterPositionDetail>& positionDetails);

    /**
     * @brief 查询全部持仓明细。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterPositionDetail> positionDetails() const;

    /**
     * @brief 查询指定合约的持仓明细。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterPositionDetail> positionDetails(const std::string& instrumentCode) const;

    /**
     * @brief 按合约编码批量查询持仓明细。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterPositionDetail> positionDetails(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 按合约编码列表查询持仓明细。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterPositionDetail> positionDetails(std::initializer_list<std::string> instrumentCodes) const;

    /**
     * @brief 按合约查询持仓明细。
     *
     * @param instrument 合约。
     *
     * @return 匹配记录的副本。
     */
    std::vector<AsterPositionDetail> positionDetails(const AsterInstrument& instrument) const;

    /**
     * @brief 查询对应持仓的明细，按开仓日区分今昨仓。
     *
     * @param position 持仓。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterPositionDetail> positionDetails(const AsterPosition& position) const;

    /**
     * @brief 判断是否记录了该持仓明细。
     *
     * @param positionDetail 持仓明细。
     *
     * @return 满足条件时返回 true。
     */
    bool containsPositionDetail(const AsterPositionDetail& positionDetail) const;

    /**
     * @brief 统计持仓明细。
     *
     * @return 记录条数。
     */
    std::size_t positionDetailCount() const noexcept;

    /**
     * @brief 统计合约的持仓明细。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 记录条数。
     */
    std::size_t positionDetailCount(const std::string& instrumentCode) const;

    /**
     * @brief 清空全部持仓明细，保留账簿身份。
     */
    void clearPositionDetails();

    /**
     * @brief 新增或替换同一身份的保证金率。
     *
     * @param marginRate 保证金率。
     *
     * @return 写入成功返回 true，身份不符或数据无效时返回 false。
     */
    bool updateMarginRate(const AsterMarginRate& marginRate);

    /**
     * @brief 按业务标识移除保证金率。
     *
     * @param marginRate 保证金率。
     *
     * @return 找到并移除时返回 true。
     */
    bool removeMarginRate(const AsterMarginRate& marginRate);

    /**
     * @brief 按合约与投保标志查询保证金率。
     *
     * @param instrumentCode 合约编码。
     * @param hedgeFlag 投保标志。
     *
     * @return 唯一匹配的保证金率快照，否则返回无效对象。
     */
    AsterMarginRate marginRate(const std::string& instrumentCode, Aster::HedgeFlag hedgeFlag) const;

    /**
     * @brief 按合约查询保证金率。
     *
     * @param instrument 合约。
     * @param hedgeFlag 投保标志。
     *
     * @return 唯一匹配的快照，否则返回无效对象。
     */
    AsterMarginRate marginRate(const AsterInstrument& instrument, Aster::HedgeFlag hedgeFlag) const;

    /**
     * @brief 查询全部保证金率。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterMarginRate> marginRates() const;

    /**
     * @brief 查询指定合约的保证金率。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterMarginRate> marginRates(const std::string& instrumentCode) const;

    /**
     * @brief 按合约编码批量查询保证金率。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterMarginRate> marginRates(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 按合约编码列表查询保证金率。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterMarginRate> marginRates(std::initializer_list<std::string> instrumentCodes) const;

    /**
     * @brief 按合约查询保证金率。
     *
     * @param instrument 合约。
     *
     * @return 匹配记录的副本。
     */
    std::vector<AsterMarginRate> marginRates(const AsterInstrument& instrument) const;

    /**
     * @brief 判断是否记录了该保证金率。
     *
     * @param marginRate 保证金率。
     *
     * @return 满足条件时返回 true。
     */
    bool containsMarginRate(const AsterMarginRate& marginRate) const;

    /**
     * @brief 统计保证金率。
     *
     * @return 记录条数。
     */
    std::size_t marginRateCount() const noexcept;

    /**
     * @brief 清空全部保证金率，保留账簿身份。
     */
    void clearMarginRates();

    /**
     * @brief 新增或替换同一身份的手续费率。
     *
     * @param commissionRate 手续费率。
     *
     * @return 写入成功返回 true，身份不符或数据无效时返回 false。
     */
    bool updateCommissionRate(const AsterCommissionRate& commissionRate);

    /**
     * @brief 按业务标识移除手续费率。
     *
     * @param commissionRate 手续费率。
     *
     * @return 找到并移除时返回 true。
     */
    bool removeCommissionRate(const AsterCommissionRate& commissionRate);

    /**
     * @brief 按合约与业务类型查询手续费率。
     *
     * @param instrumentCode 合约编码。
     * @param businessType 业务类型。
     *
     * @return 唯一匹配的手续费率快照，否则返回无效对象。
     */
    AsterCommissionRate commissionRate(const std::string& instrumentCode, Aster::BusinessType businessType) const;

    /**
     * @brief 按合约查询手续费率。
     *
     * @param instrument 合约。
     * @param businessType 业务类型。
     *
     * @return 唯一匹配的快照，否则返回无效对象。
     */
    AsterCommissionRate commissionRate(const AsterInstrument& instrument, Aster::BusinessType businessType) const;

    /**
     * @brief 查询全部手续费率。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterCommissionRate> commissionRates() const;

    /**
     * @brief 查询指定合约的手续费率。
     *
     * @param instrumentCode 合约编码。
     *
     * @return 匹配记录的副本，无匹配时为空。
     */
    std::vector<AsterCommissionRate> commissionRates(const std::string& instrumentCode) const;

    /**
     * @brief 按合约编码批量查询手续费率。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 按输入顺序分组的全部匹配记录副本，重复编号仅处理一次。
     */
    std::vector<AsterCommissionRate> commissionRates(const std::vector<std::string>& instrumentCodes) const;

    /**
     * @brief 按合约编码列表查询手续费率。
     *
     * @param instrumentCodes 标准合约编码集合。
     *
     * @return 匹配记录的独立副本，缺失时为空。
     */
    std::vector<AsterCommissionRate> commissionRates(std::initializer_list<std::string> instrumentCodes) const;

    /**
     * @brief 按合约查询手续费率。
     *
     * @param instrument 合约。
     *
     * @return 匹配记录的副本。
     */
    std::vector<AsterCommissionRate> commissionRates(const AsterInstrument& instrument) const;

    /**
     * @brief 判断是否记录了该手续费率。
     *
     * @param commissionRate 手续费率。
     *
     * @return 满足条件时返回 true。
     */
    bool containsCommissionRate(const AsterCommissionRate& commissionRate) const;

    /**
     * @brief 统计手续费率。
     *
     * @return 记录条数。
     */
    std::size_t commissionRateCount() const noexcept;

    /**
     * @brief 清空全部手续费率，保留账簿身份。
     */
    void clearCommissionRates();

    /**
     * @brief 判断是否已绑定有效投资者与交易日。
     *
     * @return 满足条件时返回 true。
     */
    bool isValid() const;

    /**
     * @brief 判断是否没有业务记录，不计投资者与交易日。
     *
     * @return 全部记录为空时返回 true。
     */
    bool isEmpty() const noexcept;

    /**
     * @brief 清除全部记录并解除投资者和交易日绑定。
     */
    void clear();

private:
    /**
     * @brief 判断费率是否适用于本投资者。
     *
     * @param investorRange 适用范围。
     * @param investorId 投资者或组编号。
     *
     * @return 满足条件时返回 true。
     */
    bool acceptsRate(Aster::InvestorRange investorRange, const std::string& investorId) const;

    /**
     * @brief 定位成交所属委托，弱标识仅用于唯一匹配。
     *
     * @param trade 成交。
     *
     * @return 借用的委托指针，下次写入前有效，无唯一匹配时为空。
     */
    const AsterOrder* relatedOrder(const AsterTrade& trade) const;

    /**
     * @brief 判断成交是否唯一关联到指定委托。
     *
     * @param trade 成交。
     * @param order 委托。
     *
     * @return 满足条件时返回 true。
     */
    bool belongsToOrder(const AsterTrade& trade, const AsterOrder& order) const;

private:
    /**
     * @brief 按请求顺序汇集记录，只为本次需要的键建立临时分组。
     *
     * @tparam T 账簿记录类型。
     * @param records 待查询的账簿记录。
     * @param keys 请求的账号或合约编码。
     * @param key 读取分组编号的成员函数。
     * @param matches 可选的业务筛选条件，空指针表示保留全部记录。
     *
     * @return 每个编号对应的全部匹配快照，跳过重复及缺失编号。
     */
    template<typename T>
    static std::vector<T> selectRecords(const std::vector<T>& records, const std::vector<std::string>& keys,
                                        const std::string& (T::*key)() const, bool (T::*matches)() const = nullptr);

    /**
     * @brief 比较资金账户业务标识，不比较可变字段。
     *
     * @param left 已有记录。
     * @param right 传入记录。
     *
     * @return 业务标识相同时返回 true。
     */
    static bool sameAccount(const AsterAccount& left, const AsterAccount& right);

    /**
     * @brief 比较委托业务标识，不比较可变字段。
     *
     * @param left 已有记录。
     * @param right 传入记录。
     *
     * @return 业务标识相同时返回 true。
     */
    static bool sameOrder(const AsterOrder& left, const AsterOrder& right);

    /**
     * @brief 查找至少共享一个定位标识的委托，供更新前检查其他标识是否冲突。
     *
     * @param left 已有委托。
     * @param right 传入委托。
     *
     * @return 有共同定位标识时返回 true。
     */
    static bool sharesOrderIdentifier(const AsterOrder& left, const AsterOrder& right);

    /**
     * @brief 比较成交业务标识，不比较可变字段。
     *
     * @param left 已有记录。
     * @param right 传入记录。
     *
     * @return 业务标识相同时返回 true。
     */
    static bool sameTrade(const AsterTrade& left, const AsterTrade& right);

    /**
     * @brief 比较持仓业务标识，不比较可变字段。
     *
     * @param left 已有记录。
     * @param right 传入记录。
     *
     * @return 业务标识相同时返回 true。
     */
    static bool samePosition(const AsterPosition& left, const AsterPosition& right);

    /**
     * @brief 比较持仓明细业务标识，不比较可变字段。
     *
     * @param left 已有记录。
     * @param right 传入记录。
     *
     * @return 业务标识相同时返回 true。
     */
    static bool samePositionDetail(const AsterPositionDetail& left, const AsterPositionDetail& right);

    /**
     * @brief 比较保证金率业务标识，不比较可变字段。
     *
     * @param left 已有记录。
     * @param right 传入记录。
     *
     * @return 业务标识相同时返回 true。
     */
    static bool sameMarginRate(const AsterMarginRate& left, const AsterMarginRate& right);

    /**
     * @brief 比较手续费率业务标识，不比较可变字段。
     *
     * @param left 已有记录。
     * @param right 传入记录。
     *
     * @return 业务标识相同时返回 true。
     */
    static bool sameCommissionRate(const AsterCommissionRate& left, const AsterCommissionRate& right);

    /**
     * @brief 按持仓维度与开仓日归属明细。
     *
     * @param positionDetail 持仓明细。
     * @param position 持仓。
     *
     * @return 归属一致时返回 true。
     */
    static bool matchesPosition(const AsterPositionDetail& positionDetail, const AsterPosition& position);

    /**
     * @brief 检查汇总手数是否能由接口类型表示。
     *
     * @param volume 累计手数。
     *
     * @return 可表示的手数，越界时抛出 std::overflow_error。
     */
    static int checkedVolume(std::int64_t volume);

private:
    AsterInvestor m_investor; ///< 账簿所属投资者。
    AsterDate m_tradingDate; ///< 当前交易日。

    std::vector<AsterAccount> m_accounts; ///< 资金账户记录。
    std::vector<AsterOrder> m_orders; ///< 委托记录。
    std::vector<AsterTrade> m_trades; ///< 成交记录。
    std::vector<AsterPosition> m_positions; ///< 持仓记录。
    std::vector<AsterPositionDetail> m_positionDetails; ///< 持仓明细记录。
    std::vector<AsterMarginRate> m_marginRates; ///< 保证金率记录。
    std::vector<AsterCommissionRate> m_commissionRates; ///< 手续费率记录。
};
