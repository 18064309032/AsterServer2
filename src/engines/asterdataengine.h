#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <drogon/orm/DbClient.h>
#include <drogon/utils/coroutine.h>

#include "asteraccount.h"
#include "asterbar.h"
#include "asterdate.h"
#include "asterengine.h"
#include "asterexchange.h"
#include "asterfundsnapshot.h"
#include "asterinstrument.h"
#include "asterinterval.h"
#include "astermaincontractmapping.h"
#include "asterorder.h"
#include "asterpositionsnapshot.h"
#include "asterproduct.h"
#include "astersettlement.h"
#include "astertick.h"
#include "astertrade.h"
#include "astertradingday.h"
#include "asteruser.h"
#include "astertickquery.h"
#include "asterbarquery.h"
#include "astermaincontractmappingquery.h"
#include "asterorderquery.h"
#include "astertradequery.h"
#include "asterpositionsnapshotquery.h"
#include "asterfundsnapshotquery.h"
#include "astersettlementquery.h"
#include "astertradingdayquery.h"

class AsterSystemStartEvent;
class AsterSystemStopEvent;

/**
 * @brief 数据服务，直接组装参数、执行 SQL 并向等待方返回业务结果。
 * 输入按值保存在协程中；调用及返回均在主循环，数据库等待不阻塞线程。
 * 数据引擎和主循环须存活至全部在途协程结束，停止期间不再接收新操作。
 */
class AsterDataEngine : public AsterEngine
{
public:
    /**
     * @brief 创建数据引擎，由业务引擎基类登记广播。
     *
     * @param parent 拥有数据引擎的父对象。
     */
    explicit AsterDataEngine(AsterObject* parent = nullptr);

    /**
     * @brief 所有在途操作结束后销毁，不在析构中启动异步工作。
     */
    ~AsterDataEngine() override;

public:
    /**
     * @brief 执行数据库写入操作。
     *
     * @param exchanges 完整交易所资料。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveExchanges(std::vector<AsterExchange> exchanges);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param codes 编码集合，空集合查询全部。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterExchange>> queryExchanges(std::vector<std::string> codes = {});

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param usernames 登录名集合，空集合查询全部，仅供内部认证及管理。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterUser>> queryUsers(std::vector<std::string> usernames = {});

    /**
     * @brief 执行数据库写入操作。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return 生成的本地主键，失败发布错误消息并返回 0。
     */
    drogon::Task<std::int64_t> createUser(AsterUser user);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateUser(AsterUser user);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateUserPasswordHash(AsterUser user);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param user 用户资料，修改操作只使用对应职责的字段。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateUserLogin(AsterUser user);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param accountIds 本地账户编号，空集合查询全部。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterAccount>> queryAccounts(std::vector<std::int64_t> accountIds = {});

    /**
     * @brief 执行数据库写入操作。
     *
     * @param account 账户资料，不保存交易凭据。
     *
     * @return 生成的本地主键，失败发布错误消息并返回 0。
     */
    drogon::Task<std::int64_t> createAccount(AsterAccount account);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param account 账户资料，不保存交易凭据。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateAccount(AsterAccount account);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param products 完整品种资料。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveProducts(std::vector<AsterProduct> products);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param exchangeCode 交易所编码，空字符串查询全部。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterProduct>> queryProducts(std::string exchangeCode = {});

    /**
     * @brief 执行数据库写入操作。
     *
     * @param instruments 完整合约资料。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveInstruments(std::vector<AsterInstrument> instruments);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param exchangeCode 交易所编码，空字符串不筛选。
     * @param productCode 品种编码，空字符串不筛选。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterInstrument>> queryInstruments(std::string exchangeCode = {}, std::string productCode = {});

    /**
     * @brief 执行数据库写入操作。
     *
     * @param days 每日交易安排。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveTradingDays(std::vector<AsterTradingDay> days);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 交易所、品种及日历日期范围。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterTradingDay>> queryTradingDays(AsterTradingDayQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param interval 完整周期定义。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> createInterval(AsterInterval interval);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param interval 只使用周期编码和名称。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateIntervalName(AsterInterval interval);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterInterval>> queryIntervals();

    /**
     * @brief 执行数据库写入操作。
     *
     * @param ticks 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveTicks(std::vector<AsterTick> ticks);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterTick>> queryTicks(AsterTickQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param bars 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveBars(std::vector<AsterBar> bars);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterBar>> queryBars(AsterBarQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param mappings 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveMainContractMappings(std::vector<AsterMainContractMapping> mappings);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterMainContractMapping>> queryMainContractMappings(AsterMainContractMappingQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param orders 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveOrders(std::vector<AsterOrder> orders);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterOrder>> queryOrders(AsterOrderQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param trades 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveTrades(std::vector<AsterTrade> trades);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterTrade>> queryTrades(AsterTradeQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param snapshots 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> savePositionSnapshots(std::vector<AsterPositionSnapshot> snapshots);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterPositionSnapshot>> queryPositionSnapshots(AsterPositionSnapshotQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param snapshots 要保存的业务对象集合。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveFundSnapshots(std::vector<AsterFundSnapshot> snapshots);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 已设置的查询条件，按值保存。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterFundSnapshot>> queryFundSnapshots(AsterFundSnapshotQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param tradingDay 要清理的业务交易日。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> clearTicks(AsterDate tradingDay);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param trade 使用本地成交编号和本地委托编号。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> linkTradeOrder(AsterTrade trade);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param settlement 完整结算单，保留文本格式。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> saveSettlement(AsterSettlement settlement);

    /**
     * @brief 查询并返回业务对象集合。
     *
     * @param query 账户、币种、日期范围及分页条件。
     *
     * @return 业务对象集合，无记录时为空；失败发布错误消息并传递异常。
     */
    drogon::Task<std::vector<AsterSettlement>> querySettlements(AsterSettlementQuery query);

    /**
     * @brief 执行数据库写入操作。
     *
     * @param settlement 只使用账单身份及明确确认日期时刻。
     *
     * @return SQL 执行成功返回 true；失败发布错误消息并返回 false，不按影响行数判断。
     */
    drogon::Task<bool> updateSettlementConfirmation(AsterSettlement settlement);

private:
    /**
     * @brief 根据默认数据库客户端的连接状态刷新引擎可用性。
     */
    void refreshState();

private:
    /**
     * @brief 在所属线程完成异常中断操作的计数清理和停止通知。
     */
    void onOperationAborted();

protected:
    /**
     * @brief 获取默认数据库客户端，启动周期检查并立即刷新引擎状态。
     *
     * @param event 系统启动事件。
     */
    void systemStartEvent(AsterSystemStartEvent* event) override;

    /**
     * @brief 停止状态检查，无在途操作时立即进入 Stopped，否则由最后一个操作通知停止完成。
     *
     * @param event 系统停止事件。
     */
    void systemStopEvent(AsterSystemStopEvent* event) override;

    /**
     * @brief 定期刷新引擎状态，其他定时器事件交给基类处理。
     *
     * @param event 本次触发的定时器事件。
     */
    void timerEvent(AsterTimerEvent* event) override;

private:
    AsterDataEngine(const AsterDataEngine&) = delete;
    AsterDataEngine& operator=(const AsterDataEngine&) = delete;
    AsterDataEngine(AsterDataEngine&&) = delete;
    AsterDataEngine& operator=(AsterDataEngine&&) = delete;

private:
    std::shared_ptr<drogon::orm::DbClient> m_database; ///< 引擎统一持有的客户端，停止时保留至析构或下次启动。
    std::atomic_size_t m_pendingOperations; ///< 已接收但尚未完成收尾的操作数量。
    std::uint64_t m_stateTimerId; ///< 引擎状态刷新定时器编号。
};
